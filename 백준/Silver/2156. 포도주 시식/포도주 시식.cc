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
#include <complex>
using namespace std;

#define INF 1'000'000'000
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (3'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))
#define MOD 1'000'000'000

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N, arr[10'001] = {0}, dp[10'001];

    cin >> N;
    for (int i = 0; i < N; i++)
        cin >> arr[i];

    dp[0] = arr[0];
    dp[1] = arr[0] + arr[1];
    dp[2] = max({arr[0] + arr[2], arr[1] + arr[2],dp[1]});

    for (int i = 3; i < N; i++)
    {
        dp[i] = max({dp[i - 3] + arr[i - 1] + arr[i], dp[i - 2] + arr[i], dp[i - 1]});
    }

    cout << dp[N-1];

    return 0;
}