#include <stdio.h>
#include "matrix.h"
#include <stdint.h>
#include <inttypes.h>

// Function to initialize a matrix with zeros
void matrix_init(Matrix *m, size_t rows, size_t columns) {

    m->rows = rows;
    m->columns = columns;

    for (int i =0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            // -> arrow function to access the structs properties. same as (*m).data[i][j]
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
    if (row >= 0 && row < m->rows && column >=0 && column < m->columns){
        return m->matrix_values[row][column];
    }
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

void matrix_transpose(Matrix *m)
{
for (int row = 0; row < m->rows; row++){
    for (int column = 0; column < m->columns; column++){
        if (row == column)
            continue;

        if (column < row)
            continue;

        int32_t temporary_value       = m->matrix_values[row][column];
        m->matrix_values[row][column] = m->matrix_values[column][row];
        m->matrix_values[column][row] = temporary_value;
    }
}
}

/// @brief   : Does the Matrix Multiplication and applies Division by Q for the result
/// @param a : The 3 x 3 matrix 
/// @param b : The column vector 3 x 1 Matrix
/// @return  : Should return the new 3 x 1 Matrix
Matrix matrix_multiplication(const Matrix*a, const Matrix*b)
{
    Matrix result;
    matrix_init(&result, a->rows, b->columns);

    for (int i = 0; i < a->rows; i++){

        int val = 0;

        for (int j = 0; j < a->columns; j++){
            val += a->matrix_values[i][j] * b->matrix_values[j][0];
        }

        result.matrix_values[i][0] = val % Q;
    }

    return result;
}