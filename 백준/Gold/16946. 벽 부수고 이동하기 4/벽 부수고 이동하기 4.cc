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

int bfs_count(int r, int c);

int r_move[4] = {1, -1, 0, 0};
int c_move[4] = {0, 0, 1, -1};

bool origin_map[1001][1001];
int group[1001][1001] = {0};
bool visited[1001][1001] = {false};
vector<int> counts;
int num_group = 0;
int N, M;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M;

    for (int r = 1; r <= N; r++)
    {
        string tmp;
        cin >> tmp;

        for (int i = 0; i < tmp.length(); i++)
        {
            origin_map[r][i + 1] = tmp[i] - '0';

            group[r][i + 1] = -1;
        }
    }

    for (int r = 1; r <= N; r++)
    {
        for (int c = 1; c <= M; c++)
        {
            if (!origin_map[r][c] && group[r][c] == -1)
            {
                counts.push_back(bfs_count(r, c));

                num_group++;
            }
        }
    }

    for (int r = 1; r <= N; r++)
    {
        for (int c = 1; c <= M; c++)
        {
            if (origin_map[r][c])
            {
                int cnt = 1;
                map<int, bool> used;

                for (int i = 0; i < 4; i++)
                {
                    int next_r = r + r_move[i];
                    int next_c = c + c_move[i];

                    if (next_r < 1 || N < next_r || next_c < 1 || M < next_c)
                        continue;

                    if (origin_map[next_r][next_c])
                        continue;

                    if (group[next_r][next_c] == -1)
                        continue;

                    if (used[group[next_r][next_c]])
                        continue;

                    used[group[next_r][next_c]] = true;
                    cnt += counts[group[next_r][next_c]];
                }

                cout << cnt % 10;

                used.clear();
            }

            else
                cout << 0;
        }

        cout << "\n";
    }

    return 0;
}

int bfs_count(int r, int c)
{
    int cnt = 1;
    queue<pair<int, int>> q;

    q.push({r, c});
    visited[r][c] = true;

    while (!q.empty())
    {
        int cur_r = q.front().first;
        int cur_c = q.front().second;

        group[cur_r][cur_c] = num_group;

        q.pop();

        for (int i = 0; i < 4; i++)
        {
            int next_r = cur_r + r_move[i];
            int next_c = cur_c + c_move[i];

            if (next_r < 1 || N < next_r || next_c < 1 || M < next_c)
                continue;

            if (visited[next_r][next_c] || origin_map[next_r][next_c])
                continue;

            visited[next_r][next_c] = true;
            cnt++;

            q.push({next_r, next_c});
        }
    }

    return (cnt % 10);
}