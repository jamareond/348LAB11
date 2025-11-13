#include "Matrix.h"
#include <iomanip>  // std::setw
#include <stdexcept>

//Helper to compute 1D index
static int idx(int n, int row, int col) {
    return row * n + col;
}

//constructors / destructor

Matrix::Matrix() : n(0), data(nullptr) {}

Matrix::Matrix(int size) : n(size) {
    if (n > 0) {
        data = new int[n * n];
        // initialize to 0
        for (int i = 0; i < n * n; ++i) {
            data[i] = 0;
        }
    } else {
        data = nullptr;
    }
}

Matrix::Matrix(const Matrix& other) : n(other.n) {
    if (n > 0) {
        data = new int[n * n];
        for (int i = 0; i < n * n; ++i) {
            data[i] = other.data[i];
        }
    } else {
        data = nullptr;
    }
}

Matrix& Matrix::operator=(const Matrix& other) {
    if (this == &other) {
        return *this;
    }

    // free existing data
    delete[] data;

    n = other.n;
    if (n > 0) {
        data = new int[n * n];
        for (int i = 0; i < n * n; ++i) {
            data[i] = other.data[i];
        }
    } else {
        data = nullptr;
    }

    return *this;
}

Matrix::~Matrix() {
    delete[] data;
}

//Accessors

int Matrix::get(int row, int col) const {
    return data[idx(n, row, col)];
}

void Matrix::set(int row, int col, int value) {
    data[idx(n, row, col)] = value;
}

// Printing 

void Matrix::print(const std::string& name) const {
    if (!name.empty()) {
        std::cout << name << " (size " << n << " x " << n << "):\n";
    }

    // Choose a width that keeps columns aligned
    const int width = 4;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << std::setw(width) << get(i, j);
        }
        std::cout << '\n';
    }
    std::cout << std::endl;
}

// Diagonal sums

int Matrix::mainDiagonalSum() const {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += get(i, i);
    }
    return sum;
}

int Matrix::secondaryDiagonalSum() const {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += get(i, n - 1 - i);
    }
    return sum;
}

//Operator overloading

// Practice 2: matrix addition
Matrix Matrix::operator+(const Matrix& other) const {
    if (n != other.n) {
        std::cerr << "Error: cannot add matrices of different sizes.\n";
        return Matrix();
    }

    Matrix result(n);
    for (int i = 0; i < n * n; ++i) {
        result.data[i] = data[i] + other.data[i];
    }
    return result;
}

// Practice 3: matrix multiplication
Matrix Matrix::operator*(const Matrix& other) const {
    if (n != other.n) {
        std::cerr << "Error: cannot multiply matrices of different sizes.\n";
        return Matrix();
    }

    Matrix result(n);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int sum = 0;
            for (int k = 0; k < n; ++k) {
                sum += get(i, k) * other.get(k, j);
            }
            result.set(i, j, sum);
        }
    }

    return result;
}

// Practice 5 swap rows

Matrix swapRows(Matrix m, int r1, int r2) {
    int n = m.size();
    if (r1 < 0 || r1 >= n || r2 < 0 || r2 >= n) {
        std::cerr << "Row indices out of range. No swap performed.\n";
        return m;
    }

    for (int col = 0; col < n; ++col) {
        int temp = m.get(r1, col);
        m.set(r1, col, m.get(r2, col));
        m.set(r2, col, temp);
    }

    std::cout << "Result after swapping rows " << r1 << " and " << r2 << ":\n";
    m.print();

    return m; //riginal is unchanged
}

// practice 6: swap columns

Matrix swapCols(Matrix m, int c1, int c2) {
    int n = m.size();
    if (c1 < 0 || c1 >= n || c2 < 0 || c2 >= n) {
        std::cerr << "Column indices out of range. No swap performed.\n";
        return m;
    }

    for (int row = 0; row < n; ++row) {
        int temp = m.get(row, c1);
        m.set(row, c1, m.get(row, c2));
        m.set(row, c2, temp);
    }

    std::cout << "Result after swapping columns " << c1 << " and " << c2 << ":\n";
    m.print();

    return m; //original (caller) is unchanged
}

// Practice 7: update element

void updateElement(Matrix& m, int row, int col, int value) {
    int n = m.size();
    if (row < 0 || row >= n || col < 0 || col >= n) {
        std::cerr << "Indices out of range. No update performed.\n";
        return;
    }

    m.set(row, col, value);
    std::cout << "Result after updating element at (" << row << ", " << col
              << ") to " << value << ":\n";
    m.print();
}