#include "experiments.h"
#include "matrix.h"
#include "solvers.h"
#include "utils.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static double timed_gauss_no_pivot(const Matrix *a, const Vector *b,
                                   Vector *x, bool *ok) {
    double start = now_seconds();
    *ok = gauss_no_pivot(a, b, x);
    return now_seconds() - start;
}

static double timed_gauss_partial_pivot(const Matrix *a, const Vector *b,
                                        Vector *x, bool *ok) {
    double start = now_seconds();
    *ok = gauss_partial_pivot(a, b, x);
    return now_seconds() - start;
}

void experiment_single_system(const Config *config) {
    FILE *file = fopen("results/time_single.csv", "w");
    if (file == NULL) {
        die("cannot open results/time_single.csv");
    }

    fprintf(file,
            "n,gauss_no_pivot_time,gauss_pivot_time,lu_decompose_time,"
            "lu_substitution_time,lu_total_time,gauss_no_pivot_residual,"
            "gauss_pivot_residual,lu_residual\n");

    printf("\nExperiment 1: solving one system\n");
    printf("%-8s %-16s %-16s %-16s %-16s %-16s\n", "n", "Gauss", "Pivot",
           "LU decomp", "LU solve", "LU total");

    for (size_t idx = 0; idx < config->sizes_count; ++idx) {
        size_t n = config->sizes[idx];
        Matrix a = random_diagonally_dominant_matrix(n);
        Vector b = random_vector(n);
        Vector x_gauss = vector_create(n);
        Vector x_pivot = vector_create(n);
        Vector x_lu = vector_create(n);

        bool ok_gauss = false;
        bool ok_pivot = false;
        bool ok_lu = false;

        double time_gauss = timed_gauss_no_pivot(&a, &b, &x_gauss, &ok_gauss);
        double time_pivot = timed_gauss_partial_pivot(&a, &b, &x_pivot, &ok_pivot);

        Matrix l = matrix_create(n, n);
        Matrix u = matrix_create(n, n);

        double lu_decomp_start = now_seconds();
        bool ok_decompose = lu_decompose(&a, &l, &u);
        double time_lu_decompose = now_seconds() - lu_decomp_start;

        double time_lu_solve = 0.0;
        if (ok_decompose) {
            double lu_solve_start = now_seconds();
            ok_lu = lu_solve(&l, &u, &b, &x_lu);
            time_lu_solve = now_seconds() - lu_solve_start;
        }

        double residual_gauss = ok_gauss ? residual_norm(&a, &x_gauss, &b) : NAN;
        double residual_pivot = ok_pivot ? residual_norm(&a, &x_pivot, &b) : NAN;
        double residual_lu = ok_lu ? residual_norm(&a, &x_lu, &b) : NAN;
        double time_lu_total = time_lu_decompose + time_lu_solve;

        fprintf(file, "%zu,", n);
        write_nan_or_value(file, time_gauss, ok_gauss);
        fprintf(file, ",");
        write_nan_or_value(file, time_pivot, ok_pivot);
        fprintf(file, ",");
        write_nan_or_value(file, time_lu_decompose, ok_decompose);
        fprintf(file, ",");
        write_nan_or_value(file, time_lu_solve, ok_lu);
        fprintf(file, ",");
        write_nan_or_value(file, time_lu_total, ok_lu);
        fprintf(file, ",");
        write_nan_or_value(file, residual_gauss, ok_gauss);
        fprintf(file, ",");
        write_nan_or_value(file, residual_pivot, ok_pivot);
        fprintf(file, ",");
        write_nan_or_value(file, residual_lu, ok_lu);
        fprintf(file, "\n");

        printf("%-8zu %-16.6f %-16.6f %-16.6f %-16.6f %-16.6f\n", n,
               time_gauss, time_pivot, time_lu_decompose, time_lu_solve,
               time_lu_total);

        matrix_free(&a);
        vector_free(&b);
        vector_free(&x_gauss);
        vector_free(&x_pivot);
        vector_free(&x_lu);
        matrix_free(&l);
        matrix_free(&u);
    }

    fclose(file);
}

void experiment_multiple_rhs(const Config *config) {
    FILE *file = fopen("results/multiple_rhs.csv", "w");
    if (file == NULL) {
        die("cannot open results/multiple_rhs.csv");
    }

    fprintf(file, "n,k,gauss_pivot_total_time,lu_total_time,lu_decompose_time,"
                  "lu_all_substitutions_time\n");

    size_t n = config->multi_n;
    Matrix a = random_diagonally_dominant_matrix(n);

    printf("\nExperiment 2: several right-hand sides, n = %zu\n", n);
    printf("%-8s %-20s %-20s %-20s %-20s\n", "k", "Gauss pivot",
           "LU total", "LU decomp", "LU solves");

    for (size_t idx = 0; idx < config->k_count; ++idx) {
        size_t k = config->k_values[idx];
        Vector *right_sides = (Vector *)calloc(k, sizeof(Vector));
        if (right_sides == NULL) {
            die("not enough memory for dynamic array of right-hand sides");
        }

        for (size_t i = 0; i < k; ++i) {
            right_sides[i] = random_vector(n);
        }

        double gauss_start = now_seconds();
        for (size_t i = 0; i < k; ++i) {
            Vector x = vector_create(n);
            bool ok = gauss_partial_pivot(&a, &right_sides[i], &x);
            vector_free(&x);
            if (!ok) {
                die("Gauss with pivot failed in multiple RHS experiment");
            }
        }
        double gauss_total_time = now_seconds() - gauss_start;

        Matrix l = matrix_create(n, n);
        Matrix u = matrix_create(n, n);

        double lu_decomp_start = now_seconds();
        bool ok_decompose = lu_decompose(&a, &l, &u);
        double lu_decompose_time = now_seconds() - lu_decomp_start;
        if (!ok_decompose) {
            die("LU decomposition failed in multiple RHS experiment");
        }

        double lu_solve_start = now_seconds();
        for (size_t i = 0; i < k; ++i) {
            Vector x = vector_create(n);
            bool ok = lu_solve(&l, &u, &right_sides[i], &x);
            vector_free(&x);
            if (!ok) {
                die("LU solve failed in multiple RHS experiment");
            }
        }
        double lu_solve_time = now_seconds() - lu_solve_start;
        double lu_total_time = lu_decompose_time + lu_solve_time;

        fprintf(file, "%zu,%zu,%.10f,%.10f,%.10f,%.10f\n", n, k,
                gauss_total_time, lu_total_time, lu_decompose_time,
                lu_solve_time);

        printf("%-8zu %-20.6f %-20.6f %-20.6f %-20.6f\n", k,
               gauss_total_time, lu_total_time, lu_decompose_time,
               lu_solve_time);

        for (size_t i = 0; i < k; ++i) {
            vector_free(&right_sides[i]);
        }
        free(right_sides);
        matrix_free(&l);
        matrix_free(&u);
    }

    matrix_free(&a);
    fclose(file);
}

void experiment_hilbert_accuracy(void) {
    FILE *file = fopen("results/hilbert_accuracy.csv", "w");
    if (file == NULL) {
        die("cannot open results/hilbert_accuracy.csv");
    }

    fprintf(file, "n,method,relative_error,residual\n");

    const size_t sizes[] = {5, 10, 15};
    const size_t count = sizeof(sizes) / sizeof(sizes[0]);

    printf("\nExperiment 3: Hilbert matrix accuracy\n");
    printf("%-8s %-24s %-20s %-20s\n", "n", "method", "rel. error", "residual");

    for (size_t idx = 0; idx < count; ++idx) {
        size_t n = sizes[idx];
        Matrix h = hilbert_matrix(n);
        Vector exact = ones_vector(n);
        Vector b = matrix_vector_product(&h, &exact);

        Vector x_gauss = vector_create(n);
        Vector x_pivot = vector_create(n);
        Vector x_lu = vector_create(n);

        bool ok_gauss = gauss_no_pivot(&h, &b, &x_gauss);
        bool ok_pivot = gauss_partial_pivot(&h, &b, &x_pivot);

        Matrix l = matrix_create(n, n);
        Matrix u = matrix_create(n, n);
        bool ok_lu = lu_decompose(&h, &l, &u);
        if (ok_lu) {
            ok_lu = lu_solve(&l, &u, &b, &x_lu);
        }

        const char *names[] = {"Gauss no pivot", "Gauss partial pivot", "LU no pivot"};
        Vector *solutions[] = {&x_gauss, &x_pivot, &x_lu};
        bool ok[] = {ok_gauss, ok_pivot, ok_lu};

        for (size_t m = 0; m < 3; ++m) {
            double err = ok[m] ? relative_error(solutions[m], &exact) : NAN;
            double res = ok[m] ? residual_norm(&h, solutions[m], &b) : NAN;

            fprintf(file, "%zu,%s,", n, names[m]);
            write_nan_or_value(file, err, ok[m]);
            fprintf(file, ",");
            write_nan_or_value(file, res, ok[m]);
            fprintf(file, "\n");

            printf("%-8zu %-24s %-20.6e %-20.6e\n", n, names[m], err, res);
        }

        matrix_free(&h);
        vector_free(&exact);
        vector_free(&b);
        vector_free(&x_gauss);
        vector_free(&x_pivot);
        vector_free(&x_lu);
        matrix_free(&l);
        matrix_free(&u);
    }

    fclose(file);
}
