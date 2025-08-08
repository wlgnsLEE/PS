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
#define MAX (30000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

void setTree(int node, int pNode, int lvl);
int lca(int u, int v);

int N, M, U, V;
vector<int> graph[MAX];
int parent[MAX][18];
int level[MAX];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;
    for (int i = 1; i < N; i++)
    {
        cin >> U >> V;

        graph[U].push_back(V);
        graph[V].push_back(U);
    }

    setTree(1, 0, 1);

    int res = 0;
    U = 1;
    cin >> M;
    while (M--)
    {
        cin >> V;

        res += level[U] + level[V] - 2 * level[lca(U, V)];

        U = V;
    }

    cout << res;

    return 0;
}

void setTree(int node, int pNode, int lvl)
{
    parent[node][0] = pNode;
    level[node] = lvl;

    for (int i = 1; i <= MAX_LEVEL; i++)
    {
        parent[node][i] = parent[parent[node][i - 1]][i - 1];
    }

    for (auto child : graph[node])
    {
        if (child == pNode)
            continue;

        setTree(child, node, lvl + 1);
    }
}

int lca(int u, int v)
{
    if (u == 1 || v == 1)
        return 1;

    int d = u, s = v, ret = 0;

    if (level[d] < level[s])
        swap(d, s);

    if (level[d] != level[s])
        for (int i = MAX_LEVEL; i >= 0; i--)
            if (level[parent[d][i]] >= level[s])
                d = parent[d][i];

    ret = s;
    if (d != s)
    {
        for (int i = MAX_LEVEL; i >= 0; i--)
        {
            if (parent[d][i] != parent[s][i])
            {
                d = parent[d][i];
                s = parent[s][i];
            }

            ret = parent[s][i];
        }
    }

    return ret;
}