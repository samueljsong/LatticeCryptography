#include <stdlib.h>
#include <time.h>
#include "util.h"
#include "params.h"

void rng_seed(void)
{
    srand((unsigned int)time(NULL));
}

int32_t random_int_inclusive(int32_t min, int32_t max)
{
    int32_t range = max - min + 1;
    return min + (rand() % range);
}

void gen_matrix_uniform(Matrix *m, int rows, int cols)
{
    matrix_init(m, rows, cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix_set(m, i, j, random_int_inclusive(0, Q - 1));
        }
    }
}

void gen_matrix_short(Matrix *m, int rows, int cols)
{
    matrix_init(m, rows, cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix_set(m, i, j, random_int_inclusive(-BETA, BETA));
        }
    }
}