#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>
#include <map>
#include <set>
using namespace std;

bool bfs(int start);

int tc, K, V, E;
int bipartition[20001];
vector<int> graph[20001];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> tc;

    while (tc--)
    {
        bool flag = true;

        cin >> V >> E;

        for (int i = 1; i <= V; i++)
        {
            graph[i].clear();

            bipartition[i] = -1;
        }

        for (int i = 1; i <= E; i++)
        {
            int u, v;
            cin >> u >> v;

            graph[u].push_back(v);
            graph[v].push_back(u);
        }

        for (int i = 1; i <= V; i++)
        {
            if (bipartition[i] == -1)
            {
                if (!bfs(i))
                {
                    flag = false;

                    continue;
                }
            }
        }

        if (flag)
            cout << "YES\n";

        else
            cout << "NO\n";
    }

    return 0;
}

bool bfs(int start)
{
    queue<int> q;

    q.push(start);
    bipartition[start] = 1;

    while (!q.empty())
    {
        int cur = q.front();
        int part_cur = bipartition[cur];

        q.pop();

        for (int i = 0; i < graph[cur].size(); i++)
        {
            int next = graph[cur][i];
            int part_next = bipartition[next];

            if ((part_next % 2) == (part_cur % 2))
                return false;

            if (part_next == -1)
            {
                q.push(next);

                bipartition[next] = part_cur + 1;
            }
        }
    }

    return true;
}