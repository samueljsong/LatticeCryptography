#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>
#include <stdint.h>
#include "params.h"

typedef struct {
    size_t rows;
    size_t columns;
    int32_t matrix_values[MATRIX_SIZE][MATRIX_SIZE];
} Matrix;

/* init / access */
void    matrix_init(Matrix *m, size_t rows, size_t columns);
void    matrix_zero(Matrix *m);
void    matrix_set(Matrix *m, int row, int col, int32_t value);
int32_t matrix_get(const Matrix *m, int row, int col);

/* helpers */
void    matrix_print(const Matrix *m);
void    matrix_temporary_setup(Matrix *m);
Matrix  matrix_transpose(const Matrix *m);

/* arithmetic */
Matrix  matrix_addition(const Matrix *a, const Matrix *b);
Matrix  matrix_subtraction(const Matrix *a, const Matrix *b);
Matrix  matrix_multiplication(const Matrix *a, const Matrix *b);

/* modular helpers */
int32_t mod_q(int32_t x);

#endif