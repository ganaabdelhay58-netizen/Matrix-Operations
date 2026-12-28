// CSE231s - Matrix Operations (final program)
#include <iostream>
#include <string>
#include "matrix.h"
#define NO_DET_MAIN
#include "test_determinant.cpp"
using namespace std;

// bigger stack for Visual Studio
#ifdef _MSC_VER
#pragma comment(linker, "/STACK:8388608")
#endif



int main()
{
    static Matrix A, B, C;
    string line, op;

    // matrix A
    cout << "Enter matrix A: ";
    getline(cin, line);
    line.erase(line.find_last_not_of(" \t\r") + 1);
    line.erase(0, line.find_first_not_of(" \t"));
    if (line.find_first_not_of("0123456789.+-ieE ;[]") != string::npos ||
        line.find(";]") != string::npos || !A.parseMatrix(line))
    {
        cout << "ERROR" << endl;
        return 0;
    }

    // operation
    cout << "Enter operation (+ - * / ^ T I D): ";
    getline(cin, op);
    op.erase(op.find_last_not_of(" \t\r") + 1);
    op.erase(0, op.find_first_not_of(" \t"));
    if (op.size() != 1 || string("+-*/^TID").find(op) == string::npos)
    {
        cout << "ERROR" << endl;
        return 0;
    }

    // perform operation
    switch (op[0])
    {
        case '+':
        case '-':
        case '*':
        case '/':
        {
            // matrix B
            cout << "Enter matrix B: ";
            getline(cin, line);
            line.erase(line.find_last_not_of(" \t\r") + 1);
            line.erase(0, line.find_first_not_of(" \t"));

            if (line.find_first_not_of("0123456789.+-ieE ;[]") != string::npos ||
                line.find(";]") != string::npos || !B.parseMatrix(line))
            {
                cout << "ERROR" << endl;
                return 0;
            }

            switch (op[0])
            {
                case '+':
                    success = addMatrix(A, B, C);
                    break;

                case '-':
                    success = subtractMatrix(A, B, C);
                    break;

                case '*':
                    success = multiplyMatrix(A, B, C);
                    break;

                case '/':
                    success = divideMatrix(A, B, C);
                    break;
            }

            break;
        }

        case '^':
        {
            cout << "Enter power: ";
            getline(cin, line);
            line.erase(line.find_last_not_of(" \t\r") + 1);
            line.erase(0, line.find_first_not_of(" \t"));

            // at most 3 digits, a huge power would freeze the program
            if (line.empty() || line.size() > 3 ||
                line.find_first_not_of("0123456789") != string::npos)
            {
                cout << "ERROR" << endl;
                return 0;
            }

            success = powerMatrix(A, stoi(line), C);
            break;
        }

        case 'T':
            success = transpose(A, C);
            break;

        case 'I':
            success = inverse(A, C);
            break;

        case 'D':
        {
            static det::Matrix d;
            static_cast<Matrix&>(d) = A;

            double re, im;
            bool singular;

            if (!det::determinant(d, re, im, singular) ||
                !isfinite((float)re) || !isfinite((float)im))
            {
                cout << "ERROR" << endl;
                return 0;
            }

            cout << formatComplex((float)re, (float)im) << endl;
            return 0;
        }
    }

    if (!success)
    {
        cout << "ERROR" << endl;
        return 0;
    }

    // result too large (inf or nan)
    for (int i = 0; i < C.getRows(); i++)
        for (int j = 0; j < C.getColumns(); j++)
        {
            complex<float> v;
            C.getValue(i, j, v);
            if (!isfinite(v.real()) || !isfinite(v.imag()))
            {
                cout << "ERROR" << endl;
                return 0;
            }
        }

    printMatrix(C);
    return 0;
}

