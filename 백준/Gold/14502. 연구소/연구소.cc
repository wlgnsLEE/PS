#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <stack>
#include <map>
#include <set>
using namespace std;

int i_move[4] = {1, -1, 0, 0};
int j_move[4] = {0, 0, 1, -1};

int N, M;
int ans = 0;
int cnt_walls = 0;
int lab[9][9];
bool visited[9][9];
vector<pair<int, int>> virus;

void set_walls(int cnt);
int infection(void);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> N >> M;

    for (int i = 1; i <= N; i++)
    {
        for (int j = 1; j <= M; j++)
        {
            cin >> lab[i][j];

            if (lab[i][j] == 2)
            {
                virus.push_back({i, j});
            }

            else if (lab[i][j] == 1)
            {
                cnt_walls++;
            }
        }
    }

    set_walls(0);

    cout << ans;

    return 0;
}

void set_walls(int cnt)
{
    if (cnt == 3)
    {
        ans = max(ans, N * M - (3 + cnt_walls + infection()));
    }

    else
    {
        for (int i = 1; i <= N; i++)
        {
            for (int j = 1; j <= M; j++)
            {
                if (lab[i][j] == 0)
                {
                    lab[i][j] = 1;

                    set_walls(cnt + 1);

                    lab[i][j] = 0;
                }
            }
        }
    }
}

int infection(void)
{
    queue<pair<int, int>> q;
    bool infected[9][9];
    int cnt_infected = virus.size();

    for (int i = 1; i <= 8; i++)
        for (int j = 1; j <= 8; j++)
            infected[i][j] = false;

    for (int k = 0; k < virus.size(); k++)
    {
        int virus_i = virus[k].first;
        int virus_j = virus[k].second;

        infected[virus_i][virus_j] = true;

        q.push({virus_i, virus_j});
    }

    while (!q.empty())
    {
        int cur_i = q.front().first;
        int cur_j = q.front().second;

        q.pop();

        for (int k = 0; k < 4; k++)
        {
            int next_i = cur_i + i_move[k];
            int next_j = cur_j + j_move[k];

            if (1 <= next_i && next_i <= N && 1 <= next_j && next_j <= M)
            {
                if (lab[next_i][next_j] == 0 && !infected[next_i][next_j])
                {
                    cnt_infected++;

                    infected[next_i][next_j] = true;

                    q.push({next_i, next_j});
                }
            }
        }
    }

    return cnt_infected;
}