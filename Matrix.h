#ifndef MATRIX_H
#define MATRIX_H

#include <string>
#include <iostream>

class Matrix {
private:
    int n;      // size (n x n)
    int* data;  // flat array of size n*n

public:
    // Constructors / destructor
    Matrix();                 // default
    Matrix(int size);         // create size x size matrix
    Matrix(const Matrix& other);            // copy constructor
    Matrix& operator=(const Matrix& other); // copy assignment
    ~Matrix();                // destructor

    int size() const { return n; }

    // Accessors
    int get(int row, int col) const;
    void set(int row, int col, int value);

    // Printing
    void print(const std::string& name = "") const;

    // Diagonal sums
    int mainDiagonalSum() const;
    int secondaryDiagonalSum() const;

    // Operator overloading
    Matrix operator+(const Matrix& other) const; // matrix addition
    Matrix operator*(const Matrix& other) const; // matrix multiplication
};

// Practice 5: swap rows (Matrix passed by value so original is not modified)
Matrix swapRows(Matrix m, int r1 = 0, int r2 = 1);

// Practice 6: swap columns (Matrix passed by value so original is not modified)
Matrix swapCols(Matrix m, int c1 = 0, int c2 = 1);

// Practice 7: update element (Matrix passed by reference so original IS modified)
void updateElement(Matrix& m, int row = 0, int col = 0, int value = 100);

#endif // MATRIX_H