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

void reset_visited(void);
void seperate_area(int start_r, int start_c, int mode);
void melt(int cur_r, int cur_c);
bool check(int cur_r, int cur_c);
int solve(void);

int r_move[4] = {0, 0, 1, -1};
int c_move[4] = {1, -1, 0, 0};

int N, M;
int cnt_cheese = 0;
int board[101][101];
bool visited[101][101];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M;

    for (int r = 1; r <= N; r++)

    {
        for (int c = 1; c <= M; c++)
        {
            cin >> board[r][c];

            if (board[r][c] == 1)
                cnt_cheese++;
        }
    }

    cout << solve();

    return 0;
}

void reset_visited(void)
{
    for (int r = 1; r <= N; r++)
        for (int c = 1; c <= M; c++)
            visited[r][c] = false;
}

void seperate_area(int start_r, int start_c, int mode)
{
    queue<pair<int, int>> q;

    visited[start_r][start_c] = true;
    board[start_r][start_c] = mode;
    q.push({start_r, start_c});

    while (!q.empty())
    {
        int cur_r = q.front().first;
        int cur_c = q.front().second;

        q.pop();

        for (int i = 0; i < 4; i++)
        {
            int next_r = cur_r + r_move[i];
            int next_c = cur_c + c_move[i];

            if (1 <= next_r && next_r <= N && 1 <= next_c && next_c <= M)
            {
                if (!visited[next_r][next_c] && (board[next_r][next_c] == 0 || board[next_r][next_c] == 2))
                {
                    visited[next_r][next_c] = true;

                    board[next_r][next_c] = mode;

                    q.push({next_r, next_c});
                }
            }
        }
    }
}

void melt(int cur_r, int cur_c)
{
    visited[cur_r][cur_c] = true;

    if (check(cur_r, cur_c))
    {
        cnt_cheese--;

        board[cur_r][cur_c] = 2;
    }

    for (int i = 0; i < 4; i++)
    {
        int next_r = cur_r + r_move[i];
        int next_c = cur_c + c_move[i];

        if (1 <= next_r && next_r <= N && 1 <= next_c && next_c <= M)
        {
            if (!visited[next_r][next_c] && board[next_r][next_c] == 1)
            {
                melt(next_r, next_c);
            }
        }
    }
}

bool check(int cur_r, int cur_c)
{
    int cnt = 0;

    for (int i = 0; i < 4; i++)
    {
        int next_r = cur_r + r_move[i];
        int next_c = cur_c + c_move[i];

        if (board[next_r][next_c] == 0)
            cnt++;
    }

    if (cnt >= 2)
        return true;

    return false;
}

int solve(void)
{
    int ans = 0;

    while (cnt_cheese)
    {
        reset_visited();

        seperate_area(1, 1, 0);

        for (int r = 1; r <= N; r++)
        {
            for (int c = 1; c <= M; c++)
            {
                if (!visited[r][c] && board[r][c] == 0)
                {
                    seperate_area(r, c, 2);
                }
            }
        }

        for (int r = 1; r <= N; r++)
        {
            for (int c = 1; c <= M; c++)
            {
                if (board[r][c] == 1)
                {
                    melt(r, c);
                }
            }
        }

        ans++;
    }

    return ans;
}