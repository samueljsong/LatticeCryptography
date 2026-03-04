#include <stdio.h>
#include "matrix.h"

int main(){
    Matrix matrix;
    matrix_init(&matrix, 3, 3);
    matrix_temporary_setup(&matrix);
    matrix_print(&matrix);

    printf("\nNow Printing Transposed\n");

    matrix_transpose(&matrix);
    matrix_print(&matrix);

    Matrix column_vector;
    matrix_init(&column_vector, 3, 1);
    matrix_temporary_setup(&column_vector);

    printf("\n");

    matrix_print(&column_vector);

    printf("\n");

    Matrix multiplied_matrix_value = matrix_multiplication(&matrix, &column_vector);

    matrix_print(&multiplied_matrix_value);

    return 0;
}