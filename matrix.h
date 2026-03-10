#include <stdint.h>
#include <stddef.h>

#ifndef MATRIX_H
#define MATRIX_H

#define MATRIX_SIZE 3
#define N 3
#define Q 3329

typedef struct {
    size_t rows;
    size_t columns;
    int32_t matrix_values[MATRIX_SIZE][MATRIX_SIZE];
} Matrix;

//Matrix Initializations
void    matrix_init(Matrix *m, size_t rows, size_t columns);
void    matrix_set (Matrix *m, int row, int column, int32_t value);
int32_t matrix_get (const Matrix *m, int row, int column);

//Matrix Helper Functions
void matrix_print          (const Matrix *m);
void matrix_temporary_setup(Matrix *m);
Matrix matrix_transpose(const Matrix *m);

//Matrix Operations
Matrix matrix_addition      (const Matrix *a, const Matrix *b);
Matrix matrix_subtraction   (const Matrix *a, const Matrix *b);
Matrix matrix_multiplication(const Matrix *a, const Matrix *b);

#endif