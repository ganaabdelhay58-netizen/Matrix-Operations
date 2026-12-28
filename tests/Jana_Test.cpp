// bigger stack for Visual Studio (each Matrix is 80 KB)
#ifdef _MSC_VER
#pragma comment(linker, "/STACK:8388608")
#endif
#include <iostream>
#include <string>
#include <complex>
#include "matrix_1.h"

using namespace std;

// Functions from Student 6
bool divideMatrix(const Matrix&, const Matrix&, Matrix&);
bool applyOperator(char, const Matrix&, const Matrix&, Matrix&);
string explainError(char, const Matrix&, const Matrix&);

int main()
{
    Matrix A, B, result;

    A.setDimensions(2, 2);
    B.setDimensions(2, 2);

    // Matrix A
    A.setValue(0, 0, complex<float>(2, 0));
    A.setValue(0, 1, complex<float>(4, 0));
    A.setValue(1, 0, complex<float>(6, 0));
    A.setValue(1, 1, complex<float>(8, 0));

    // Matrix B
    B.setValue(0, 0, complex<float>(1, 0));
    B.setValue(0, 1, complex<float>(0, 0));
    B.setValue(1, 0, complex<float>(0, 0));
    B.setValue(1, 1, complex<float>(2, 0));

    char op;

    cout << "Enter operator (+, -, *, /): ";
    cin >> op;

    string error = explainError(op, A, B);

    if (error != "")
    {
        cout << "Error: " << error << endl;
        return 0;
    }

    if (applyOperator(op, A, B, result))
    {
        cout << "Result:" << endl;

        for (int i = 0; i < result.getRows(); i++)
        {
            for (int j = 0; j < result.getColumns(); j++)
            {
                complex<float> value;
                result.getValue(i, j, value);

                cout << value << "  ";
            }

            cout << endl;
        }
    }
    else
    {
        cout << "Operation failed!" << endl;
    }

    return 0;
}
