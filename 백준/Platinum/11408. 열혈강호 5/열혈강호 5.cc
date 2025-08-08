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

#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX 1'000
#define INF 1'000'000'000
#define SOUR 1
#define SINK 2

using namespace std;

int Capacity[MAX][MAX], Flow[MAX][MAX], cost[MAX][MAX];
vector<int> graph[MAX];

pair<int, int> MCMF(int Sour, int Sink)
{
    int Count = 0, CostSum = 0;

    while (true)
    {
        vector<bool> isInQ(MAX, false);
        vector<int> Parent(MAX, 0), Dist(MAX, INF);
        Dist[SOUR] = 0;

        queue<int> q;
        q.push(Sour);
        isInQ[Sour] = true;

        while (!q.empty())
        {
            int Cur = q.front();
            q.pop();
            isInQ[Cur] = false;
            for (int i = 0; i < graph[Cur].size(); i++)
            {
                int Next = graph[Cur][i];
                if (Capacity[Cur][Next] - Flow[Cur][Next] > 0 && Dist[Cur] + cost[Cur][Next] < Dist[Next])
                {
                    Dist[Next] = Dist[Cur] + cost[Cur][Next];
                    Parent[Next] = Cur;
                    if (!isInQ[Next])
                    {
                        q.push(Next);
                        isInQ[Next] = true;
                    }
                }
            }
        }
        if (!Parent[Sink])
            break;

        int Amount = INF;
        for (int i = Sink; i != Sour; i = Parent[i])
            Amount = min(Amount, Capacity[Parent[i]][i] - Flow[Parent[i]][i]);

        for (int i = Sink; i != Sour; i = Parent[i])
        {
            CostSum += Amount * cost[Parent[i]][i];
            Flow[Parent[i]][i] += Amount;
            Flow[i][Parent[i]] -= Amount;
        }
        Count++;
    }

    return {Count, CostSum};
}

int main()
{
    int N, M, W, WNum, D;
    scanf("%d %d", &N, &M);
    for (int i = 3; i < 3 + N; i++)
    {
        graph[SOUR].push_back(i), graph[i].push_back(SOUR);
        Capacity[SOUR][i] = 1;

        scanf("%d", &W);
        for (int j = 0; j < W; j++)
        {
            scanf("%d %d", &WNum, &D);

            graph[i].push_back(2 + N + WNum), graph[2 + N + WNum].push_back(i);
            cost[i][2 + N + WNum] = D, cost[2 + N + WNum][i] = -D;
            Capacity[i][2 + N + WNum] = 1;
        }
    }
    for (int i = 3 + N; i < 3 + N + M; i++)
    {
        graph[SINK].push_back(i), graph[i].push_back(SINK);
        Capacity[i][SINK] = 1;
    }
    pair<int, int> ans = MCMF(SOUR, SINK);
    printf("%d\n%d", ans.first, ans.second);
}