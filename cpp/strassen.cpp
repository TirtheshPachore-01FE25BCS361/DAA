#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>

using namespace std;

using Matrix = vector<vector<long long>>;

// Computes C = A + B for n x n matrices.
Matrix addMatrix(const Matrix& A, const Matrix& B) {
    int n = (int)A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

// Computes C = A - B for n x n matrices.
Matrix subMatrix(const Matrix& A, const Matrix& B) {
    int n = (int)A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

// Conventional O(n^3) matrix multiplication (also used as base case below cutoff).
Matrix conventionalMultiply(const Matrix& A, const Matrix& B) {
    int n = (int)A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            long long aik = A[i][k];
            for (int j = 0; j < n; ++j) {
                C[i][j] += aik * B[k][j];
            }
        }
    }
    return C;
}

// Recursive Strassen multiplication for power-of-2 square matrices.
Matrix strassenCore(const Matrix& A, const Matrix& B, int cutoff) {
    int n = (int)A.size();
    if (n == 1) {
        return {{A[0][0] * B[0][0]}};
    }
    if (n <= cutoff) {
        return conventionalMultiply(A, B);
    }

    int half = n / 2;
    Matrix A11(half, vector<long long>(half)), A12(half, vector<long long>(half));
    Matrix A21(half, vector<long long>(half)), A22(half, vector<long long>(half));
    Matrix B11(half, vector<long long>(half)), B12(half, vector<long long>(half));
    Matrix B21(half, vector<long long>(half)), B22(half, vector<long long>(half));

    // Partition A and B into four quadrants of size (n/2) x (n/2).
    for (int i = 0; i < half; ++i) {
        for (int j = 0; j < half; ++j) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + half];
            A21[i][j] = A[i + half][j];
            A22[i][j] = A[i + half][j + half];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + half];
            B21[i][j] = B[i + half][j];
            B22[i][j] = B[i + half][j + half];
        }
    }

    // Compute Strassen's 7 recursive products M1..M7.
    Matrix M1 = strassenCore(addMatrix(A11, A22), addMatrix(B11, B22), cutoff);
    Matrix M2 = strassenCore(addMatrix(A21, A22), B11, cutoff);
    Matrix M3 = strassenCore(A11, subMatrix(B12, B22), cutoff);
    Matrix M4 = strassenCore(A22, subMatrix(B21, B11), cutoff);
    Matrix M5 = strassenCore(addMatrix(A11, A12), B22, cutoff);
    Matrix M6 = strassenCore(subMatrix(A21, A11), addMatrix(B11, B12), cutoff);
    Matrix M7 = strassenCore(subMatrix(A12, A22), addMatrix(B21, B22), cutoff);

    // Recombine M1..M7 into result quadrants C11, C12, C21, C22.
    Matrix C11 = addMatrix(subMatrix(addMatrix(M1, M4), M5), M7);
    Matrix C12 = addMatrix(M3, M5);
    Matrix C21 = addMatrix(M2, M4);
    Matrix C22 = addMatrix(subMatrix(addMatrix(M1, M3), M2), M6);

    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < half; ++i) {
        for (int j = 0; j < half; ++j) {
            C[i][j] = C11[i][j];
            C[i][j + half] = C12[i][j];
            C[i + half][j] = C21[i][j];
            C[i + half][j + half] = C22[i][j];
        }
    }
    return C;
}

// Public wrapper: handles arbitrary n x n dimensions via zero-padding to next power of 2.
Matrix strassenMultiply(const Matrix& A, const Matrix& B, int cutoff = 1) {
    int n = (int)A.size();
    if (n == 0) return {};

    int m = 1;
    while (m < n) m <<= 1;

    if (m == n) {
        return strassenCore(A, B, cutoff);
    }

    Matrix Ap(m, vector<long long>(m, 0));
    Matrix Bp(m, vector<long long>(m, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            Ap[i][j] = A[i][j];
            Bp[i][j] = B[i][j];
        }
    }

    Matrix Cp = strassenCore(Ap, Bp, cutoff);
    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = Cp[i][j];
    return C;
}

int main() {
    int n;
    cout << "Enter matrix dimension n: ";
    if (!(cin >> n) || n <= 0) return 0;

    Matrix A(n, vector<long long>(n)), B(n, vector<long long>(n));
    cout << "Enter matrix A (" << n << "x" << n << "):\n";
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> A[i][j];

    cout << "Enter matrix B (" << n << "x" << n << "):\n";
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> B[i][j];

    Matrix C = strassenMultiply(A, B, 1);
    cout << "Product C = A * B:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << C[i][j] << (j + 1 == n ? "" : " ");
        }
        cout << "\n";
    }
    return 0;
}
