// jomana part 

// Multiplication
bool multiplyMatrix(const Matrix &a, const Matrix &b, Matrix &result)
{
    if (a.getColumns() != b.getRows())
        return false;

    result.setDimensions(a.getRows(), b.getColumns());

    for (int i = 0; i < a.getRows(); i++)
    {
        for (int j = 0; j < b.getColumns(); j++)
        {
             complex<float> sum(0.0f, 0.0f);

            for (int k = 0; k < a.getColumns(); k++)
            {
               complex<float> x, y;

                a.getValue(i, k, x);
                b.getValue(k, j, y);

                sum += x * y;
            }

            result.setValue(i, j, sum);
        }
    }

    return true;
}



// identify matrix for Power
// All we need here is to create an identity matrix of the same size as the original matrix and multiply it by the original matrix exponent times.
bool powerMatrix(const Matrix &a, int exponent, Matrix &result)
{
    // Power requires a square matrix and positive exponent
    if (a.getRows() != a.getColumns() || exponent <= 0)
        return false;

    int n = a.getRows();

    // Create identity matrix
    result.setDimensions(n, n);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            // Set diagonal elements to 1, others to 0

            complex<float> val = (i == j) ? complex<float>(1.0f, 0.0f) : complex<float>(0.0f, 0.0f);
            if (!result.setValue(i, j, val))
                return false;
        }
    }

    // Repeated multiplication
    // if we didn't use identity matrix so we have to put p<exponent-1.
    for (int p = 0; p < exponent; p++)
    {
        Matrix powerResult;
// for me it's not necessary to check the return value of multiplyMatrix here because we already checked that the matrix is square and the dimensions are compatible. However, for safety, we can still check it.
// but Ai told me that it's better to check it anyway, so let's do that. 
        if (!multiplyMatrix(result, a, powerResult))
            return false;

        result = powerResult;
    }

    return true;
}
