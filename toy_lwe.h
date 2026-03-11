#ifndef TOY_LWE_H
#define TOY_LWE_H

#include <stdint.h>
#include "matrix.h"

typedef struct {
    Matrix A;   /* N x N */
    Matrix t;   /* N x 1 */
} PublicKey;

typedef struct {
    Matrix s;   /* N x 1 */
} SecretKey;

typedef struct {
    PublicKey pk;
    SecretKey sk;
} KeyPair;

typedef struct {
    Matrix u;   /* 1 x N */
    Matrix v;   /* 1 x 1 */
} Ciphertext;

KeyPair   toy_keygen(void);
Ciphertext toy_encrypt_bit(const PublicKey *pk, int bit);
int       toy_decrypt_bit(const SecretKey *sk, const Ciphertext *ct);

#endif