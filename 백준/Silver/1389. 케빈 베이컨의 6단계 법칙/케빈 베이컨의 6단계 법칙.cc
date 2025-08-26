#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <stack>
#include <map>
#include <set>
using namespace std;

void bfs(int N);

int Min = 1000000001;
int idx = 0;
vector<int> graph[101];
int visited[101] = {0};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int vertex, edge;
    cin >> vertex >> edge;

    for (int i = 1; i <= edge; i++)
    {
        int u, v;
        cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    for (int i = 1; i <= vertex; i++)
    {
        bfs(i);
    }

    cout << idx;

    return 0;
}

void bfs(int N)
{
    memset(visited, 0, 101*sizeof(int));
    int ans = 0;

    queue<int> q;
    q.push(N);

    while (!q.empty())
    {
        int cur = q.front();

        for (int i = 0; i < graph[cur].size(); i++)
        {
            int next = graph[cur][i];

            if (visited[next] == 0 && next != N)
            {
                visited[next] = visited[cur] + 1;

                q.push(next);

                ans += visited[next];
            }
        }

        q.pop();
    }

    if (ans < Min)
    {
        Min = ans;

        idx = N;
    }
}