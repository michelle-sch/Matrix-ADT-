/***
* Michelle Schemkes 
* mschemke 
* 2024 Fall CSE101 PA4
* Matrix.c 
* Matrix ADT function implementations
***/
#include <stdio.h>
#include <stdlib.h>
#include "Matrix.h"

struct MatrixObj {
    int size;
    int NNZ;
    List* rows; // array of Lists
};

// Constructors-Destructors

Matrix newMatrix(int n) {
    Matrix M = malloc(sizeof(struct MatrixObj));
    M->size = n;
    M->NNZ = 0;
    M->rows = calloc(n+1, sizeof(List)); // 1-based indexing
    for (int i = 1; i <= n; i++) {
        M->rows[i] = newList();
    }
    return M;
}

void freeMatrix(Matrix* pM) {
    if (pM != NULL && *pM != NULL) {
        for (int i = 1; i <= (*pM)->size; i++) {
            freeList(&((*pM)->rows[i]));
        }
        free((*pM)->rows);
        free(*pM);
        *pM = NULL;
    }
}

// Access functions

int size(Matrix M) {
    if (M == NULL) {
        fprintf(stderr, "Matrix Error: calling size() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    return M->size;
}

int NNZ(Matrix M) {
    if (M == NULL) {
        fprintf(stderr, "Matrix Error: calling NNZ() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    return M->NNZ;
}

bool equals(Matrix A, Matrix B) {
    if (A == NULL || B == NULL) {
        fprintf(stderr, "Matrix Error: calling equals() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if (A->size != B->size) {
        return false;
    }
    for (int i = 1; i <= A->size; i++) {
        if (!List_equals(A->rows[i], B->rows[i])) {  // Use List_equals
            return false;
        }
    }
    return true;
}

// Manipulation procedures

void makeZero(Matrix M) {
    if (M == NULL) {
        fprintf(stderr, "Matrix Error: calling makeZero() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 1; i <= M->size; i++) {
        clear(M->rows[i]);
    }
    M->NNZ = 0;
}

void changeEntry(Matrix M, int i, int j, double x) {
    if (M == NULL) {
        fprintf(stderr, "Matrix Error: calling changeEntry() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if (i < 1 || i > M->size || j < 1 || j > M->size) {
        fprintf(stderr, "Matrix Error: calling changeEntry() with invalid indices\n");
        exit(EXIT_FAILURE);
    }
    List row = M->rows[i];
    moveFront(row);
    while (index(row) >= 0) {
        Entry E = get(row);
        if (E->col == j) {
            if (x == 0.0) {
                delete(row);
                M->NNZ--;
            } else {
                E->value = x;
            }
            return;
        } else if (E->col > j) {
            break;
        }
        moveNext(row);
    }
    if (x != 0.0) {
        Entry E = malloc(sizeof(EntryObj));
        E->col = j;
        E->value = x;
        if (index(row) >= 0) {
            insertBefore(row, E);
        } else {
            append(row, E);
        }
        M->NNZ++;
    }
}

// Matrix Arithmetic operations

Matrix copy(Matrix A) {
    if (A == NULL) {
        fprintf(stderr, "Matrix Error: calling copy() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    Matrix M = newMatrix(A->size);
    for (int i = 1; i <= A->size; i++) {
        List L = A->rows[i];
        moveFront(L);
        while (index(L) >= 0) {
            Entry E = get(L);
            changeEntry(M, i, E->col, E->value);
            moveNext(L);
        }
    }
    return M;
}

Matrix transpose(Matrix A) {
    if (A == NULL) {
        fprintf(stderr, "Matrix Error: calling transpose() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    Matrix M = newMatrix(A->size);
    for (int i = 1; i <= A->size; i++) {
        List L = A->rows[i];
        moveFront(L);
        while (index(L) >= 0) {
            Entry E = get(L);
            changeEntry(M, E->col, i, E->value);
            moveNext(L);
        }
    }
    return M;
}

Matrix scalarMult(double x, Matrix A) {
    if (A == NULL) {
        fprintf(stderr, "Matrix Error: calling scalarMult() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    Matrix M = newMatrix(A->size);
    for (int i = 1; i <= A->size; i++) {
        List L = A->rows[i];
        moveFront(L);
        while (index(L) >= 0) {
            Entry E = get(L);
            changeEntry(M, i, E->col, x * E->value);
            moveNext(L);
        }
    }
    return M;
}

Matrix sum(Matrix A, Matrix B) {
    if (A == NULL || B == NULL) {
        fprintf(stderr, "Matrix Error: calling sum() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if (A->size != B->size) {
        fprintf(stderr, "Matrix Error: calling sum() on matrices of different sizes\n");
        exit(EXIT_FAILURE);
    }
    if (A == B) {
        return scalarMult(2.0, A);
    }
    Matrix M = newMatrix(A->size);
    for (int i = 1; i <= A->size; i++) {
        List LA = A->rows[i];
        List LB = B->rows[i];
        moveFront(LA);
        moveFront(LB);
        while (index(LA) >= 0 || index(LB) >= 0) {
            Entry EA = (index(LA) >= 0) ? get(LA) : NULL;
            Entry EB = (index(LB) >= 0) ? get(LB) : NULL;
            int colA = (EA != NULL) ? EA->col : A->size + 1;
            int colB = (EB != NULL) ? EB->col : A->size + 1;
            if (colA == colB) {
                double value = EA->value + EB->value;
                if (value != 0.0) {
                    changeEntry(M, i, colA, value);
                }
                moveNext(LA);
                moveNext(LB);
            } else if (colA < colB) {
                changeEntry(M, i, colA, EA->value);
                moveNext(LA);
            } else {
                changeEntry(M, i, colB, EB->value);
                moveNext(LB);
            }
        }
    }
    return M;
}

Matrix diff(Matrix A, Matrix B) {
    if (A == NULL || B == NULL) {
        fprintf(stderr, "Matrix Error: calling diff() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if (A->size != B->size) {
        fprintf(stderr, "Matrix Error: calling diff() on matrices of different sizes\n");
        exit(EXIT_FAILURE);
    }
    if (A == B) {
        return newMatrix(A->size);
    }
    Matrix M = newMatrix(A->size);
    for (int i = 1; i <= A->size; i++) {
        List LA = A->rows[i];
        List LB = B->rows[i];
        moveFront(LA);
        moveFront(LB);
        while (index(LA) >= 0 || index(LB) >= 0) {
            Entry EA = (index(LA) >= 0) ? get(LA) : NULL;
            Entry EB = (index(LB) >= 0) ? get(LB) : NULL;
            int colA = (EA != NULL) ? EA->col : A->size + 1;
            int colB = (EB != NULL) ? EB->col : A->size + 1;
            if (colA == colB) {
                double value = EA->value - EB->value;
                if (value != 0.0) {
                    changeEntry(M, i, colA, value);
                }
                moveNext(LA);
                moveNext(LB);
            } else if (colA < colB) {
                changeEntry(M, i, colA, EA->value);
                moveNext(LA);
            } else {
                changeEntry(M, i, colB, -EB->value);
                moveNext(LB);
            }
        }
    }
    return M;
}

static double vectorDot(List P, List Q) {
    double sum = 0.0;
    moveFront(P);
    moveFront(Q);
    while (index(P) >= 0 && index(Q) >= 0) {
        Entry EP = get(P);
        Entry EQ = get(Q);
        if (EP->col == EQ->col) {
            sum += EP->value * EQ->value;
            moveNext(P);
            moveNext(Q);
        } else if (EP->col < EQ->col) {
            moveNext(P);
        } else {
            moveNext(Q);
        }
    }
    return sum;
}

Matrix product(Matrix A, Matrix B) {
    if (A == NULL || B == NULL) {
        fprintf(stderr, "Matrix Error: calling product() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if (A->size != B->size) {
        fprintf(stderr, "Matrix Error: calling product() on matrices of different sizes\n");
        exit(EXIT_FAILURE);
    }
    Matrix M = newMatrix(A->size);
    Matrix T = transpose(B);
    for (int i = 1; i <= A->size; i++) {
        if (length(A->rows[i]) == 0) {
            continue;
        }
        for (int j = 1; j <= A->size; j++) {
            if (length(T->rows[j]) == 0) {
                continue;
            }
            double dot = vectorDot(A->rows[i], T->rows[j]);
            if (dot != 0.0) {
                changeEntry(M, i, j, dot);
            }
        }
    }
    freeMatrix(&T);
    return M;
}

void printMatrix(FILE* out, Matrix M) {
    if (M == NULL) {
        fprintf(stderr, "Matrix Error: calling printMatrix() on NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 1; i <= M->size; i++) {
        if (length(M->rows[i]) > 0) {
            fprintf(out, "%d: ", i);
            printList(out, M->rows[i]);
            fprintf(out, "\n");
        }
    }
}