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

#define INF 1'000'000'000
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (1'000 * 2 + 3)
#define MAX_LEVEL (int)floor(log2(MAX))

const int SRC = 0, DEST = 2002;
int capacity[MAX][MAX], flow[MAX][MAX], fee[MAX][MAX];
vector<int> graph[MAX];

int mcmf(int src, int dest);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int V, E;
    while (cin >> V)
    {
        fill(&capacity[0][0], &capacity[MAX - 1][MAX], 0);
        fill(&flow[0][0], &flow[MAX - 1][MAX], 0);
        fill(&fee[0][0], &fee[MAX - 1][MAX], 0);
        for (int i = 0; i < MAX; i++)
            graph[i].clear();

        capacity[SRC][2 * 1] = capacity[2 * V + 1][DEST] = 2;
        capacity[2 * 1][2 * 1 + 1] = capacity[2 * V][2 * V + 1] = 2;

        graph[SRC].push_back(2 * 1), graph[2 * 1].push_back(SRC);
        graph[2 * V + 1].push_back(DEST), graph[DEST].push_back(2 * V + 1);
        graph[2 * 1].push_back(2 * 1 + 1), graph[2 * 1 + 1].push_back(2 * 1);
        graph[2 * V].push_back(2 * V + 1), graph[2 * V + 1].push_back(2 * V);

        for (int i = 2; i < V; i++)
        {
            graph[2 * i].push_back(2 * i + 1), graph[2 * i + 1].push_back(2 * i);
            capacity[2 * i][2 * i + 1] = 1;
        }

        cin >> E;
        for (int i = 1; i <= E; i++)
        {
            int a, b, c;
            cin >> a >> b >> c;

            graph[2 * a + 1].push_back(2 * b), graph[2 * b].push_back(2 * a + 1);
            capacity[2 * a + 1][2 * b] = 1;
            fee[2 * a + 1][2 * b] = c, fee[2 * b][2 * a + 1] = -c;
        }

        cout << mcmf(SRC, DEST) << endl;
    }

    return 0;
}

int mcmf(int src, int dest)
{
    int ans = 0;

    while (true)
    {
        vector<bool> isInQ(MAX, false);
        vector<int> parent(MAX, -1), cost(MAX, INF);
        queue<int> q;

        parent[src] = src, cost[src] = 0;
        q.push(src), isInQ[src] = true;

        while (!q.empty())
        {
            int cur = q.front();
            q.pop(), isInQ[cur] = false;

            for (auto next : graph[cur])
            {
                if (capacity[cur][next] - flow[cur][next] > 0 && cost[next] > cost[cur] + fee[cur][next])
                {
                    cost[next] = cost[cur] + fee[cur][next];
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
            ans += amount * fee[parent[c]][c];
        }
    }

    return ans;
}