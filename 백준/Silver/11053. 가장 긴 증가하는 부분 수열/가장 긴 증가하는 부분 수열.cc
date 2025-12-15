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

int seq[1000] = {0};
int dp[1000] = {0};

int res = 1;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    int res = 1;
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cin >> seq[i];

        dp[i] = 1;
    }

    for (int i = 1; i < n; i++)
    {
        for (int j = i - 1; j >= 0; j--)
        {
            if (seq[i] > seq[j] && dp[i] <= dp[j])
            {
                dp[i] = dp[j] + 1;
            }
        }

        res = max(res, dp[i]);
    }

    cout << res;

    return 0;
}
