#ifndef SOLVERS_H
#define SOLVERS_H

#include <stdbool.h>
#include "matrix.h"

bool forward_substitution(const Matrix *l, const Vector *b, Vector *y);
bool back_substitution(const Matrix *u, const Vector *y, Vector *x);

bool gauss_no_pivot(const Matrix *a, const Vector *b, Vector *x);
bool gauss_partial_pivot(const Matrix *a, const Vector *b, Vector *x);

bool lu_decompose(const Matrix *a, Matrix *l, Matrix *u);
bool lu_solve(const Matrix *l, const Matrix *u, const Vector *b, Vector *x);

#endif
