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

    int N, arr[1'001] = {0}, dp[1'001] = {0};
    vector<int> dp_sum(1'001, 0);

    cin >> N;
    for (int i = 0; i < N; i++)
    {
        cin >> arr[i];

        dp[i] = 1;
        dp_sum[i] = arr[i];
    }

    for (int i = 1; i < N; i++)
    {
        for (int j = i - 1; j >= 0; j--)
        {
            if (arr[i] > arr[j])
            {
                dp[i] = dp[j] + 1;
                dp_sum[i] = max(dp_sum[i], dp_sum[j] + arr[i]);
            }
        }
    }

    sort(dp_sum.begin(), dp_sum.end());

    cout << dp_sum[dp_sum.size() - 1];

    return 0;
}