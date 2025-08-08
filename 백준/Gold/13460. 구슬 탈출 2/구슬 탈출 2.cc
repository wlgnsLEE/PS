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
#define Y second
#define MAX (1'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int d_x[4] = {1, -1, 0, 0}, d_y[4] = {0, 0, 1, -1};
int N, M, ans = 0;
char board[11][11];
pair<int, int> pos_R, pos_B;
queue<tuple<int, int, int, int, int>> q;
map<tuple<int, int, int, int>, bool> logs;

tuple<int, int, int, int> move(pair<int, int> R, pair<int, int> B, int i, int cnt)
{
    pair<int, int> n_R, n_B;
    bool fin_R = false, fin_B = false;

    while (true)
    {
        n_R = {R.X + d_x[i], R.Y + d_y[i]};
        n_B = {B.X + d_x[i], B.Y + d_y[i]};

        if (board[n_R.X][n_R.Y] == '#')
            n_R = R;

        if (board[n_B.X][n_B.Y] == '#')
            n_B = B;

        if (n_R == n_B && !(fin_R || fin_B))
            n_R = R, n_B = B;

        if (n_R == R && n_B == B)
            break;

        if (board[n_R.X][n_R.Y] == 'O')
            fin_R = true;

        if (board[n_B.X][n_B.Y] == 'O')
            fin_B = true;

        R = n_R, B = n_B;
    }

    if (fin_R && !fin_B)
    {
        if (cnt <= 10)
            cout << cnt;
        else
            cout << -1;

        exit(EXIT_SUCCESS);
    }

    if (!fin_R && !fin_B)
        return {n_R.X, n_R.Y, n_B.X, n_B.Y};

    return {0, 0, 0, 0};
}

void func(void)
{
    while (!q.empty())
    {
        int cnt;
        pair<int, int> cur_R, cur_B;
        tie(cur_R.X, cur_R.Y, cur_B.X, cur_B.Y, cnt) = q.front();

        q.pop();

        if (cur_R.X == 0 && cur_R.Y == 0 && cur_B.X == 0 && cur_B.Y == 0)
            continue;

        for (int i = 0; i < 4; i++)
        {
            pair<int, int> n_R, n_B;
            tie(n_R.X, n_R.Y, n_B.X, n_B.Y) = move(cur_R, cur_B, i, cnt + 1);

            if (logs[{n_R.X, n_R.Y, n_B.X, n_B.Y}])
                continue;

            logs[{n_R.X, n_R.Y, n_B.X, n_B.Y}] = true;
            q.push({n_R.X, n_R.Y, n_B.X, n_B.Y, (cnt + 1)});
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M;
    for (int i = 1; i <= N; i++)
    {
        for (int j = 1; j <= M; j++)
        {
            char b;
            cin >> b;

            board[i][j] = b;

            if (b == 'R')
                pos_R = {i, j}, board[i][j] = '.';

            if (b == 'B')
                pos_B = {i, j}, board[i][j] = '.';
        }
    }

    logs[{pos_R.X, pos_R.Y, pos_B.X, pos_B.Y}] = true;
    q.push({pos_R.X, pos_R.Y, pos_B.X, pos_B.Y, 0});

    func();

    cout << -1;

    return 0;
}
