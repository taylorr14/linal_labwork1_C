#include "solvers.h"
#include "utils.h"

#include <math.h>

bool gauss_no_pivot(const Matrix *a, const Vector *b, Vector *x) {
    if (a->rows != a->cols || a->rows != b->size || x->size != b->size) {
        return false;
    }

    size_t n = a->rows;
    Matrix m = matrix_copy(a);
    Vector rhs = vector_copy(b);

    for (size_t k = 0; k < n; ++k) {
        double pivot = MAT(&m, k, k);
        if (fabs(pivot) < EPS) {
            matrix_free(&m);
            vector_free(&rhs);
            return false;
        }

        for (size_t i = k + 1; i < n; ++i) {
            double factor = MAT(&m, i, k) / pivot;
            MAT(&m, i, k) = 0.0;

            for (size_t j = k + 1; j < n; ++j) {
                MAT(&m, i, j) -= factor * MAT(&m, k, j);
            }
            VEC(&rhs, i) -= factor * VEC(&rhs, k);
        }
    }

    bool ok = back_substitution(&m, &rhs, x);
    matrix_free(&m);
    vector_free(&rhs);
    return ok;
}

bool gauss_partial_pivot(const Matrix *a, const Vector *b, Vector *x) {
    if (a->rows != a->cols || a->rows != b->size || x->size != b->size) {
        return false;
    }

    size_t n = a->rows;
    Matrix m = matrix_copy(a);
    Vector rhs = vector_copy(b);

    for (size_t k = 0; k < n; ++k) {
        size_t pivot_row = k;
        double max_abs = fabs(MAT(&m, k, k));

        for (size_t i = k + 1; i < n; ++i) {
            double value = fabs(MAT(&m, i, k));
            if (value > max_abs) {
                max_abs = value;
                pivot_row = i;
            }
        }

        if (max_abs < EPS) {
            matrix_free(&m);
            vector_free(&rhs);
            return false;
        }

        swap_matrix_rows(&m, k, pivot_row);
        swap_vector_values(&rhs, k, pivot_row);

        double pivot = MAT(&m, k, k);
        for (size_t i = k + 1; i < n; ++i) {
            double factor = MAT(&m, i, k) / pivot;
            MAT(&m, i, k) = 0.0;

            for (size_t j = k + 1; j < n; ++j) {
                MAT(&m, i, j) -= factor * MAT(&m, k, j);
            }
            VEC(&rhs, i) -= factor * VEC(&rhs, k);
        }
    }

    bool ok = back_substitution(&m, &rhs, x);
    matrix_free(&m);
    vector_free(&rhs);
    return ok;
}
