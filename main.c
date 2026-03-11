#include <stdio.h>
#include "toy_lwe.h"
#include "util.h"

int main(void)
{
    rng_seed();

    KeyPair kp = toy_keygen();

    printf("Public matrix A:\n");
    matrix_print(&kp.pk.A);

    printf("\nSecret vector s:\n");
    matrix_print(&kp.sk.s);

    printf("\nPublic vector t = A*s + e1:\n");
    matrix_print(&kp.pk.t);

    int bit0 = 0;
    Ciphertext ct0 = toy_encrypt_bit(&kp.pk, bit0);
    int dec0 = toy_decrypt_bit(&kp.sk, &ct0);

    printf("\n--- Encrypt bit 0 ---\n");
    printf("u:\n");
    matrix_print(&ct0.u);
    printf("v:\n");
    matrix_print(&ct0.v);
    printf("decrypted: %d\n", dec0);

    int bit1 = 1;
    Ciphertext ct1 = toy_encrypt_bit(&kp.pk, bit1);
    int dec1 = toy_decrypt_bit(&kp.sk, &ct1);

    printf("\n--- Encrypt bit 1 ---\n");
    printf("u:\n");
    matrix_print(&ct1.u);
    printf("v:\n");
    matrix_print(&ct1.v);
    printf("decrypted: %d\n", dec1);

    return 0;
}