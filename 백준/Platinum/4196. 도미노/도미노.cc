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

void InitState(int N);
int dfs(int cur);

int TC, p, P[100001], g, G[100001], inDegree[100001], res;
bool isFinished[100001];
vector<int> graph[100001];
vector<vector<int>> SCC;
stack<int> s;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> TC;
    while (TC--)
    {
        int N, M;
        cin >> N >> M;

        for (int i = 1; i <= M; i++)
        {
            int A, B;
            cin >> A >> B;

            graph[A].push_back(B);
        }

        for (int i = 1; i <= N; i++)
        {
            if (P[i] == 0)
                dfs(i);
        }

        for (int cur = 1; cur <= N; cur++)
        {
            for (auto next : graph[cur])
            {
                if (G[cur] != G[next])
                    inDegree[G[next]]++;
            }
        }

        for (int i = 1; i <= SCC.size(); i++)
        {
            res += (inDegree[i] == 0) ? 1 : 0;
        }

        cout << res << endl;

        InitState(N);
    }

    return 0;
}

void InitState(int N)
{
    res = 0;
    p = g = 0;
    SCC.clear();

    for (int i = 1; i <= N; i++)
    {
        P[i] = G[i] = 0;
        inDegree[i] = 0;
        isFinished[i] = false;
        graph[i].clear();
    }
}

int dfs(int cur)
{
    int parent = ++p;
    P[cur] = parent;
    G[cur] = ++g;

    s.push(cur);

    for (auto next : graph[cur])
    {
        if (P[next] == 0)
            parent = min(parent, dfs(next));

        else if (!isFinished[next])
            parent = min(parent, P[next]);
    }

    if (parent == P[cur])
    {
        vector<int> scc;

        while (true)
        {
            int elm = s.top();
            s.pop();

            scc.push_back(elm);
            G[elm] = SCC.size() + 1;

            isFinished[elm] = true;

            if (elm == cur)
                break;
        }

        SCC.push_back(scc);
    }

    return parent;
}