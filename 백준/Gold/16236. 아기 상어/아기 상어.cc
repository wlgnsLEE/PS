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

int find_prey(void);
int solve(void);

int r_move[4] = {-1, 0, 0, 1};
int c_move[4] = {0, -1, 1, 0};

int N;
int ans = 0;
pair<int, int> shark = {2, 0}; // {size, cnt_intake}
pair<int, int> pos_shark;
int board[21][21];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;

    for (int r = 1; r <= N; r++)
    {
        for (int c = 1; c <= N; c++)
        {
            cin >> board[r][c];

            if (board[r][c] == 9)
            {
                pos_shark = {r, c};

                board[r][c] = 0;
            }
        }
    }

    ans = solve();

    cout << ans;

    return 0;
}

int find_prey(void)
{
    bool visited[21][21] = {false};
    bool flag = false;
    queue<tuple<int, int, int>> q;
    priority_queue<tuple<int, int, int>> pq; // {..., {time, pos_r, pos_c}, ...}

    q.push({pos_shark.first, pos_shark.second, 0});

    while (!q.empty())
    {
        int cur_r, cur_c, time;
        tie(cur_r, cur_c, time) = q.front();

        q.pop();

        for (int i = 0; i < 4; i++)
        {
            int next_r = cur_r + r_move[i];
            int next_c = cur_c + c_move[i];

            if (1 <= next_r && next_r <= N && 1 <= next_c && next_c <= N)
            {
                if (!visited[next_r][next_c])
                {
                    if (0 < board[next_r][next_c] && board[next_r][next_c] < shark.first)
                    {
                        visited[next_r][next_c] = true;

                        pq.push({-(time + 1), -next_r, -next_c});

                        flag = true;
                    }

                    if (board[next_r][next_c] == shark.first || board[next_r][next_c] == 0)
                    {
                        visited[next_r][next_c] = true;

                        q.push({next_r, next_c, time + 1});
                    }
                }
            }
        }
    }

    if (flag)
    {
        int time, prey_r, prey_c;
        tie(time, prey_r, prey_c) = pq.top();

        shark.second++;

        board[-prey_r][-prey_c] = 0;

        pos_shark = {-prey_r, -prey_c};

        if (shark.first == shark.second)
        {
            shark.second = 0;

            shark.first++;
        }

        return -time;
    }

    return 0;
}

int solve(void)
{
    int ret = 0;
    int time = 0;

    while (time = find_prey())
        ret += time;

    return ret;
}