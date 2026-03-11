#include <stdio.h>
#include <inttypes.h>
#include "matrix.h"

int32_t mod_q(int32_t x)
{
    int32_t r = x % Q;
    return (r < 0) ? (r + Q) : r;
}

void matrix_zero(Matrix *m)
{
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            m->matrix_values[i][j] = 0;
        }
    }
}

void matrix_init(Matrix *m, size_t rows, size_t columns)
{
    if (rows > MATRIX_SIZE) rows = MATRIX_SIZE;
    if (columns > MATRIX_SIZE) columns = MATRIX_SIZE;

    m->rows = rows;
    m->columns = columns;
    matrix_zero(m);
}

void matrix_set(Matrix *m, int row, int col, int32_t value)
{
    if (row >= 0 && row < (int)m->rows &&
        col >= 0 && col < (int)m->columns) {
        m->matrix_values[row][col] = mod_q(value);
    }
}

int32_t matrix_get(const Matrix *m, int row, int col)
{
    if (row >= 0 && row < (int)m->rows &&
        col >= 0 && col < (int)m->columns) {
        return m->matrix_values[row][col];
    }
    return 0;
}

void matrix_print(const Matrix *m)
{
    for (int i = 0; i < (int)m->rows; i++) {
        for (int j = 0; j < (int)m->columns; j++) {
            printf("%" PRId32 " ", m->matrix_values[i][j]);
        }
        printf("\n");
    }
}

Matrix matrix_transpose(const Matrix *m)
{
    Matrix result;
    matrix_init(&result, m->columns, m->rows);

    for (int i = 0; i < (int)m->rows; i++) {
        for (int j = 0; j < (int)m->columns; j++) {
            result.matrix_values[j][i] = m->matrix_values[i][j];
        }
    }
    return result;
}

Matrix matrix_addition(const Matrix *a, const Matrix *b)
{
    Matrix result;
    if (a->rows != b->rows || a->columns != b->columns) {
        matrix_init(&result, 0, 0);
        return result;
    }

    matrix_init(&result, a->rows, a->columns);

    for (int i = 0; i < (int)a->rows; i++) {
        for (int j = 0; j < (int)a->columns; j++) {
            result.matrix_values[i][j] =
                mod_q(a->matrix_values[i][j] + b->matrix_values[i][j]);
        }
    }
    return result;
}

Matrix matrix_subtraction(const Matrix *a, const Matrix *b)
{
    Matrix result;
    if (a->rows != b->rows || a->columns != b->columns) {
        matrix_init(&result, 0, 0);
        return result;
    }

    matrix_init(&result, a->rows, a->columns);

    for (int i = 0; i < (int)a->rows; i++) {
        for (int j = 0; j < (int)a->columns; j++) {
            result.matrix_values[i][j] =
                mod_q(a->matrix_values[i][j] - b->matrix_values[i][j]);
        }
    }
    return result;
}

Matrix matrix_multiplication(const Matrix *a, const Matrix *b)
{
    Matrix result;

    if (a->columns != b->rows) {
        matrix_init(&result, 0, 0);
        return result;
    }

    matrix_init(&result, a->rows, b->columns);

    for (int i = 0; i < (int)a->rows; i++) {
        for (int j = 0; j < (int)b->columns; j++) {
            int32_t sum = 0;
            for (int k = 0; k < (int)a->columns; k++) {
                sum += a->matrix_values[i][k] * b->matrix_values[k][j];
            }
            result.matrix_values[i][j] = mod_q(sum);
        }
    }

    return result;
}