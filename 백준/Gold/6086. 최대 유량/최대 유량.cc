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
#define MAX ((26 * 2))
#define MAX_LEVEL (int)floor(log2(MAX))

int MaxFlow(int src, int dest);

int N;
int capacity[MAX][MAX];
int flow[MAX][MAX];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;
    for (int i = 1; i <= N; i++)
    {
        char U, V;
        int C;

        cin >> U >> V >> C;
        (U >= 'a') ? U = U - 'a' + 26 : U = U - 'A';
        (V >= 'a') ? V = V - 'a' + 26 : V = V - 'A';

        capacity[U][V] += C;
        capacity[V][U] += C;
    }

    cout << MaxFlow('A' - 'A', 'Z' - 'A');

    return 0;
}

int MaxFlow(int src, int dest)
{
    int total_flow = 0;

    while (true)
    {
        vector<int> parent(MAX, -1);
        queue<int> q;

        parent[src] = src;
        q.push(src);

        while (!q.empty() && parent[dest] == -1)
        {
            int cur = q.front();
            q.pop();

            for (int next = 0; next < MAX; next++)
            {
                if (capacity[cur][next] - flow[cur][next] > 0 && parent[next] == -1)
                {
                    q.push(next);

                    parent[next] = cur;
                }
            }
        }

        if (parent[dest] == -1)
            break;

        int amount = INF;
        for (int c = dest; c != src; c = parent[c])
            amount = min(amount, capacity[parent[c]][c] - flow[parent[c]][c]);

        for (int c = dest; c != src; c = parent[c])
        {
            flow[parent[c]][c] += amount;
            flow[c][parent[c]] -= amount;
        }

        total_flow += amount;
    }

    return total_flow;
}