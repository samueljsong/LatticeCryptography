#include <stdio.h>
#include "matrix.h"
#include <stdint.h>
#include <inttypes.h>

// Function to initialize a matrix with zeros
void matrix_init(Matrix *m, size_t rows, size_t columns) {

    if (rows > MATRIX_SIZE) rows = MATRIX_SIZE;
    if (columns > MATRIX_SIZE) columns = MATRIX_SIZE;

    m->rows = rows;
    m->columns = columns;

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < columns; j++) {
            m->matrix_values[i][j] = 0;
        }
    }
}

void matrix_set(Matrix *m, int row, int column, int32_t value){
    if (row >= 0 && row < m->rows && column >= 0 && column < m->columns){
        m -> matrix_values[row][column] = value;
    }
}

int32_t matrix_get(const Matrix *m, int row, int column)
{
    if (row >= 0 && row < (int)m->rows && column >= 0 && column < (int)m->columns) {
        return m->matrix_values[row][column];
    }
    return 0;
}

void matrix_print(const Matrix *m)
{
    for (int i = 0; i < m->rows; i++){
        for (int j = 0; j < m->columns; j++){
            printf("%" PRId32 " ", m->matrix_values[i][j]);
        }
        printf("\n");
    }
}

void matrix_temporary_setup(Matrix *m)
{
    int value = 1;

    for (int i = 0; i < m->rows; i++){
        for (int j = 0; j < m->columns; j++){
            m->matrix_values[i][j] = value;
            value++;
        }
    }
}

Matrix matrix_transpose(const Matrix *m)
{
    Matrix result;
    matrix_init(&result, m->columns, m->rows);

    for (int i = 0; i < m->rows; i++){
        for (int j = 0; j < m->columns; j++){
            result.matrix_values[j][i] = m->matrix_values[i][j];
        }
    }

    return result;
}

Matrix matrix_multiplication(const Matrix *a, const Matrix *b)
{
    Matrix result;

    // dimension check: a is (rows x cols), b must be (cols x bcols)
    if (a->columns != b->rows) {
        matrix_init(&result, 0, 0); // or handle error your way
        return result;
    }

    matrix_init(&result, a->rows, b->columns);

    for (int i = 0; i < (int)a->rows; i++) {
        for (int j = 0; j < (int)b->columns; j++) {
            int32_t sum = 0;
            for (int k = 0; k < (int)a->columns; k++) {
                sum += a->matrix_values[i][k] * b->matrix_values[k][j];
            }
            result.matrix_values[i][j] = sum % Q;
        }
    }

    return result;
}