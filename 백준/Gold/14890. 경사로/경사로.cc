#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>
#include <map>
#include <set>
#include <math.h>
#include <unordered_map>
using namespace std;

#define INF __INT_MAX__
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define R first
#define Y second
#define C second
#define MAX (100 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int solve(int n, int l, vector<vector<int>> board)
{
    int ans = 0;

    for (int r = 1; r <= n; r++)
    {
        bool flag = true;
        vector<bool> row(n + 1, false);
        int h = board[r][1];

        for (int c = 2, g; c <= n && flag; c += g)
        {
            int nh = board[r][c];
            g = 1;

            if (h == nh)
                continue;

            if (h == nh + 1)
            {
                for (int k = c; k < c + l; k++)
                {
                    int nnh = board[r][k];

                    if (nh != nnh)
                    {
                        flag = false;
                        break;
                    }

                    row[k] = true;
                }

                if (row[c + l - 1])
                    g = l, h = nh;

                continue;
            }
            if (h == nh - 1)
            {
                for (int k = c - 1; k > c - 1 - l; k--)
                {
                    int nnh = board[r][k];

                    if (row[k] || (h != nnh))
                    {
                        flag = false;
                        break;
                    }

                    row[k] = true;
                }

                if (row[c - l])
                    h = nh;

                continue;
            }

            flag = false;
            break;
        }

        if (flag)
            ans++;
    }

    return ans;
}

vector<vector<int>> transpose(vector<vector<int>> v, int n)
{
    vector<vector<int>> v_T(MAX, vector<int>(MAX, 0));

    for (int r = 1; r <= n; r++)
        for (int c = 1; c <= n; c++)
            v_T[r][c] = v[c][r];

    return v_T;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n, l;
    vector<vector<int>> board(MAX, vector<int>(MAX, 0));

    cin >> n >> l;
    for (int r = 1; r <= n; r++)
        for (int c = 1; c <= n; c++)
            cin >> board[r][c];

    cout << solve(n, l, board) + solve(n, l, transpose(board, n));

    return 0;
}
