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

void dfs(int x, int y, int cnt);

void shape1(int x, int y);
void shape2(int x, int y);
void shape3(int x, int y);
void shape4(int x, int y);

int move_x[4] = {1, -1, 0, 0};
int move_y[4] = {0, 0, 1, -1};
bool **visited;
int **paper;
int N, M;
int tmp = 0;
int res = 0;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> N >> M;

    paper = new int *[N];
    visited = new bool *[N];
    for (int i = 0; i < N; i++)
    {
        paper[i] = new int[M];
        visited[i] = new bool[M];
    }

    for (int y = 0; y < N; y++)
    {
        for (int x = 0; x < M; x++)
        {
            cin >> paper[y][x];
        }
    }

    for (int y = 0; y < N; y++)
    {
        for (int x = 0; x < M; x++)
        {
            dfs(x, y, 0);

            if (0 <= x && x < M - 1 && 0 <= y && y < N - 2)
                shape1(x, y);

            if (0 <= x && x < M - 2 && 0 <= y && y < N - 1)
                shape2(x, y);

            if (1 <= x && x < M && 0 <= y && y < N - 2)
                shape3(x, y);

            if (0 <= x && x < M - 2 & 1 <= y && y < N)
                shape4(x, y);
        }
    }

    cout << res;

    for (int i = 0; i < N; i++)
    {
        delete[] paper[i];
        delete[] visited[i];
    }
    delete[] paper;
    delete[] visited;

    return 0;
}

void dfs(int x, int y, int cnt)
{
    if (cnt == 4)
    {
        res = max(res, tmp);

        return;
    }

    for (int i = 0; i < 4; i++)
    {
        int next_x = x + move_x[i];
        int next_y = y + move_y[i];

        if (0 <= next_x && next_x < M && 0 <= next_y && next_y < N)
        {
            if (!visited[next_y][next_x])
            {
                visited[next_y][next_x] = true;
                tmp += paper[next_y][next_x];

                dfs(next_x, next_y, cnt + 1);

                visited[next_y][next_x] = false;
                tmp -= paper[next_y][next_x];
            }
        }
    }
}

void shape1(int x, int y)
{
    res = max(res, (paper[y][x] + paper[y + 1][x] + paper[y + 1][x + 1] + paper[y + 2][x]));

    return;
}

void shape2(int x, int y)
{
    res = max(res, (paper[y][x] + paper[y][x + 1] + paper[y + 1][x + 1] + paper[y][x + 2]));

    return;
}

void shape3(int x, int y)
{
    res = max(res, (paper[y][x] + paper[y + 1][x] + paper[y + 1][x - 1] + paper[y + 2][x]));

    return;
}

void shape4(int x, int y)
{
    res = max(res, (paper[y][x] + paper[y][x + 1] + paper[y - 1][x + 1] + paper[y][x + 2]));

    return;
}