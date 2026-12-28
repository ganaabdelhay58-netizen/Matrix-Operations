// Determinant.h - Student 4
#ifndef DETERMINANT_H
#define DETERMINANT_H

#include <cmath>
#include "Matrix.h"
using namespace std;

// Returns true if the matrix is square and its size is valid
bool isValidSquare(const Matrix &m) {
    return m.isSquare() && m.getRows() > 0 && m.getRows() <= MAX_SIZE;
}

// Calculates the determinant using Gaussian elimination.
// m            : the input matrix (not modified)
// detRe, detIm : real and imaginary parts of the result
// singular     : true if the matrix has no inverse
// Returns false if the matrix is not square (the caller prints ERROR).
bool determinant(const Matrix &m, double &detRe, double &detIm, bool &singular) {
    if (!isValidSquare(m))
        return false;

    int n = m.getRows();
    static double a[MAX_SIZE][MAX_SIZE]; // working copy: real parts
    static double b[MAX_SIZE][MAX_SIZE]; // working copy: imaginary parts
    double colMax[MAX_SIZE] = {0};       // largest value in each column

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            Complex value = m.get(i, j);
            a[i][j] = value.getRe();
            b[i][j] = value.getIm();
            double size = hypot(a[i][j], b[i][j]);
            if (size > colMax[j])
                colMax[j] = size;
        }
    }

    detRe = 1;
    detIm = 0;
    singular = false;

    for (int k = 0; k < n; k++) {
        // 1) choose the row with the largest value in column k (pivot)
        int p = k;
        for (int i = k + 1; i < n; i++)
            if (hypot(a[i][k], b[i][k]) > hypot(a[p][k], b[p][k]))
                p = i;

        // 2) if the pivot is (almost) zero, the determinant is zero.
        //    "almost" is needed because float values are not exact.
        if (hypot(a[p][k], b[p][k]) <= 1e-7 * colMax[k]) {
            detRe = 0;
            detIm = 0;
            singular = true;
            return true;
        }

        // 3) swapping two rows changes the sign of the determinant
        if (p != k) {
            for (int j = 0; j < n; j++) {
                double t = a[k][j]; a[k][j] = a[p][j]; a[p][j] = t;
                t = b[k][j]; b[k][j] = b[p][j]; b[p][j] = t;
            }
            detRe = -detRe;
            detIm = -detIm;
        }

        // 4) det = det * pivot   (complex multiplication)
        double pr = a[k][k], pi = b[k][k];
        double newRe = detRe * pr - detIm * pi;
        double newIm = detRe * pi + detIm * pr;
        detRe = newRe;
        detIm = newIm;

        // 5) make all values below the pivot equal to zero
        double den = pr * pr + pi * pi;
        for (int i = k + 1; i < n; i++) {
            // factor = a[i][k] / pivot   (complex division)
            double fr = (a[i][k] * pr + b[i][k] * pi) / den;
            double fi = (b[i][k] * pr - a[i][k] * pi) / den;
            for (int j = k; j < n; j++) {
                double oldRe = a[k][j], oldIm = b[k][j];
                a[i][j] -= fr * oldRe - fi * oldIm;
                b[i][j] -= fr * oldIm + fi * oldRe;
            }
        }
    }

    // remove tiny rounding leftovers, e.g. 5+1e-16i should be 5
    if (fabs(detIm) <= 1e-12 * fabs(detRe)) detIm = 0;
    if (fabs(detRe) <= 1e-12 * fabs(detIm)) detRe = 0;
    return true;
}

// Helper for the Inverse part: true if a SQUARE matrix has no inverse.
// Check isValidSquare() first; a non-square matrix returns false here.
bool isSingular(const Matrix &m) {
    double detRe, detIm;
    bool singular = false;
    determinant(m, detRe, detIm, singular);
    return singular;
}

#endif
