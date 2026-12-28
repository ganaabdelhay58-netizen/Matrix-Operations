// test_determinant.cpp - Student 4
// Determinant + square check + singular check
#include <iostream>
#include <complex>
#include "Matrix.h"
using namespace std;

bool isValidSquare(const Matrix &m) {
    return m.isSquare() && m.getRows() > 0 && m.getRows() <= MAX_SIZE;
}

// Gaussian elimination. Returns false if the matrix is not square.
bool determinant(const Matrix &m, double &detRe, double &detIm, bool &singular) {
    if (!isValidSquare(m))
        return false;

    int n = m.getRows();
    static complex<double> a[MAX_SIZE][MAX_SIZE]; // working copy
    double colMax[MAX_SIZE] = {0};

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            Complex v = m.get(i, j);
            a[i][j] = complex<double>(v.getRe(), v.getIm());
            if (abs(a[i][j]) > colMax[j])
                colMax[j] = abs(a[i][j]);
        }

    complex<double> det = 1;
    singular = false;

    for (int k = 0; k < n; k++) {
        // 1) find the largest value in column k (pivot)
        int p = k;
        for (int i = k + 1; i < n; i++)
            if (abs(a[i][k]) > abs(a[p][k]))
                p = i;

        // 2) pivot is (almost) zero: the matrix is singular
        if (abs(a[p][k]) <= 1e-7 * colMax[k]) {
            det = 0;
            singular = true;
            break;
        }

        // 3) swapping two rows changes the sign
        if (p != k) {
            for (int j = 0; j < n; j++)
                swap(a[k][j], a[p][j]);
            det = -det;
        }

        // 4) multiply by the pivot
        det *= a[k][k];

        // 5) make the values below the pivot zero
        for (int i = k + 1; i < n; i++) {
            complex<double> factor = a[i][k] / a[k][k];
            for (int j = k; j < n; j++)
                a[i][j] -= factor * a[k][j];
        }
    }

    detRe = det.real();
    detIm = det.imag();
    // remove tiny rounding leftovers
    if (abs(detIm) <= 1e-12 * abs(detRe)) detIm = 0;
    if (abs(detRe) <= 1e-12 * abs(detIm)) detRe = 0;
    return true;
}

// For the Inverse part (square matrices only)
bool isSingular(const Matrix &m) {
    double detRe, detIm;
    bool singular = false;
    determinant(m, detRe, detIm, singular);
    return singular;
}

// ---------------- Test main ----------------
static Matrix m;

void runTest() {
    double re, im;
    bool singular;
    if (!determinant(m, re, im, singular)) {
        cout << "ERROR" << endl;
        return;
    }
    cout << re + 0.0;                      // real part
    if (im != 0)                           // imaginary part
        cout << (im > 0 ? "+" : "") << im << "i";
    cout << (singular ? " (singular)" : "") << endl;
}

int main() {
    // Test 1: [1 -2.5;4 5.2]  expected 15.2
    m.setSize(2, 2);
    m.set(0, 0, Complex(1, 0)); m.set(0, 1, Complex(-2.5, 0));
    m.set(1, 0, Complex(4, 0)); m.set(1, 1, Complex(5.2, 0));
    runTest();

    // Test 2: [1 2;2 4]  expected 0 (singular)
    m.set(0, 0, Complex(1, 0)); m.set(0, 1, Complex(2, 0));
    m.set(1, 0, Complex(2, 0)); m.set(1, 1, Complex(4, 0));
    runTest();

    // Test 3: [1+i 2;3 4-i]  expected -1+3i
    m.set(0, 0, Complex(1, 1)); m.set(0, 1, Complex(2, 0));
    m.set(1, 0, Complex(3, 0)); m.set(1, 1, Complex(4, -1));
    runTest();

    // Test 4: not square  expected ERROR
    m.setSize(2, 3);
    runTest();
    return 0;
}
