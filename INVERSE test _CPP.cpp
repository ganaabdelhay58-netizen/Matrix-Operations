#ifndef INVERSE_CPP
#define INVERSE_CPP
#include <algorithm>
#define NO_YASMIN_MAIN
#include "working_test_for_yasmin.cpp"

// inverse : returns false if the matrix is not square or has no inverse
bool inverse(Matrix& a, Matrix& result)
{
    int n = a.getRows();
    if (n == 0 || n != a.getColumns())
    {
        return false;
    }

    //  right side starts as identity
    vector<vector<complex<double>>> m(n, vector<complex<double>>(n));
    vector<vector<complex<double>>> inv(n, vector<complex<double>>(n));
    vector<double> colMax(n, 0);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            complex<float> x;
            a.getValue(i, j, x);
            m[i][j] = complex<double>(x.real(), x.imag());
            colMax[j] = max(colMax[j], abs(m[i][j]));
        }
        inv[i][i] = 1;
    }

    for (int col = 0; col < n; col++)
    {
        // find the largest pivot
        int pivot = col;
        for (int i = col + 1; i < n; i++)
        {
            if (abs(m[i][col]) > abs(m[pivot][col]))
            {
                pivot = i;
            }
        }
        // almost zero compared to its column -> singular
        if (abs(m[pivot][col]) <= 1e-7 * colMax[col])
        {
            return false;
        }
        swap(m[col], m[pivot]);
        swap(inv[col], inv[pivot]);

        // make the pivot equal to 1
        complex<double> p = m[col][col];
        for (int j = 0; j < n; j++)
        {
            m[col][j] /= p;
            inv[col][j] /= p;
        }

        // make the rest of the column zero
        for (int i = 0; i < n; i++)
        {
            if (i == col)
            {
                continue;
            }
            complex<double> factor = m[i][col];
            for (int j = 0; j < n; j++)
            {
                m[i][j] -= factor * m[col][j];
                inv[i][j] -= factor * inv[col][j];
            }
        }
    }

    result.setDimensions(n, n);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            result.setValue(i, j, complex<float>((float)inv[i][j].real(), (float)inv[i][j].imag()));
        }
    }
    return true;
}

#ifndef NO_INVERSE_MAIN
void testInverse(string name, string input, string expected)
{
    static Matrix A, C; // static because the object is large
    cout << name << endl;
    cout << "expected: " << expected << endl;
    cout << "Result:   ";
    if (A.parseMatrix(input) && inverse(A, C))
        printMatrix(C);
    else
        cout << "ERROR" << endl;
    cout << endl;
}

int main()
{
    testInverse("test 0 project example 5", "[1 -2.5;4 5.2]", "[0.3421 0.1645;-0.2632 0.0658]");
    testInverse("test 6 singular 3x3", "[1 2 3;4 5 6;7 8 9]", "ERROR");
    testInverse("test 1 real", "[1 2;3 4]", "[-2 1;1.5 -0.5]");
    testInverse("test 2 complex", "[1+2i 0;0 1]", "[0.2-0.4i 0;0 1]");
    testInverse("test 3 row swap", "[0 1 0;1 0 0;0 0 2]", "[0 1 0;1 0 0;0 0 0.5]");
    testInverse("test 4 singular", "[1 2;2 4]", "ERROR");
    testInverse("test 5 not square", "[1 2 3;4 5 6]", "ERROR");

    return 0;
}
#endif
#endif
