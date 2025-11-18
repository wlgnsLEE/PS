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
#define MOD 1'000'000'007

int gcd(int x, int y)
{
    if (y)
        return gcd(y, x % y);
    return x;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int det[100'002] = {0, 1};
    int N, ans = 0;

    cin >> N;

    for (int i = 2; i <= 100'001; i++)
        det[i] = (det[i - 1] + det[i - 2]) % MOD;

    N++;
    for (int i = 2; i <= N; i++)
    {
        int g = gcd(i, N);
        ans += det[g];

        ans %= MOD;
    }

    cout << ans;

    return 0;
}