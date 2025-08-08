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
#define MAX (100'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int dfs(int x);

int N, M, ans, p, P[MAX], G[MAX], inOrder[MAX];
bool isFinished[MAX];
vector<int> graph[MAX];
vector<vector<int>> SCCs;
stack<int> s;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M;

    for (int i = 1; i <= M; i++)
    {
        int A, B;
        cin >> A >> B;

        graph[A].push_back(B);
    }

    for (int i = 0; i < N; i++)
        if (!P[i])
            dfs(i);

    for (int i = 0; i < N; i++)
    {
        for (auto e : graph[i])
        {
            if (G[i] != G[e])
                inOrder[G[e]]++;
        }
    }

    for (int i = 1; i <= SCCs.size(); i++)
        ans += (inOrder[i] == 0) ? 1 : 0;

    cout << ans;

    return 0;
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

            isFinished[elm] = true;
            scc.push_back(elm);
            G[elm] = SCCs.size() + 1;

            if (elm == x)
                break;
        }

        SCCs.push_back(scc);
    }

    return parent;
}