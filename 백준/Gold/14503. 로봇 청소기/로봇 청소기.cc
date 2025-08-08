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
#define MAX (50 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};
int board[MAX][MAX];
int n, m, r, c, d;

int clean(int r, int c, int d)
{
    int ret = 0;
    int cur_r = r, cur_c = c, cur_d = d;

    while (true)
    {
        bool flag_cleaned = true;

        if (board[cur_r][cur_c] == 0)
        {
            board[cur_r][cur_c] = 2;
            ret++;
        }

        for (int i = 0; i < 4; i++)
        {
            int next_r = cur_r + dr[i];
            int next_c = cur_c + dc[i];

            if (next_r < 0 || n <= next_r || next_c < 0 || m <= next_c)
                continue;

            if (board[next_r][next_c] != 0)
                continue;

            flag_cleaned = false;
        }

        if (flag_cleaned)
        {
            int next_d = (cur_d+2) % 4;
            int next_r = cur_r + dr[next_d];
            int next_c = cur_c + dc[next_d];

            if (next_r < 0 || n <= next_r || next_c < 0 || m <= next_c)
                break;

            if (board[next_r][next_c] == 1)
                break;

            cur_r = next_r, cur_c = next_c;
        }
        else
        {
            int next_d = (cur_d+3) % 4;
            int next_r = cur_r + dr[next_d];
            int next_c = cur_c + dc[next_d];

            cur_d = next_d;

            if (next_r < 0 || n <= next_r || next_c < 0 || m <= next_c)
                continue;

            if (board[next_r][next_c] == 0)
                cur_r = next_r, cur_c = next_c;
        }
    }

    return ret;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n >> m;
    cin >> r >> c >> d;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> board[i][j];

    cout << clean(r, c, d);

    return 0;
}
