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

#define INF 987654321

int solve(int target);

int TC, target;
int times[1001] = {0};
int dp[1001];
bool visited[1001];
vector<int> graph[1001]; // graph[N] = {parent, parent, ...}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> TC;

    while (TC--)
    {
        int N, K;
        cin >> N >> K;

        for (int i = 1; i <= N; i++)
        {
            int time;

            cin >> time;

            graph[i].clear();
            visited[i] = false;

            times[i] = time;
            dp[i] = time;
        }

        for (int i = 1; i <= K; i++)
        {
            int X, Y;
            cin >> X >> Y;

            graph[Y].push_back(X);
        }

        cin >> target;

        cout << solve(target) << '\n';
    }

    return 0;
}

int solve(int target)
{
    if (visited[target])
        return dp[target];

    int cur = target;

    for (int i = 0; i < graph[cur].size(); i++)
    {
        int parent = graph[cur][i];

        dp[cur] = max(dp[cur], solve(parent) + times[cur]);
    }

    visited[target] = true;

    return dp[target];
}