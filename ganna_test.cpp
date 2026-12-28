// bigger stack for Visual Studio (each Matrix is 80 KB)
#ifdef _MSC_VER
#pragma comment(linker, "/STACK:8388608")     //GANNA MOHAMMED ABDELAY 2500210
#endif
#include <iostream>
#include <string>
#include <complex>
#include "matrix.h"

using namespace std;

void printResult(string testName, bool result)
{
    cout << testName << ": ";
    cout << (result ? "PASS" : "FAIL") << endl;
}

void printMatrix(const Matrix& m)
{
    for (int i = 0; i < m.getRows(); i++)
    {
        for (int j = 0; j < m.getColumns(); j++)
        {
            complex<float> value;
            m.getValue(i, j, value);

            cout << value;

            if (j < m.getColumns() - 1)
                cout << " ";
        }
        cout << endl;
    }
}

int main()
{
    cout << "========== MATRIX TESTING ==========" << endl;

    // TEST 1: SET DIMENSIONS
    cout << "\nTEST 1: SET DIMENSIONS" << endl;

    Matrix A;

    printResult("Valid dimensions",
                A.setDimensions(2, 2));

    printResult("Zero rows",
                !A.setDimensions(0, 2));

    printResult("More than 100 rows",
                !A.setDimensions(101, 2));


    // TEST 2: GET DIMENSIONS
    cout << "\nTEST 2: GET DIMENSIONS" << endl;

    printResult("Rows",
                A.getRows() == 2);

    printResult("Columns",
                A.getColumns() == 2);


    // TEST 3: SET VALUE
    cout << "\nTEST 3: SET VALUE" << endl;

    printResult("Set valid value",
                A.setValue(0, 0, complex<float>(3, 4)));

    printResult("Set invalid position",
                !A.setValue(5, 5, complex<float>(1, 2)));


    // TEST 4: GET VALUE
    cout << "\nTEST 4: GET VALUE" << endl;

    complex<float> value;

    bool getSuccess = A.getValue(0, 0, value);

    printResult("Get valid value",
                getSuccess);

    printResult("Check real part",
                getSuccess && value.real() == 3);

    printResult("Check imaginary part",
                getSuccess && value.imag() == 4);

    printResult("Get invalid position",
                !A.getValue(5, 5, value));


    // TEST 5: PARSE REAL MATRIX
    cout << "\nTEST 5: PARSE REAL MATRIX" << endl;

    Matrix B;

    printResult("Parse real matrix",
                B.parseMatrix("[1 2; 3 4]"));

    cout << "Matrix B:" << endl;
    printMatrix(B);


    // TEST 6: PARSE COMPLEX MATRIX
    cout << "\nTEST 6: PARSE COMPLEX MATRIX" << endl;

    Matrix C;

    printResult("Parse complex matrix",
                C.parseMatrix("[1+2i 3-4i; 5i 6]"));

    cout << "Matrix C:" << endl;
    printMatrix(C);


    // TEST 7: INVALID INPUT
    cout << "\nTEST 7: INVALID INPUT" << endl;

    Matrix D;

    printResult("Empty matrix",
                !D.parseMatrix("[]"));

    printResult("Missing opening bracket",
                !D.parseMatrix("1 2; 3 4]"));

    printResult("Missing closing bracket",
                !D.parseMatrix("[1 2; 3 4"));

    printResult("Invalid character",
                !D.parseMatrix("[1 a; 3 4]"));

    printResult("Comma is not allowed",
                !D.parseMatrix("[1,2; 3,4]"));

    printResult("Invalid complex number",
                !D.parseMatrix("[3+-4i 2]"));


    // TEST 8: INVALID ROW DIMENSIONS
    cout << "\nTEST 8: INVALID ROW DIMENSIONS" << endl;

    printResult("Different row sizes",
                !D.parseMatrix("[1 2; 3]"));

    printResult("Empty row",
                !D.parseMatrix("[1 2;; 3 4]"));


    // TEST 9: MATRIX ADDITION
    cout << "\nTEST 9: MATRIX ADDITION" << endl;

    Matrix M1, M2, Result;

    M1.parseMatrix("[1 2; 3 4]");
    M2.parseMatrix("[5 6; 7 8]");

    bool addSuccess = M1.addMatrix(M2, Result);

    printResult("Add real matrices",
                addSuccess);

    if (addSuccess)
    {
        cout << "Result:" << endl;
        printMatrix(Result);
    }


    // TEST 10: COMPLEX ADDITION
    cout << "\nTEST 10: COMPLEX ADDITION" << endl;

    Matrix X, Y, Z;

    X.parseMatrix("[1+2i 3+4i]");
    Y.parseMatrix("[5+6i 7+8i]");

    bool complexAdd = X.addMatrix(Y, Z);

    printResult("Add complex matrices",
                complexAdd);

    if (complexAdd)
    {
        cout << "Result:" << endl;
        printMatrix(Z);
    }


    // TEST 11: DIFFERENT DIMENSIONS
    cout << "\nTEST 11: DIFFERENT DIMENSIONS" << endl;

    Matrix P, Q, R;

    P.parseMatrix("[1 2; 3 4]");
    Q.parseMatrix("[1 2 3]");

    printResult("Reject different dimensions",
                !P.addMatrix(Q, R));


    // TEST 12: ORIGINAL MATRICES
    cout << "\nTEST 12: ORIGINAL MATRICES" << endl;

    complex<float> originalValue;

    bool originalSuccess = M1.getValue(0, 0, originalValue);

    printResult("Original matrix unchanged",
                originalSuccess && originalValue.real() == 1
                && originalValue.imag() == 0);


    cout << "\n========== TESTING FINISHED ==========" << endl;

    return 0;
}
