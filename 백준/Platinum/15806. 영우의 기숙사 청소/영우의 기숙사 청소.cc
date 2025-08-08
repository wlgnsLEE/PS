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
using namespace std;

#define INF __INT_MAX__
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (300 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

void propagate(bool table[MAX][MAX]);

int dx[8] = {1, 2, 2, 1, -1, -2, -2, -1};
int dy[8] = {-2, -1, 1, 2, 2, 1, -1, -2};

int N, M, K, T;
bool odd[MAX][MAX], even[MAX][MAX];
queue<pair<int, int>> q;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M >> K >> T;
    for (int i = 1; i <= M; i++)
    {
        int x, y;
        cin >> x >> y;

        q.push({x, y});
    }

    for (int i = 1; i <= T; i++)
    {
        (i % 2 == 1) ? propagate(odd) : propagate(even);
    }

    bool flag = false;
    for (int i = 1; i <= K && !flag; i++)
    {
        int x, y;
        cin >> x >> y;

        if (T % 2 == 1)
        {
            if (odd[x][y])
                flag = true;
        }

        else
        {
            if (even[x][y])
                flag = true;
        }
    }

    (flag) ? cout << "YES" : cout << "NO";

    return 0;
}

void propagate(bool table[MAX][MAX])
{
    int s = q.size();

    while (s--)
    {
        pair<int, int> cur = q.front();
        q.pop();

        for (int i = 0; i < 8; i++)
        {
            pair<int, int> next = {cur.X + dx[i], cur.Y + dy[i]};

            if (next.X < 1 || N < next.X || next.Y < 1 || N < next.Y)
                continue;

            if (table[next.X][next.Y])
                continue;

            table[next.X][next.Y] = true;
            q.push(next);
        }
    }
}