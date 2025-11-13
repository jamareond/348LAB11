#include <iostream>
#include <fstream>
#include <string>
#include "Matrix.h"

int main() {
    std::string filename;
    std::cout << "Enter input file name: ";
    std::cin >> filename;

    std::ifstream in(filename);
    if (!in) {
        std::cerr << "Could not open file: " << filename << std::endl;
        return 1;
    }

    int n;
    in >> n;
    if (!in || n <= 0) {
        std::cerr << "Invalid matrix size in file." << std::endl;
        return 1;
    }

    Matrix A(n);
    Matrix B(n);

    // Read first matrix
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int value;
            in >> value;
            if (!in) {
                std::cerr << "Error while reading matrix A." << std::endl;
                return 1;
            }
            A.set(i, j, value);
        }
    }

    // Read second matrix
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int value;
            in >> value;
            if (!in) {
                std::cerr << "Error while reading matrix B." << std::endl;
                return 1;
            }
            B.set(i, j, value);
        }
    }

    // Practice 1: display both matrices
    std::cout << "\n--- Original Matrices ---\n";
    A.print("Matrix A");
    B.print("Matrix B");

    // Practice 2: addition using operator overloading
    std::cout << "\n--- A + B (Matrix Addition) ---\n";
    Matrix C_add = A + B;
    C_add.print("A + B");

    // Practice 3: multiplication using operator overloading
    std::cout << "\n--- A * B (Matrix Multiplication) ---\n";
    Matrix C_mul = A * B;
    C_mul.print("A * B");

    // Practice 4: diagonal sums
    std::cout << "\n--- Diagonal Sums of Matrix A ---\n";
    int mainDiag = A.mainDiagonalSum();
    int secondaryDiag = A.secondaryDiagonalSum();
    std::cout << "Main diagonal sum: " << mainDiag << std::endl;
    std::cout << "Secondary diagonal sum: " << secondaryDiag << std::endl;

    // Practice 5: swap rows (by value, original A is not changed)
    std::cout << "\n--- Swap Rows (on a copy of A) ---\n";
    // default: swap 0 and 1, but function allows any valid indices
    Matrix A_rows_swapped = swapRows(A);

    // Practice 6: swap columns (by value, original A is not changed)
    std::cout << "\n--- Swap Columns (on a copy of A) ---\n";
    // default: swap 0 and 1, but function allows any valid indices
    Matrix A_cols_swapped = swapCols(A);

    // Practice 7: update an element (this time we DO modify the original A)
    std::cout << "\n--- Update Element in Matrix A ---\n";
    // defaults: row = 0, col = 0, value = 100
    updateElement(A);

    std::cout << "Final Matrix A after updateElement():\n";
    A.print("Matrix A");

    return 0;
}