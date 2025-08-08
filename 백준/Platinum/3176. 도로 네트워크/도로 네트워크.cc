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
#define MAX (100000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

void SetTree(int node, int pNode, int lvl, int d);
pair<int, int> GetMinMax(int u, int v);

vector<pair<int, int>> graph[MAX];
int level[MAX];
int parent[MAX][20];
pair<int, int> dists[MAX][20];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N, K;

    cin >> N;
    for (int i = 1; i <= N - 1; i++)
    {
        int U, V, C;
        cin >> U >> V >> C;

        graph[U].push_back({V, C});
        graph[V].push_back({U, C});
    }

    SetTree(1, 0, 1, 0);

    cin >> K;
    while (K--)
    {
        int U, V;
        pair<int, int> res;

        cin >> U >> V;
        res = GetMinMax(U, V);

        cout << res.first << " " << res.second << endl;
    }

    return 0;
}

void SetTree(int node, int pNode, int lvl, int d)
{
    dists[node][0] = {d, d};
    parent[node][0] = pNode;
    level[node] = lvl;

    for (int i = 1; i <= MAX_LEVEL; i++)
    {
        parent[node][i] = parent[parent[node][i - 1]][i - 1];

        dists[node][i].first = min(dists[parent[node][i - 1]][i - 1].first, dists[node][i - 1].first);
        dists[node][i].second = max(dists[parent[node][i - 1]][i - 1].second, dists[node][i - 1].second);
    }

    for (auto child : graph[node])
    {
        int cNode = child.first;
        int dist = child.second;

        if (cNode == pNode)
            continue;

        SetTree(cNode, node, lvl + 1, dist);
    }
}

pair<int, int> GetMinMax(int u, int v)
{
    int d = u, s = v;
    pair<int, int> ret = {INF, 0};

    if (level[d] < level[s])
        swap(d, s);

    if (level[d] != level[s])
        for (int i = MAX_LEVEL; i >= 0; i--)
            if (level[parent[d][i]] >= level[s])
            {
                ret.first = min(ret.first, dists[d][i].first);
                ret.second = max(ret.second, dists[d][i].second);

                d = parent[d][i];
            }

    if (d != s)
    {
        for (int i = MAX_LEVEL; i >= 0; i--)
        {
            if (parent[d][i] != parent[s][i])
            {
                ret.first = min({ret.first, dists[d][i].first, dists[s][i].first});
                ret.second = max({ret.second, dists[d][i].second, dists[s][i].second});

                d = parent[d][i];
                s = parent[s][i];
            }
        }

        ret.first = min({ret.first, dists[d][0].first, dists[s][0].first});
        ret.second = max({ret.second, dists[d][0].second, dists[s][0].second});
    }

    return ret;
}