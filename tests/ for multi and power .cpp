#include <iostream>
#include <complex>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>
#include <cctype>

using namespace std;

class Matrix
{
private:
    int rows = 0;
    int columns = 0;
    complex<float> data[100][100];

    bool parseFloat(const string& str, float& value) const
    {
        if (str.empty())
            return false;

        try
        {
            size_t pos;
            value = stof(str, &pos);
            if (pos != str.length() || !isfinite(value))
                return false;
            return true;
        }
        catch (...)
        {
            return false;
        }
    }

    bool parseComplex(const string& str, complex<float>& value) const
    {
        if (str.empty())
            return false;

        size_t iPos = str.find('i');

        if (iPos == string::npos)
        {
            float realPart;
            if (!parseFloat(str, realPart))
                return false;
            value = complex<float>(realPart, 0);
            return true;
        }

        if (iPos != str.length() - 1)
            return false;

        string number = str.substr(0, iPos);

        if (number.empty() || number == "+" || number == "-")
        {
            float imaginaryPart = (number == "-") ? -1.0f : 1.0f;
            value = complex<float>(0, imaginaryPart);
            return true;
        }

        size_t separator = string::npos;
        for (size_t i = 1; i < number.length(); i++)
        {
            if ((number[i] == '+' || number[i] == '-') &&
                number[i - 1] != 'e' &&
                number[i - 1] != 'E')
            {
                separator = i;
                break;
            }
        }

        if (separator == string::npos)
        {
            float imaginaryPart;
            if (!parseFloat(number, imaginaryPart))
                return false;
            value = complex<float>(0, imaginaryPart);
            return true;
        }

        string realString = number.substr(0, separator);
        string imaginaryString = number.substr(separator + 1);

        float realPart, imaginaryPart;
        if (!parseFloat(realString, realPart))
            return false;

        if (imaginaryString.empty())
            imaginaryPart = 1.0f;
        else
        {
            if (imaginaryString[0] == '+' || imaginaryString[0] == '-')
                return false;
            if (!parseFloat(imaginaryString, imaginaryPart))
                return false;
        }

        if (number[separator] == '-')
            imaginaryPart = -imaginaryPart;

        value = complex<float>(realPart, imaginaryPart);
        return true;
    }

    bool parseRow(string rowString, vector<complex<float>>& currentRow) const
    {
        if (rowString.empty() || rowString.find(',') != string::npos)
            return false;

        stringstream elementStream(rowString);
        string element;

        while (elementStream >> element)
        {
            complex<float> value;
            if (!parseComplex(element, value))
                return false;

            currentRow.push_back(value);
            if (currentRow.size() > 100)
                return false;
        }

        return !currentRow.empty();
    }

public:
    bool setDimensions(int r, int c)
    {
        if (r <= 0 || c <= 0 || r > 100 || c > 100)
            return false;

        rows = r;
        columns = c;

        for (int i = 0; i < rows; i++)
            for (int j = 0; j < columns; j++)
                data[i][j] = complex<float>(0, 0);

        return true;
    }

    int getRows() const { return rows; }
    int getColumns() const { return columns; }

    bool setValue(int r, int c, complex<float> value)
    {
        if (r < 0 || r >= rows || c < 0 || c >= columns)
            return false;
        data[r][c] = value;
        return true;
    }

    bool getValue(int r, int c, complex<float>& value) const
    {
        if (r < 0 || r >= rows || c < 0 || c >= columns)
            return false;
        value = data[r][c];
        return true;
    }

    bool parseMatrix(const string& input)
    {
        if (input.length() < 3 || input.front() != '[' || input.back() != ']')
            return false;

        string content = input.substr(1, input.length() - 2);
        if (content.empty())
            return false;

        vector<vector<complex<float>>> matrixData;
        stringstream rowStream(content);
        string rowString;

        while (getline(rowStream, rowString, ';'))
        {
            vector<complex<float>> currentRow;
            if (!parseRow(rowString, currentRow))
                return false;

            if (!matrixData.empty() && currentRow.size() != matrixData[0].size())
                return false;

            matrixData.push_back(currentRow);
            if (matrixData.size() > 100)
                return false;
        }

        int r = static_cast<int>(matrixData.size());
        int c = static_cast<int>(matrixData[0].size());

        Matrix temp;
        if (!temp.setDimensions(r, c))
            return false;

        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++)
                temp.data[i][j] = matrixData[i][j];

        *this = temp;
        return true;
    }
};

bool multiplyMatrix(const Matrix& a, const Matrix& b, Matrix& result)
{
    if (a.getColumns() != b.getRows())
        return false;

    if (!result.setDimensions(a.getRows(), b.getColumns()))
        return false;

    for (int i = 0; i < a.getRows(); i++)
    {
        for (int j = 0; j < b.getColumns(); j++)
        {
            complex<float> sum(0.0f, 0.0f);
            for (int k = 0; k < a.getColumns(); k++)
            {
                complex<float> x, y;
                if (!a.getValue(i, k, x) || !b.getValue(k, j, y))
                    return false;
                sum += x * y;
            }
            if (!result.setValue(i, j, sum))
                return false;
        }
    }
    return true;
}

bool powerMatrix(const Matrix& a, int exponent, Matrix& result)
{
    if (a.getRows() != a.getColumns() || a.getRows() <= 0 || exponent <= 0)
        return false;

    int n = a.getRows();
    if (!result.setDimensions(n, n))
        return false;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            result.setValue(i, j, (i == j) ? complex<float>(1.0f, 0.0f) : complex<float>(0.0f, 0.0f));

    for (int p = 0; p < exponent; p++)
    {
        Matrix powerResult;
        if (!multiplyMatrix(result, a, powerResult))
            return false;
        result = powerResult;
    }
    return true;
}

void printMatrix(const Matrix& m)
{
    for (int i = 0; i < m.getRows(); i++)
    {
        for (int j = 0; j < m.getColumns(); j++)
        {
            complex<float> v;
            m.getValue(i, j, v);
            cout << v << " ";
        }
        cout << "\n";
    }
}

int main()
{
    
    Matrix a, b, prod;
    a.parseMatrix("[1 2; 3 4]");
    b.parseMatrix("[5 6; 7 8]");

    cout << "=== Multiply (valid) ===\n";
    if (multiplyMatrix(a, b, prod))
        printMatrix(prod);
    else
        cout << "Error in multiply\n";

    
    Matrix pw;
    cout << "\n=== Power (valid) ===\n";
    if (powerMatrix(a, 2, pw))
        printMatrix(pw);
    else
        cout << "Error in power\n";

    
    Matrix badParse, badProd, rect;
    cout << "\n Errors test \n";
    if (!badParse.parseMatrix("[1, 2; 3 4]"))
        cout << "Parse error: comma not allowed\n";

    rect.parseMatrix("[1 2 3; 4 5 6]");
    if (!multiplyMatrix(a, rect, badProd))
        cout << "Multiply error: dimensions mismatch\n";

    if (!powerMatrix(rect, 2, badProd))
        cout << "Power error: matrix is not square\n";

    return 0;
}
