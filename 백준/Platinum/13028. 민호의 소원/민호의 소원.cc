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
using namespace std;

#define INF __INT_MAX__
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (100'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int N, Q, sqrt_N, arr[MAX], cnt[MAX], ans[MAX];

struct Query
{
    int s, e, n;

    bool operator<(const Query &next) const
    {
        if ((this->s / sqrt_N) == (next.s / sqrt_N))
            return this->e < next.e;

        return (this->s / sqrt_N) < (next.s / sqrt_N);
    }
};

vector<Query> query;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> Q;
    sqrt_N = sqrt(N);
    for (int i = 1; i <= N; i++)
        cin >> arr[i];

    for (int i = 1, s, e; i <= Q; i++)
    {
        cin >> s >> e;
        query.push_back({s, e, i});
    }

    sort(query.begin(), query.end());

    for (int i = 0, res = 0, left = query[0].s, right = left - 1; i < Q; i++)
    {
        auto [nLeft, nRight, nIdx] = query[i];

        while (nLeft < left)
            res += ((++cnt[arr[--left]]) == 3);

        while (left < nLeft)
            res -= ((--cnt[arr[left++]]) == 2);

        while (nRight < right)
            res -= ((--cnt[arr[right--]]) == 2);

        while (right < nRight)
            res += ((++cnt[arr[++right]]) == 3);

        ans[nIdx] = res;
    }

    for (int i = 1; i <= Q; i++)
        cout << ans[i] << endl;

    return 0;
}