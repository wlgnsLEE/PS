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
#define MAX (500 + 1)

int dijkstra(int s, int d);
int solve(int s, int d);
void erase_path(int s, int d);

int N, M, S, D;
int dist[MAX];
vector<pair<int, int>> graph[MAX];
vector<int> path[MAX];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    while (cin >> N >> M, N != 0 && M != 0)
    {
        for (int i = 0; i < MAX; i++)
            graph[i].clear();

        cin >> S >> D;

        while (M--)
        {
            int u, v, p;
            cin >> u >> v >> p;

            graph[u].push_back({v, p});
        }

        cout << solve(S, D) << endl;
    }

    return 0;
}

int dijkstra(int s, int d)
{
    priority_queue<pair<int, int>> pq; // {..., {dist, vertex}, ...}

    fill(dist, dist + MAX, INF);
    for (int i = 0; i < N; i++)
        path[i].clear();

    pq.push({0, s});
    dist[s] = 0;
    while (!pq.empty())
    {
        int d = -pq.top().first;
        int cur = pq.top().second;
        pq.pop();

        if (d > dist[cur])
            continue;

        for (auto next : graph[cur])
        {
            int n_d = d + next.second;

            if (next.second == -1)
                continue;

            if (n_d > dist[next.first])
                continue;

            else if (n_d < dist[next.first])
            {
                path[next.first].clear();

                dist[next.first] = n_d;
                path[next.first].push_back(cur);
                pq.push({-n_d, next.first});
            }

            else
                path[next.first].push_back(cur);
        }
    }

    return dist[d];
}

int solve(int s, int d)
{
    int shortest_path = dijkstra(s, d);
    int new_path;

    erase_path(s, d);

    new_path = dijkstra(s, d);

    return (new_path >= INF) ? -1 : new_path;
}

void erase_path(int s, int d)
{
    queue<int> q;
    bool visited[MAX] = {false};

    q.push(d);
    while (!q.empty())
    {
        int cur = q.front();
        q.pop();

        if (visited[cur])
            continue;

        if (cur == s)
            continue;

        visited[cur] = true;

        for (auto prev : path[cur])
        {
            for (auto &next : graph[prev])
            {
                if (next.first == cur)
                {
                    next.second = -1;
                }
            }

            q.push(prev);
        }
    }
}