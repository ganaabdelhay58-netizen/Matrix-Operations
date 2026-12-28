// Yasmin
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <complex>
#include "matrix.h"
using namespace std;

const int DECIMALS = 4;

bool sameSize(Matrix &a, Matrix &b)
{
    return a.getRows() == b.getRows() && a.getColumns() == b.getColumns();
}

// subtraction
bool subtract(Matrix &a, Matrix &b, Matrix &result)
{
    if (!sameSize(a, b))
    {
        return false;
    }
    result.setDimensions(a.getRows(), a.getColumns());

    for (int i = 0; i < a.getRows(); i++)
    {
        for (int j = 0; j < a.getColumns(); j++)
        {
            complex<float> x, y;
            a.getValue(i, j, x);
            b.getValue(i, j, y);
            result.setValue(i, j, x - y);
        }
    }
    return true;
}

// transpose
void transpose(Matrix &a, Matrix &result)
{
    result.setDimensions(a.getColumns(), a.getRows());

    for (int i = 0; i < a.getRows(); i++)
    {
        for (int j = 0; j < a.getColumns(); j++)
        {
            complex<float> x;
            a.getValue(i, j, x);
            result.setValue(j, i, x);
        }
    }
}

// round to 4 decimals
float roundNumber(float value)
{
    float rounded = floor(fabs(value) * pow(10.0, DECIMALS) + 0.5) / pow(10.0, DECIMALS);
    if (value < 0 && rounded != 0)
    {
        rounded = -rounded;
    }
    return rounded;
}

// number to string
string formatNumber(float value)
{
    ostringstream ss;
    if (fabs(value) >= 1000000)
    {
        ss << fixed << setprecision(0) << value;
    }
    else
    {
        ss << setprecision(7) << roundNumber(value);
    }
    return ss.str();
}

// complex to string
string formatComplex(float re, float im)
{
    re = roundNumber(re);
    im = roundNumber(im);
    if (im == 0)
    {
        return formatNumber(re);
    }

    string imagText = formatNumber(im) + "i";
    if (im == 1)
    {
        imagText = "i";
    }
    if (im == -1)
    {
        imagText = "-i";
    }

    if (re == 0)
    {
        return imagText;
    }
    if (im > 0)
    {
        return formatNumber(re) + "+" + imagText;
    }
    return formatNumber(re) + imagText;
}

// matrix to string
string matrixToString(Matrix &m)
{
    string text = "[";
    for (int i = 0; i < m.getRows(); i++)
    {
        if (i > 0)
        {
            text += ";";
        }
        for (int j = 0; j < m.getColumns(); j++)
        {
            if (j > 0)
            {
                text += " ";
            }
            complex<float> x;
            m.getValue(i, j, x);
            text += formatComplex(x.real(), x.imag());
        }
    }
    return text + "]";
}

void printMatrix(Matrix &m)
{
    cout << matrixToString(m) << endl;
}
