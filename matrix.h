
#pragma once
// \\ Ganna Mohammed 2500210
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

    // Check and convert a real number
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

    // Check and convert a complex number
    bool parseComplex(const string& str, complex<float>& value) const
    {
        if (str.empty())
            return false;

        size_t iPos = str.find('i');

        // Real number
        if (iPos == string::npos)
        {
            float realPart;

            if (!parseFloat(str, realPart))
                return false;

            value = complex<float>(realPart, 0);
            return true;
        }

        // i must appear only once and at the end
        if (iPos != str.length() - 1)
            return false;

        string number = str.substr(0, iPos);

        // Pure imaginary: i, +i, -i
        if (number.empty() || number == "+" || number == "-")
        {
            float imaginaryPart = 1;

            if (number == "-")
                imaginaryPart = -1;

            value = complex<float>(0, imaginaryPart);
            return true;
        }

        size_t separator = string::npos;

        // Find the sign separating real and imaginary parts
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

        // Pure imaginary number such as 4i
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

        // Handle 3+i and 3-i
        if (imaginaryString.empty())
        {
            imaginaryPart = 1;
        }
        else
        {
            // Reject invalid forms such as 3+-4i
            if (imaginaryString[0] == '+' ||
                imaginaryString[0] == '-')
                return false;

            if (!parseFloat(imaginaryString, imaginaryPart))
                return false;
        }

        if (number[separator] == '-')
            imaginaryPart = -imaginaryPart;

        value = complex<float>(realPart, imaginaryPart);

        return true;
    }

    // Check whether a character is a space
    bool isSpace(char ch) const
    {
        return isspace(static_cast<unsigned char>(ch));
    }

    // Parse one matrix row
    bool parseRow(string rowString,
                  vector<complex<float>>& currentRow) const
    {
        if (rowString.empty())
            return false;

        // Commas are not allowed
        if (rowString.find(',') != string::npos)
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

    // Set matrix dimensions
    bool setDimensions(int r, int c)
    {
        if (r <= 0 || c <= 0 || r > 100 || c > 100)
            return false;

        rows = r;
        columns = c;

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                data[i][j] = complex<float>(0, 0);
            }
        }

        return true;
    }

    // Get number of rows
    int getRows() const
    {
        return rows;
    }

    // Get number of columns
    int getColumns() const
    {
        return columns;
    }

    // Set matrix element
    bool setValue(int r, int c, complex<float> value)
    {
        if (r < 0 || r >= rows ||
            c < 0 || c >= columns)
            return false;

        data[r][c] = value;
        return true;
    }

    // Get matrix element
    bool getValue(int r, int c, complex<float>& value) const
    {
        if (r < 0 || r >= rows ||
            c < 0 || c >= columns)
            return false;

        value = data[r][c];
        return true;
    }

    // Parse matrix from string
    bool parseMatrix(const string& input)
    {
        if (input.length() < 3)
            return false;

        if (input.front() != '[' || input.back() != ']')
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

            if (!matrixData.empty() &&
                currentRow.size() != matrixData[0].size())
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
        {
            for (int j = 0; j < c; j++)
            {
                temp.data[i][j] = matrixData[i][j];
            }
        }

        *this = temp;

        return true;
    }

    // Matrix Addition \\ Ganna Mo
    bool addMatrix(const Matrix& other, Matrix& result) const
    {
        if (rows <= 0 || columns <= 0)
            return false;

        if (rows != other.rows ||
            columns != other.columns)
            return false;

        Matrix temp;

        if (!temp.setDimensions(rows, columns))
            return false;

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < columns; j++)
            {
                temp.data[i][j] =
                    data[i][j] + other.data[i][j];
            }
        }

        result = temp;

        return true;
    }
};
