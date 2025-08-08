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
#define MAX (400 * 2 + 2)
#define MAX_LEVEL (int)floor(log2(MAX))

const int SRC = 0, DEST = 801;
int capacity[MAX][MAX], flow[MAX][MAX], cost[MAX][MAX];
vector<int> graph[MAX];

pair<int, int> mcmf(int src, int dest);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N, M;
    cin >> N >> M;

    for (int i = 1; i <= N; i++)
    {
        graph[SRC].push_back(i), graph[i].push_back(SRC);
        capacity[SRC][i] = 1;

        int cnt;
        cin >> cnt;

        while (cnt--)
        {
            int num, pay;
            cin >> num >> pay;

            graph[i].push_back(N + num), graph[N + num].push_back(i);
            capacity[i][N + num] = 1;
            cost[i][N + num] = -pay, cost[N + num][i] = pay;
        }
    }

    for (int m = 1; m <= M; m++)
    {
        graph[N + m].push_back(DEST), graph[DEST].push_back(N + m);
        capacity[N + m][DEST] = 1;
    }

    pair<int, int> ans = mcmf(SRC, DEST);
    cout << ans.first << endl
         << ans.second;

    return 0;
}

pair<int, int> mcmf(int src, int dest)
{
    int total_cost = 0, total_flow = 0;

    while (true)
    {
        vector<bool> isInQ(MAX, false);
        vector<int> parent(MAX, -1), dist(MAX, INF);
        queue<int> q;

        dist[src] = 0, parent[src] = src;
        q.push(src), isInQ[src] = true;

        while (!q.empty())
        {
            int cur = q.front();
            q.pop(), isInQ[cur] = false;

            for (auto next : graph[cur])
            {
                if (capacity[cur][next] - flow[cur][next] > 0 && dist[cur] + cost[cur][next] < dist[next])
                {
                    dist[next] = dist[cur] + cost[cur][next];
                    parent[next] = cur;

                    if (!isInQ[next])
                    {
                        q.push(next), isInQ[next] = true;
                    }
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
            flow[parent[c]][c] += amount, flow[c][parent[c]] -= amount;
            total_cost += amount * cost[parent[c]][c];
        }

        total_flow += amount;
    }

    return {total_flow, -total_cost};
}