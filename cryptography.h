#include <stddef.h>
#include <stdint.h>
#include "matrix.h"

#ifndef CRYPTOGRAPHY_H
#define CRYPTOGRAPHY_H

#define N 3
#define Q 3329

// Public key: (A, t)
typedef struct {
    Matrix A;   // N x N
    Matrix t;   // N x 1
} PublicKey;

// Secret key: s
typedef struct {
    Matrix s;   // N x 1
} SecretKey;

// Keypair: ((A,t), s)
typedef struct {
    PublicKey pk;
    SecretKey sk;
} KeyPair;

// Ciphertext: (u, v)
typedef struct {
    Matrix u;   // 1 x N   (since r^T is 1xN and A is NxN)
    Matrix v;   // 1 x 1
} Ciphertext;

// --- API ---
KeyPair    key_gen(void);
Ciphertext encrypt(const PublicKey *pk, int32_t ptxt);
int32_t    decrypt(const SecretKey *sk, const Ciphertext *ctxt);

#endif