#include <stdio.h>
#include "matrix.h"

int main(){
    // This is the public matrix Alice and Bob agree on
    Matrix A;
    matrix_init(&A, 3, 3);
    matrix_temporary_setup(&A);
    printf("Public matrix A:\n");
    matrix_print(&A);

    // Alice's secret key = s (3x1)
    Matrix s;
    matrix_init(&s, 3, 1);
    matrix_set(&s, 0, 0, 0);
    matrix_set(&s, 1, 0, 1);
    matrix_set(&s, 2, 0, 0);

    printf("\n");

    printf("Alice's secret key s:\n");
    matrix_print(&s);

    // Alice computes t = A * s and sends t to Bob
    Matrix t = matrix_multiplication(&A, &s);
    printf("\n");
    printf("Alice computes t = A * s. This is sent to Bob\n");
    matrix_print(&t);

    // Bob's secret key = r (3x1)
    Matrix r;
    matrix_init(&r, 3, 1);
    matrix_set(&r, 0, 0, 1);
    matrix_set(&r, 1, 0, 2);
    matrix_set(&r, 2, 0, 3);

    printf("\nBob's secret key r:\n");
    matrix_print(&r);

    // rT is 1x3
    Matrix rT = matrix_transpose(&r);

    // Bob computes u = rT * A  (1x3)  and sends u to Alice
    Matrix u = matrix_multiplication(&rT, &A);
    printf("\nBob computes u = rT * A. This is sent to Alice\n");
    matrix_print(&u);

    // Alice computes v = u * s  (1x1)
    Matrix v = matrix_multiplication(&u, &s);
    printf("\nAlice computes v = u * s. This is to get the shared value\n");
    printf("\nAlice's computed value v:\n");
    matrix_print(&v);

    // Bob computes w = rT * t   (1x1)
    Matrix w = matrix_multiplication(&rT, &t);
    printf("\nBob computes w = rT * t. This is to get the shared value\n");
    printf("\nBob's computed value w:\n");
    matrix_print(&w);

    return 0;
}