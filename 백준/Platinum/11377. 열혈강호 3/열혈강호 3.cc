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
#define MAX (1'000 * 2 + 3)
#define MAX_LEVEL (int)floor(log2(MAX))

int N, M, K;
const int SRC = 0, BRIDGE = 2'000 + 1, DEST = 2'000 + 2;
int capacity[MAX][MAX], flow[MAX][MAX];
vector<int> graph[MAX];

int MaxFlow(int src, int dest);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M >> K;

    graph[SRC].push_back(BRIDGE), graph[BRIDGE].push_back(SRC);
    capacity[SRC][BRIDGE] = K;

    for (int i = 1; i <= N; i++)
    {
        graph[SRC].push_back(i), graph[i].push_back(SRC);
        graph[BRIDGE].push_back(i), graph[i].push_back(BRIDGE);
        capacity[SRC][i] = capacity[BRIDGE][i] = 1;

        int cnt;
        cin >> cnt;

        while (cnt--)
        {
            int num;
            cin >> num;

            graph[i].push_back(N + num), graph[N + num].push_back(i);
            capacity[i][N + num] = 1;
        }

        for (int m = 1; m <= M; m++)
        {
            graph[N + m].push_back(DEST), graph[DEST].push_back(N + m);
            capacity[N + m][DEST] = 1;
        }
    }

    cout << MaxFlow(SRC, DEST);

    return 0;
}

int MaxFlow(int src, int dest)
{
    int total_flow = 0;

    while (true)
    {
        vector<int> parent(MAX, -1);
        queue<int> q;
        parent[src] = src;
        q.push(SRC);

        while (!q.empty() && parent[dest] == -1)
        {
            int cur = q.front();
            q.pop();

            for (auto next : graph[cur])
            {
                if (capacity[cur][next] - flow[cur][next] > 0 && parent[next] == -1)
                {
                    q.push(next);
                    parent[next] = cur;

                    if (next == dest)
                        break;
                }
            }
        }

        if (parent[dest] == -1)
            break;

        int amount = INF;
        for (int c = dest; c != src; c = parent[c])
            amount = min(amount, capacity[parent[c]][c] - flow[parent[c]][c]);

        for (int c = dest; c != src; c = parent[c])
        {
            flow[parent[c]][c] += amount;
            flow[c][parent[c]] -= amount;
        }

        total_flow += amount;
    }

    return total_flow;
}