#include "cryptography.h"
#include <stdlib.h>

static void setup_public_matrix(Matrix *A);
static void setup_secret_vector(Matrix *s);
static void setup_random_vector(Matrix *r);

KeyPair key_gen(void)
{
    KeyPair kp;

    matrix_init(&kp.pk.A, N, N);
    matrix_init(&kp.pk.t, N, 1);
    matrix_init(&kp.sk.s, N, 1);

    setup_public_matrix(&kp.pk.A);
    setup_secret_vector(&kp.sk.s);

    kp.pk.t = matrix_multiplication(&kp.pk.A, &kp.sk.s);

    return kp;
}

Ciphertext encrypt(const PublicKey *pk, int32_t ptxt)
{
    Ciphertext ctxt;
    Matrix r;
    Matrix rT;
    Matrix m;

    matrix_init(&r, N, 1);
    matrix_init(&m, 1, 1);

    setup_random_vector(&r);
    rT = matrix_transpose(&r);

    ctxt.u = matrix_multiplication(&rT, &pk->A);

    Matrix rt_times_t = matrix_multiplication(&rT, &pk->t);
    matrix_set(&m, 0, 0, ptxt);

    ctxt.v = matrix_addition(&rt_times_t, &m);

    return ctxt;
}

int32_t decrypt(const SecretKey *sk, const Ciphertext *ctxt)
{
    Matrix us = matrix_multiplication(&ctxt->u, &sk->s);
    Matrix m  = matrix_subtraction(&ctxt->v, &us);

    return matrix_get(&m, 0, 0);
}

static void setup_public_matrix(Matrix *A)
{
    matrix_temporary_setup(A);
}

static void setup_secret_vector(Matrix *s)
{
    matrix_set(s, 0, 0, 0);
    matrix_set(s, 1, 0, 1);
    matrix_set(s, 2, 0, 0);
}

static void setup_random_vector(Matrix *r)
{
    matrix_set(r, 0, 0, 1);
    matrix_set(r, 1, 0, 2);
    matrix_set(r, 2, 0, 3);
}