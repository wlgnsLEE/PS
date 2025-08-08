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
#define MAX (1'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int dp[51] = {1, 1};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n;
    cin >> n;
    for (int i = 2; i <= 50; i++)
    {
        dp[i] = (dp[i - 1] + dp[i - 2] + 1) % 1'000'000'007;
    }

    cout << dp[n];

    return 0;
}
