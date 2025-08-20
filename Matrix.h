/***
* Michelle Schemkes 
* mschemke 
* 2024 Fall CSE101 PA4
* Matrix.h 
* Header file containing function declarations for Matrix ADT
***/
#ifndef MATRIX_H_INCLUDED
#define MATRIX_H_INCLUDED

#include <stdio.h>
#include <stdbool.h>
#include "List.h"

typedef struct MatrixObj* Matrix;

// Constructors-Destructors
Matrix newMatrix(int n);
void freeMatrix(Matrix* pM);

// Access functions
int size(Matrix M);
int NNZ(Matrix M);
bool equals(Matrix A, Matrix B);  // Function name remains 'equals'

// Manipulation procedures
void makeZero(Matrix M);
void changeEntry(Matrix M, int i, int j, double x);

// Matrix Arithmetic operations
Matrix copy(Matrix A);
Matrix transpose(Matrix A);
Matrix scalarMult(double x, Matrix A);
Matrix sum(Matrix A, Matrix B);
Matrix diff(Matrix A, Matrix B);
Matrix product(Matrix A, Matrix B);
void printMatrix(FILE* out, Matrix M);

#endif
