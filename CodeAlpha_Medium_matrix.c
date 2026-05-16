#include <stdio.h>

// Function to input a matrix
void inputMatrix(int matrix[10][10], int rows, int cols) {
    printf("Enter elements of the matrix (%d x %d):\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &matrix[i][j]);
        }
    }
}
// Function to display a matrix
void displayMatrix(int matrix[10][10], int rows, int cols) {
    printf("Matrix (%d x %d):\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function for matrix addition
void addMatrices(int A[10][10], int B[10][10], int result[10][10], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = A[i][j] + B[i][j];
        }
    }
}

// Function for matrix multiplication
void multiplyMatrices(int A[10][10], int B[10][10], int result[10][10], int r1, int c1, int c2) {
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            result[i][j] = 0;
            for (int k = 0; k < c1; k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transposeMatrix(int matrix[10][10], int transposed[10][10], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
}

// Main function
int main() {
    int A[10][10], B[10][10], result[10][10], transposed[10][10];
    int r1, c1, r2, c2;

    // Input for Matrix A
    printf("Enter rows and columns for Matrix A: ");
    scanf("%d%d", &r1, &c1);
    inputMatrix(A, r1, c1);

    // Input for Matrix B
    printf("Enter rows and columns for Matrix B: ");
    scanf("%d%d", &r2, &c2);
    inputMatrix(B, r2, c2);

    // Matrix Addition
    if (r1 == r2 && c1 == c2) {
        addMatrices(A, B, result, r1, c1);
        printf("\nResult of Matrix Addition:\n");
        displayMatrix(result, r1, c1);
    } else {
        printf("\nMatrix addition not possible (size mismatch).\n");
    }

    // Matrix Multiplication
    if (c1 == r2) {
        multiplyMatrices(A, B, result, r1, c1, c2);
        printf("\nResult of Matrix Multiplication:\n");
        displayMatrix(result, r1, c2);
    } else {
        printf("\nMatrix multiplication not possible (incompatible sizes).\n");
    }

    // Transpose of Matrix A
    transposeMatrix(A, transposed, r1, c1);
    printf("\nTranspose of Matrix A:\n");
    displayMatrix(transposed, c1, r1);

    return 0;
}