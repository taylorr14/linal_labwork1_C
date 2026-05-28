#include "solvers.h"
#include "utils.h"

#include <math.h>

bool forward_substitution(const Matrix *l, const Vector *b, Vector *y) {
    size_t n = b->size;

    for (size_t i = 0; i < n; ++i) {
        double sum = VEC(b, i);
        for (size_t j = 0; j < i; ++j) {
            sum -= MAT(l, i, j) * VEC(y, j);
        }

        double diag = MAT(l, i, i);
        if (fabs(diag) < EPS) {
            return false;
        }
        VEC(y, i) = sum / diag;
    }

    return true;
}

bool back_substitution(const Matrix *u, const Vector *y, Vector *x) {
    size_t n = y->size;

    for (size_t ii = 0; ii < n; ++ii) {
        size_t i = n - 1 - ii;
        double sum = VEC(y, i);

        for (size_t j = i + 1; j < n; ++j) {
            sum -= MAT(u, i, j) * VEC(x, j);
        }

        double diag = MAT(u, i, i);
        if (fabs(diag) < EPS) {
            return false;
        }
        VEC(x, i) = sum / diag;
    }

    return true;
}

bool lu_decompose(const Matrix *a, Matrix *l, Matrix *u) {
    if (a->rows != a->cols || l->rows != a->rows || l->cols != a->cols ||
        u->rows != a->rows || u->cols != a->cols) {
        return false;
    }

    size_t n = a->rows;

    for (size_t i = 0; i < n; ++i) {
        MAT(l, i, i) = 1.0;
    }

    for (size_t i = 0; i < n; ++i) {
        for (size_t k = i; k < n; ++k) {
            double sum = 0.0;
            for (size_t j = 0; j < i; ++j) {
                sum += MAT(l, i, j) * MAT(u, j, k);
            }
            MAT(u, i, k) = MAT(a, i, k) - sum;
        }

        double pivot = MAT(u, i, i);
        if (fabs(pivot) < EPS) {
            return false;
        }

        for (size_t k = i + 1; k < n; ++k) {
            double sum = 0.0;
            for (size_t j = 0; j < i; ++j) {
                sum += MAT(l, k, j) * MAT(u, j, i);
            }
            MAT(l, k, i) = (MAT(a, k, i) - sum) / pivot;
        }
    }

    return true;
}

bool lu_solve(const Matrix *l, const Matrix *u, const Vector *b, Vector *x) {
    Vector y = vector_create(b->size);
    bool ok = forward_substitution(l, b, &y);
    if (ok) {
        ok = back_substitution(u, &y, x);
    }
    vector_free(&y);
    return ok;
}
