#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>

typedef struct {
    size_t rows;
    size_t cols;
    double *data;
} Matrix;

typedef struct {
    size_t size;
    double *data;
} Vector;

#define MAT(m, i, j) ((m)->data[(i) * (m)->cols + (j)])
#define VEC(v, i) ((v)->data[(i)])

Matrix matrix_create(size_t rows, size_t cols);
Vector vector_create(size_t size);

void matrix_free(Matrix *m);
void vector_free(Vector *v);

Matrix matrix_copy(const Matrix *src);
Vector vector_copy(const Vector *src);

void swap_matrix_rows(Matrix *m, size_t row1, size_t row2);
void swap_vector_values(Vector *v, size_t i, size_t j);

Matrix random_diagonally_dominant_matrix(size_t n);
Vector random_vector(size_t n);
Matrix hilbert_matrix(size_t n);
Vector ones_vector(size_t n);

Vector matrix_vector_product(const Matrix *a, const Vector *x);
double vector_norm2(const Vector *v);
double residual_norm(const Matrix *a, const Vector *x, const Vector *b);
double relative_error(const Vector *computed, const Vector *exact);

#endif
