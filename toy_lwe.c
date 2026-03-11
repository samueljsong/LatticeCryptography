#include "toy_lwe.h"
#include "util.h"
#include "params.h"

/*
Blog-aligned toy scheme:

key_gen:
    A <- uniform
    s <- short
    e1 <- short
    t = A*s + e1

encrypt bit:
    m = bit ? Q/2 : 0
    r  <- short
    e2 <- short row vector
    e3 <- short scalar
    u = r^T*A + e2
    v = r^T*t + e3 + m

decrypt:
    m' = v - u*s
    decode by checking whether result is near 0 or near Q/2
*/

static int decode_bit_from_scalar(int32_t x)
{
    x = mod_q(x);

    if (x >= (Q / 4) && x < (3 * Q / 4)) {
        return 1;
    }
    return 0;
}

KeyPair toy_keygen(void)
{
    KeyPair kp;
    Matrix e1;
    Matrix As;

    gen_matrix_uniform(&kp.pk.A, N, N);
    gen_matrix_short(&kp.sk.s, N, 1);
    gen_matrix_short(&e1, N, 1);

    As = matrix_multiplication(&kp.pk.A, &kp.sk.s);
    kp.pk.t = matrix_addition(&As, &e1);

    return kp;
}

Ciphertext toy_encrypt_bit(const PublicKey *pk, int bit)
{
    Ciphertext ct;

    Matrix r;
    Matrix rT;
    Matrix e2;
    Matrix e3;
    Matrix m;
    Matrix rTA;
    Matrix rTt;
    Matrix tmp;

    gen_matrix_short(&r, N, 1);
    rT = matrix_transpose(&r);

    /* Note:
       blog writes e2 as a short vector added to u = r.T*A.
       In C, we keep dimensions explicit, so e2 is 1 x N here. */
    gen_matrix_short(&e2, 1, N);
    gen_matrix_short(&e3, 1, 1);

    matrix_init(&m, 1, 1);
    matrix_set(&m, 0, 0, bit ? (Q / 2) : 0);

    rTA = matrix_multiplication(&rT, &pk->A);
    ct.u = matrix_addition(&rTA, &e2);

    rTt = matrix_multiplication(&rT, &pk->t);
    tmp = matrix_addition(&rTt, &e3);
    ct.v = matrix_addition(&tmp, &m);

    return ct;
}

int toy_decrypt_bit(const SecretKey *sk, const Ciphertext *ct)
{
    Matrix us = matrix_multiplication(&ct->u, &sk->s);
    Matrix recovered = matrix_subtraction(&ct->v, &us);

    return decode_bit_from_scalar(matrix_get(&recovered, 0, 0));
}