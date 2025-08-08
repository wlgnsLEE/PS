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
#define MAX (40000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

void SetTree(int node, int pNode, int lvl, int dist);
int LCA(int u, int v);

int N, M, K, U, V, D;
char W;
vector<pair<int, int>> graph[MAX];
int parent[MAX][18];
int dists[MAX][18];
int level[MAX];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M;
    for (int i = 1; i <= M; i++)
    {
        cin >> U >> V >> D >> W;

        graph[U].push_back({V, D});
        graph[V].push_back({U, D});
    }

    SetTree(1, 0, 1, 0);

    cin >> K;
    while (K--)
    {
        cin >> U >> V;

        cout << LCA(U, V) << endl;
    }

    return 0;
}

void SetTree(int node, int pNode, int lvl, int pDist)
{
    level[node] = lvl;
    parent[node][0] = pNode;
    dists[node][0] = pDist;

    for (int i = 1; i <= MAX_LEVEL; i++)
    {
        parent[node][i] = parent[parent[node][i - 1]][i - 1];

        dists[node][i] = dists[node][i - 1] + dists[parent[node][i - 1]][i - 1];
    }

    for (auto child : graph[node])
    {
        int child_node = child.first;
        int dist = child.second;

        if (child_node == pNode)
            continue;

        SetTree(child_node, node, lvl + 1, dist);
    }
}

int LCA(int u, int v)
{
    int high = u, low = v, ret = 0;
    if (level[high] > level[low])
        swap(high, low);

    if (level[high] != level[low])
        for (int i = MAX_LEVEL; i >= 0; i--)
            if (level[parent[low][i]] >= level[high])
            {
                ret += dists[low][i];

                low = parent[low][i];
            }

    if (high != low)
    {
        for (int i = MAX_LEVEL; i >= 0; i--)
        {
            if (parent[high][i] != parent[low][i])
            {
                ret += (dists[high][i] + dists[low][i]);

                high = parent[high][i];
                low = parent[low][i];
            }
        }

        ret += (dists[high][0] + dists[low][0]);
    }

    return ret;
}