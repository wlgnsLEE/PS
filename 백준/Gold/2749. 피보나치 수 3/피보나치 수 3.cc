#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>
#include <map>
#include <set>
using namespace std;

void matrix_mult(long long mat1[2][2], long long mat2[2][2]);
void matrix_pow(long long N);

long long N;
long long ans[2][2] = {{1, 0}, {0, 1}};
long long matrix[2][2] = {{1, 1}, {1, 0}};
long long tmp[2][2];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;

    matrix_pow(N);

    cout << ans[1][0];

    return 0;
}

void matrix_mult(long long mat1[2][2], long long mat2[2][2])
{
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            tmp[i][j] = 0;

            for (int k = 0; k < 2; k++)
            {
                tmp[i][j] += mat1[i][k] * mat2[k][j];
            }

            tmp[i][j] %= 1000000;
        }
    }

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            mat1[i][j] = tmp[i][j];
        }
    }
}

void matrix_pow(long long N)
{
    while (N > 0)
    {
        if (N % 2 == 1)
        {
            matrix_mult(ans, matrix);
        }

        matrix_mult(matrix, matrix);

        N /= 2;
    }
}