#ifndef UTIL_H
#define UTIL_H

#include "matrix.h"

void rng_seed(void);
int32_t random_int_inclusive(int32_t min, int32_t max);

void gen_matrix_uniform(Matrix *m, int rows, int cols);
void gen_matrix_short(Matrix *m, int rows, int cols);

#endif