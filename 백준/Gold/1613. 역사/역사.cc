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

#define FINF 987654321
#define INF __INT_MAX__
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (100'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int N, K, S;
int graph[401][401];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> K;
    for (int i = 1; i <= N; i++)
    {
        for (int j = 1; j <= N; j++)
        {
            graph[i][j] = FINF;
        }

        graph[i][i] = 0;
    }

    for (int i = 1; i <= K; i++)
    {
        int prev, post;
        cin >> prev >> post;

        graph[prev][post] = 1;
    }

    for (int k = 1; k <= N; k++)
        for (int i = 1; i <= N; i++)
            for (int j = 1; j <= N; j++)
                graph[i][j] = min(graph[i][j], graph[i][k] + graph[k][j]);

    cin >> S;
    for (int i = 1; i <= S; i++)
    {
        int a, b;
        cin >> a >> b;

        if (graph[a][b] == FINF && graph[b][a] == FINF)
            cout << 0 << endl;

        if (graph[a][b] != FINF)
            cout << -1 << endl;

        if (graph[b][a] != FINF)
            cout << 1 << endl;
    }

    return 0;
}