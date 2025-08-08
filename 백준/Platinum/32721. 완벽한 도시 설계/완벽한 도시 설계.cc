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
#define MAX (1'000'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int dfs(int cur);

int N, p, ans, P[MAX], G[MAX], inDegree[MAX];
int graph[MAX];
bool isFinished[MAX], visited[MAX];
stack<int> s;
vector<vector<int>> SCCs;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;
    for (int i = 1; i <= N; i++)
        cin >> graph[i];

    for (int i = 1; i <= N; i++)
        if (P[i] == 0)
            dfs(i);

    for (int i = 1; i <= N; i++)
        if (G[i] != G[graph[i]])
            inDegree[G[graph[i]]]++;

    for (int i = 1; i <= SCCs.size(); i++)
        ans += (inDegree[i] == 0) ? 1 : 0;

    cout << ((SCCs.size() == 1) ? 0 : ans);

    return 0;
}

int dfs(int cur)
{
    int parent = P[cur] = ++p;
    int next = graph[cur];

    s.push(cur);

    if (P[next] == 0)
        parent = min(parent, dfs(next));

    else if (!isFinished[next])
        parent = min(parent, P[next]);

    if (P[cur] == parent)
    {
        vector<int> scc;

        while (true)
        {
            int elm = s.top();
            s.pop();

            scc.push_back(elm);
            G[elm] = SCCs.size() + 1;
            isFinished[elm] = true;

            if (elm == cur)
                break;
        }

        SCCs.push_back(scc);
    }

    return parent;
}