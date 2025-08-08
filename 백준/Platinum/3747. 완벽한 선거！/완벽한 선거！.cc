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
#define MAX (2 * 1'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int N, M, p, P[MAX], G[MAX];
vector<int> graph[MAX];
bool isFinished[MAX];
stack<int> s;
vector<vector<int>> SCCs;

void initState(void);
int NOT(int x);
int dfs(int x);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    while (cin >> N >> M)
    {
        initState();

        for (int k = 1; k <= M; k++)
        {
            char sgn_i, sgn_j;
            int i, j;

            cin >> sgn_i >> i >> sgn_j >> j;

            if (sgn_i == '-')
                i += N;

            if (sgn_j == '-')
                j += N;

            graph[NOT(i)].push_back(j);
            graph[NOT(j)].push_back(i);
        }

        for (int i = 1; i <= 2 * N; i++)
            if (P[i] == 0)
                dfs(i);

        bool flag = true;
        for (int i = 1; i <= N; i++)
        {
            if (G[i] == G[NOT(i)])
            {
                flag = false;

                break;
            }
        }

        cout << flag << endl;
    }

    return 0;
}

void initState(void)
{
    p = 0;
    SCCs.clear();

    for (int i = 1; i <= MAX; i++)
    {
        P[i] = G[i] = 0;
        isFinished[i] = false;
        graph[i].clear();
    }
}

int NOT(int x)
{
    return (x > N) ? x - N : x + N;
}

int dfs(int x)
{
    int parent = P[x] = ++p;

    s.push(x);

    for (auto c : graph[x])
    {
        if (!P[c])
            parent = min(parent, dfs(c));

        else if (!isFinished[c])
            parent = min(parent, P[c]);
    }

    if (parent == P[x])
    {
        vector<int> scc;

        while (true)
        {
            int elm = s.top();
            s.pop();

            scc.push_back(elm);
            isFinished[elm] = true;
            G[elm] = SCCs.size() + 1;

            if (elm == x)
                break;
        }

        SCCs.push_back(scc);
    }

    return parent;
}