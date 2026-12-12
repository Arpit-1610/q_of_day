#pragma once

#include <array>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include <iostream>

using namespace std;

class Matrix
{
public:
    array<int, 2> order{};
    vector<vector<float>> data;

    Matrix(array<int, 2> Order, vector<vector<float>> inputs)
    {
        if (Order[0] < 1 || Order[1] < 1)
        {
            throw invalid_argument("[ERROR] Order of Matrix has to be an integer greater than 0");
        }

        if (inputs.size() != Order[0])
        {
            throw invalid_argument(
                "[ERROR] Row count is " + to_string(inputs.size()) +
                ", expected " + to_string(Order[0]));
        }

        for (int i = 0; i < inputs.size(); i++)
        {
            if (inputs[i].size() != Order[1])
            {
                throw invalid_argument(
                    "[ERROR] Row " + to_string(i) +
                    " has " + to_string(inputs[i].size()) +
                    " entries, expected " + to_string(Order[1]));
            }
        }

        order = Order;
        data = move(inputs);
    }

    Matrix operator+(const Matrix &other) const
    {
        if (order[0] != other.order[0] || order[1] != other.order[1])
        {
            throw invalid_argument(
                "[ERROR] Cannot add matrices with different orders: (" +
                to_string(order[0]) + "x" + to_string(order[1]) + ") vs (" +
                to_string(other.order[0]) + "x" + to_string(other.order[1]) + ")");
        }

        vector<vector<float>> res(order[0], vector<float>(order[1], 0.0f));
        for (int i = 0; i < order[0]; i++)
        {
            for (int j = 0; j < order[1]; j++)
            {
                res[i][j] = data[i][j] + other.data[i][j];
            }
        }

        return Matrix(order, move(res));
    }

    Matrix operator*(float s) const
    {
        vector<vector<float>> res(order[0], vector<float>(order[1], 0.0f));
        for (int i = 0; i < order[0]; i++)
        {
            for (int j = 0; j < order[1]; j++)
            {
                res[i][j] = data[i][j] * s;
            }
        }

        return Matrix(order, move(res));
    }

    Matrix operator*(const Matrix &other) const
    {
        if (order[1] != other.order[0])
        {
            throw invalid_argument(
                "[ERROR] Cannot multiply matrices: (" +
                to_string(order[0]) + "x" + to_string(order[1]) + ") * (" +
                to_string(other.order[0]) + "x" + to_string(other.order[1]) + ")");
        }

        vector<vector<float>> res(order[0], vector<float>(other.order[1], 0.0f));
        for (int i = 0; i < order[0]; i++)
        {
            for (int k = 0; k < order[1]; k++)
            {
                float x = data[i][k];
                if (x == 0.0f)
                {
                    continue;
                }
                for (int j = 0; j < other.order[1]; j++)
                {
                    res[i][j] += x * other.data[k][j];
                }
            }
        }

        return Matrix({order[0], other.order[1]}, move(res));
    }

    float det() const
    {
        if (order[0] != order[1])
        {
            throw invalid_argument(
                "[ERROR] Determinant requires a square matrix, got (" +
                to_string(order[0]) + "x" + to_string(order[1]) + ")");
        }

        int n = order[0];
        if (n == 1)
        {
            return data[0][0];
        }
        if (n == 2)
        {
            return data[0][0] * data[1][1] - data[0][1] * data[1][0];
        }

        vector<vector<float>> temp = data;
        float ans = 1.0f;

        for (int col = 0; col < n; col++)
        {
            int piv = col;
            for (int row = col + 1; row < n; row++)
            {
                if (fabs(temp[row][col]) > fabs(temp[piv][col]))
                {
                    piv = row;
                }
            }

            if (fabs(temp[piv][col]) == 0.0f)
            {
                return 0.0f;
            }

            if (piv != col)
            {
                swap(temp[piv], temp[col]);
                ans = -ans;
            }

            ans *= temp[col][col];

            for (int row = col + 1; row < n; row++)
            {
                float f = temp[row][col] / temp[col][col];
                for (int j = col + 1; j < n; j++)
                {
                    temp[row][j] -= f * temp[col][j];
                }
            }
        }

        return ans;
    }

    Matrix transpose() const
    {
        vector<vector<float>> res(order[1], vector<float>(order[0], 0.0f));
        for (int i = 0; i < order[0]; i++)
        {
            for (int j = 0; j < order[1]; j++)
            {
                res[j][i] = data[i][j];
            }
        }

        return Matrix({order[1], order[0]}, move(res));
    }

    Matrix adjoint() const
    {
        if (order[0] != order[1])
        {
            throw invalid_argument(
                "[ERROR] Adjoint requires a square matrix, got (" +
                to_string(order[0]) + "x" + to_string(order[1]) + ")");
        }

        int n = order[0];
        if (n == 1)
        {
            return Matrix({1, 1}, {{1.0f}});
        }

        double d = static_cast<double>(det());
        if (fabs(d) > 1e-7)
        {
            Matrix inv = inverse();
            vector<vector<float>> adj(n, vector<float>(n, 0.0f));
            float scale = static_cast<float>(d);

            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    adj[i][j] = inv.data[i][j] * scale;
                }
            }

            return Matrix({n, n}, move(adj));
        }

        vector<vector<float>> adj(n, vector<float>(n, 0.0f));
        vector<vector<float>> sub(n - 1, vector<float>(n - 1, 0.0f));

        for (int r = 0; r < n; r++)
        {
            for (int c = 0; c < n; c++)
            {
                int si = 0;
                for (int i = 0; i < n; i++)
                {
                    if (i == r)
                    {
                        continue;
                    }
                    int sj = 0;
                    for (int j = 0; j < n; j++)
                    {
                        if (j == c)
                        {
                            continue;
                        }
                        sub[si][sj] = data[i][j];
                        sj++;
                    }
                    si++;
                }

                Matrix m({n - 1, n - 1}, sub);
                float sign = ((r + c) % 2 == 0) ? 1.0f : -1.0f;
                adj[c][r] = sign * m.det();
            }
        }

        return Matrix({n, n}, move(adj));
    }

    Matrix inverse() const
    {
        if (order[0] != order[1])
        {
            throw invalid_argument(
                "[ERROR] Inverse requires a square matrix, got (" +
                to_string(order[0]) + "x" + to_string(order[1]) + ")");
        }

        int n = order[0];
        if (n == 1)
        {
            if (data[0][0] == 0.0f)
            {
                throw invalid_argument("[ERROR] Matrix is singular (determinant is 0), cannot invert");
            }
            return Matrix({1, 1}, {{1.0f / data[0][0]}});
        }

        vector<vector<float>> aug(n, vector<float>(2 * n, 0.0f));
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                aug[i][j] = data[i][j];
            }
            aug[i][n + i] = 1.0f;
        }

        for (int col = 0; col < n; col++)
        {
            int piv = col;
            for (int row = col + 1; row < n; row++)
            {
                if (fabs(aug[row][col]) > fabs(aug[piv][col]))
                {
                    piv = row;
                }
            }

            if (fabs(aug[piv][col]) < 1e-7f)
            {
                throw invalid_argument("[ERROR] Matrix is singular (determinant is 0), cannot invert");
            }

            if (piv != col)
            {
                swap(aug[piv], aug[col]);
            }

            float div = aug[col][col];
            for (int j = col; j < 2 * n; j++)
            {
                aug[col][j] /= div;
            }

            for (int row = 0; row < n; row++)
            {
                if (row == col)
                {
                    continue;
                }
                float f = aug[row][col];
                for (int j = col; j < 2 * n; j++)
                {
                    aug[row][j] -= f * aug[col][j];
                }
            }
        }

        vector<vector<float>> inv(n, vector<float>(n, 0.0f));
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                inv[i][j] = aug[i][n + j];
            }
        }

        return Matrix({n, n}, move(inv));
    }

    const float &operator()(int i, int j) const
    {
        if (i < 1 || i > order[0] || j < 1 || j > order[1])
        {
            throw out_of_range("[ERROR] Matrix index (i, j) out of 1-based range");
        }
        return data[i - 1][j - 1];
    }

    void print() const
    {
        for (int i = 0; i < order[0]; i++)
        {
            cout << "[ ";
            for (int j = 0; j < order[1]; j++)
            {
                float val = data[i][j];
                if (val == 0.0f)
                {
                    val = 0.0f;
                }
                cout << val;
                if (j + 1 < order[1])
                {
                    cout << " ";
                }
            }
            cout << " ]\n";
        }
    }
};