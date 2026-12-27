//JANA SABER PART


#include "Matrix.h"
#include <iostream>
#include <string>
using namespace std;

//  Division

bool divideMatrix(const Matrix& a,
    const Matrix& b,
    Matrix& result)
{
    // B must be square
    if (b.getRows() != b.getColumns())
        return false;

    // Check compatible dimensions
    if (a.getColumns() != b.getRows())
        return false;

    Matrix invB;

    // Calculate inverse of B
    if (!inverse(b, invB))
        return false;

    // A / B = A * inverse(B)
    return multiplyMatrix(a, invB, result);
}


//  Operator Handling 

bool applyOperator(char op,
    const Matrix& a,
    const Matrix& b,
    Matrix& result)
{
    switch (op)
    {
    case '+':
        return a.addMatrix(b, result);

    case '-':
        return subtract(a, b, result);

    case '*':
        return multiplyMatrix(a, b, result);

    case '/':
        return divideMatrix(a, b, result);

    default:
        return false;
    }
}


//  Error Handling 

string explainError(char op,
    const Matrix& a,
    const Matrix& b)
{
    if (op != '+' && op != '-' &&
        op != '*' && op != '/')
        return "Unknown operator";

    if (op == '+' || op == '-')
    {
        if (a.getRows() != b.getRows() ||
            a.getColumns() != b.getColumns())
            return "Matrices must have the same dimensions";
    }

    if (op == '*')
    {
        if (a.getColumns() != b.getRows())
            return "Incompatible dimensions for multiplication";
    }

    if (op == '/')
    {
        if (b.getRows() != b.getColumns())
            return "Matrix B must be square";

        if (a.getColumns() != b.getRows())
            return "Incompatible dimensions for division";

        Matrix invB;

        if (!inverse(b, invB))
            return "Matrix B has no inverse";
    }

    return "";
}
