// Sparse.c

#include <stdio.h>
#include <stdlib.h>
#include "Matrix.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: Sparse <input file> <output file>\n");
        exit(EXIT_FAILURE);
    }
    FILE* in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "Unable to open file %s for reading\n", argv[1]);
        exit(EXIT_FAILURE);
    }
    FILE* out = fopen(argv[2], "w");
    if (out == NULL) {
        fprintf(stderr, "Unable to open file %s for writing\n", argv[2]);
        exit(EXIT_FAILURE);
    }

    int n, aNNZ, bNNZ;
    fscanf(in, "%d %d %d", &n, &aNNZ, &bNNZ);

    Matrix A = newMatrix(n);
    Matrix B = newMatrix(n);

    // Read entries of A
    for (int k = 0; k < aNNZ; k++) {
        int i, j;
        double x;
        fscanf(in, "%d %d %lf", &i, &j, &x);
        changeEntry(A, i, j, x);
    }

    // Read entries of B
    for (int k = 0; k < bNNZ; k++) {
        int i, j;
        double x;
        fscanf(in, "%d %d %lf", &i, &j, &x);
        changeEntry(B, i, j, x);
    }

    // Perform operations and write to output file

    fprintf(out, "A has %d non-zero entries:\n", NNZ(A));
    printMatrix(out, A);
    fprintf(out, "\n");

    fprintf(out, "B has %d non-zero entries:\n", NNZ(B));
    printMatrix(out, B);
    fprintf(out, "\n");

    Matrix C;

    // (1.5)*A
    C = scalarMult(1.5, A);
    fprintf(out, "(1.5)*A =\n");
    printMatrix(out, C);
    fprintf(out, "\n");
    freeMatrix(&C);

    // A+B
    C = sum(A, B);
    fprintf(out, "A+B =\n");
    printMatrix(out, C);
    fprintf(out, "\n");
    freeMatrix(&C);

    // A+A
    C = sum(A, A);
    fprintf(out, "A+A =\n");
    printMatrix(out, C);
    fprintf(out, "\n");
    freeMatrix(&C);

    // B-A
    C = diff(B, A);
    fprintf(out, "B-A =\n");
    printMatrix(out, C);
    fprintf(out, "\n");
    freeMatrix(&C);

    // A-A
    C = diff(A, A);
    fprintf(out, "A-A =\n");
    printMatrix(out, C);
    fprintf(out, "\n");
    freeMatrix(&C);

    // Transpose(A)
    C = transpose(A);
    fprintf(out, "Transpose(A) =\n");
    printMatrix(out, C);
    fprintf(out, "\n");
    freeMatrix(&C);

    // A*B
    C = product(A, B);
    fprintf(out, "A*B =\n");
    printMatrix(out, C);
    fprintf(out, "\n");
    freeMatrix(&C);

    // B*B
    C = product(B, B);
    fprintf(out, "B*B =\n");
    printMatrix(out, C);
    fprintf(out, "\n");
    freeMatrix(&C);

    // Free matrices
    freeMatrix(&A);
    freeMatrix(&B);

    fclose(in);
    fclose(out);

    return 0;
}
