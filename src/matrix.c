#include "matrix.h"
#include "utils.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static double rand_uniform(double left, double right) {
    return left + (right - left) * ((double)rand() / (double)RAND_MAX);
}

Matrix matrix_create(size_t rows, size_t cols) {
    Matrix m;
    m.rows = rows;
    m.cols = cols;
    m.data = (double *)calloc(rows * cols, sizeof(double));
    if (m.data == NULL) {
        die("not enough memory for matrix dynamic array");
    }
    return m;
}

Vector vector_create(size_t size) {
    Vector v;
    v.size = size;
    v.data = (double *)calloc(size, sizeof(double));
    if (v.data == NULL) {
        die("not enough memory for vector dynamic array");
    }
    return v;
}

void matrix_free(Matrix *m) {
    free(m->data);
    m->data = NULL;
    m->rows = 0;
    m->cols = 0;
}

void vector_free(Vector *v) {
    free(v->data);
    v->data = NULL;
    v->size = 0;
}

Matrix matrix_copy(const Matrix *src) {
    Matrix dst = matrix_create(src->rows, src->cols);
    memcpy(dst.data, src->data, src->rows * src->cols * sizeof(double));
    return dst;
}

Vector vector_copy(const Vector *src) {
    Vector dst = vector_create(src->size);
    memcpy(dst.data, src->data, src->size * sizeof(double));
    return dst;
}

void swap_matrix_rows(Matrix *m, size_t row1, size_t row2) {
    if (row1 == row2) {
        return;
    }

    for (size_t j = 0; j < m->cols; ++j) {
        double tmp = MAT(m, row1, j);
        MAT(m, row1, j) = MAT(m, row2, j);
        MAT(m, row2, j) = tmp;
    }
}

void swap_vector_values(Vector *v, size_t i, size_t j) {
    if (i == j) {
        return;
    }

    double tmp = VEC(v, i);
    VEC(v, i) = VEC(v, j);
    VEC(v, j) = tmp;
}

Matrix random_diagonally_dominant_matrix(size_t n) {
    Matrix a = matrix_create(n, n);

    for (size_t i = 0; i < n; ++i) {
        double row_abs_sum = 0.0;
        for (size_t j = 0; j < n; ++j) {
            double value = rand_uniform(-1.0, 1.0);
            MAT(&a, i, j) = value;
            if (i != j) {
                row_abs_sum += fabs(value);
            }
        }
        MAT(&a, i, i) = row_abs_sum + rand_uniform(1.0, 2.0);
    }

    return a;
}

Vector random_vector(size_t n) {
    Vector b = vector_create(n);
    for (size_t i = 0; i < n; ++i) {
        VEC(&b, i) = rand_uniform(-1.0, 1.0);
    }
    return b;
}

Matrix hilbert_matrix(size_t n) {
    Matrix h = matrix_create(n, n);
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            MAT(&h, i, j) = 1.0 / (double)(i + j + 1);
        }
    }
    return h;
}

Vector ones_vector(size_t n) {
    Vector x = vector_create(n);
    for (size_t i = 0; i < n; ++i) {
        VEC(&x, i) = 1.0;
    }
    return x;
}

Vector matrix_vector_product(const Matrix *a, const Vector *x) {
    if (a->cols != x->size) {
        die("matrix and vector sizes do not match");
    }

    Vector result = vector_create(a->rows);
    for (size_t i = 0; i < a->rows; ++i) {
        double sum = 0.0;
        for (size_t j = 0; j < a->cols; ++j) {
            sum += MAT(a, i, j) * VEC(x, j);
        }
        VEC(&result, i) = sum;
    }
    return result;
}

double vector_norm2(const Vector *v) {
    double sum = 0.0;
    for (size_t i = 0; i < v->size; ++i) {
        sum += VEC(v, i) * VEC(v, i);
    }
    return sqrt(sum);
}

double residual_norm(const Matrix *a, const Vector *x, const Vector *b) {
    Vector ax = matrix_vector_product(a, x);
    double sum = 0.0;

    for (size_t i = 0; i < b->size; ++i) {
        double diff = VEC(&ax, i) - VEC(b, i);
        sum += diff * diff;
    }

    vector_free(&ax);
    return sqrt(sum);
}

double relative_error(const Vector *computed, const Vector *exact) {
    double numerator = 0.0;
    for (size_t i = 0; i < exact->size; ++i) {
        double diff = VEC(computed, i) - VEC(exact, i);
        numerator += diff * diff;
    }

    double denominator = vector_norm2(exact);
    if (denominator < EPS) {
        return sqrt(numerator);
    }
    return sqrt(numerator) / denominator;
}
