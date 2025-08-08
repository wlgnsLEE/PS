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
#define R first
#define Y second
#define C second
#define MAX (1'000'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int n, a[MAX], b, c;
long long ans = 0;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> n;

    for (int i = 1; i <= n; i++)
        cin >> a[i];

    cin >> b >> c;

    for (int i = 1; i <= n; i++)
        ans += 1 + (((a[i] - b > 0)) ? ((a[i] - b - 1) / c + 1) : 0);

    cout << ans;

    return 0;
}
