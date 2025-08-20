/***
* Michelle Schemkes 
* mschemke 
* 2024 Fall CSE101 PA4
* MatrixTest.h 
* Testing file to test Matrix ADT
***/
#include <stdio.h>
#include <stdlib.h>
#include "Matrix.h"

int main() {
    // Initialize matrices
    int n = 3;
    Matrix A = newMatrix(n);
    Matrix B = newMatrix(n);

    // Test size and NNZ on new matrices
    printf("Size of A: %d, NNZ of A: %d\n", size(A), NNZ(A));
    printf("Size of B: %d, NNZ of B: %d\n", size(B), NNZ(B));

    // Populate matrix A
    changeEntry(A, 1, 1, 1.0);
    changeEntry(A, 1, 2, 2.0);
    changeEntry(A, 2, 2, 3.0);
    changeEntry(A, 3, 1, 4.0);
    changeEntry(A, 3, 3, 5.0);

    // Populate matrix B
    changeEntry(B, 1, 1, 6.0);
    changeEntry(B, 1, 3, 7.0);
    changeEntry(B, 2, 2, 8.0);
    changeEntry(B, 3, 3, 9.0);

    // Print matrices A and B
    printf("\nMatrix A:\n");
    printMatrix(stdout, A);
    printf("\nMatrix B:\n");
    printMatrix(stdout, B);

    // Test copy of A
    Matrix C = copy(A);
    printf("\nCopy of A (Matrix C):\n");
    printMatrix(stdout, C);

    // Test transpose of A
    Matrix T = transpose(A);
    printf("\nTranspose of A:\n");
    printMatrix(stdout, T);

    // Test scalar multiplication on A (e.g., 1.5 * A)
    Matrix scalarA = scalarMult(1.5, A);
    printf("\n1.5 * A:\n");
    printMatrix(stdout, scalarA);

    // Test addition A + B
    Matrix sumAB = sum(A, B);
    printf("\nA + B:\n");
    printMatrix(stdout, sumAB);

    // Test addition A + A
    Matrix sumAA = sum(A, A);
    printf("\nA + A:\n");
    printMatrix(stdout, sumAA);

    // Test subtraction B - A
    Matrix diffBA = diff(B, A);
    printf("\nB - A:\n");
    printMatrix(stdout, diffBA);

    // Test subtraction A - A (should result in zero matrix)
    Matrix diffAA = diff(A, A);
    printf("\nA - A (zero matrix):\n");
    printMatrix(stdout, diffAA);

    // Test product A * B
    Matrix prodAB = product(A, B);
    printf("\nA * B:\n");
    printMatrix(stdout, prodAB);

    // Test product B * B
    Matrix prodBB = product(B, B);
    printf("\nB * B:\n");
    printMatrix(stdout, prodBB);

    // Free all matrices
    freeMatrix(&A);
    freeMatrix(&B);
    freeMatrix(&C);
    freeMatrix(&T);
    freeMatrix(&scalarA);
    freeMatrix(&sumAB);
    freeMatrix(&sumAA);
    freeMatrix(&diffBA);
    freeMatrix(&diffAA);
    freeMatrix(&prodAB);
    freeMatrix(&prodBB);

    return 0;
}
