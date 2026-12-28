#include <iostream>
#include "matrix.h"
using namespace std;

bool subtract(Matrix &a, Matrix &b, Matrix &result);
void transpose(Matrix &a, Matrix &result);
void printMatrix(Matrix &m);

int main()
{
    Matrix A, B, C;

    cout << "TEST 1: SUBTRACTION" << endl;
    A.parseMatrix("[3.34567+2i 6;0 5+2i]");
    B.parseMatrix("[1+5i 1;-i 1]");
    subtract(A, B, C);
    cout << "Expected: [2.3457-3i 5;i 4+2i]" << endl;
    cout << "Result:   ";
    printMatrix(C);

    cout << endl;
    cout << "TEST 2: DIFFERENT SIZES" << endl;
    A.parseMatrix("[1 2;3 4]");
    B.parseMatrix("[1 2 3]");
    cout << "Expected: ERROR" << endl;
    cout << "Result:   ";
    if (subtract(A, B, C))
        printMatrix(C);
    else
        cout << "ERROR" << endl;

    cout << endl;
    cout << "TEST 3: TRANSPOSE" << endl;
    A.parseMatrix("[1 -2.5;4 5.2]");
    transpose(A, C);
    cout << "Expected: [1 4;-2.5 5.2]" << endl;
    cout << "Result:   ";
    printMatrix(C);

    cout << endl;
    cout << "TEST 4: OUTPUT FORMAT" << endl;
    A.parseMatrix("[0.342105 2.50;3-1i 2000000]");
    cout << "Expected: [0.3421 2.5;3-i 2000000]" << endl;
    cout << "Result:   ";
    printMatrix(A);

    return 0;
}
