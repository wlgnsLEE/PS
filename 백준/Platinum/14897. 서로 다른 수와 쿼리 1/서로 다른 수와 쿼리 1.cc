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
#define MAX (1'000'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int N, Q, sqrt_N, cnt[MAX], ans[MAX];
vector<int> arr(MAX), tmp(MAX);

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

    cin >> N;
    sqrt_N = sqrt(N);
    for (int i = 1; i <= N; i++)
        cin >> arr[i];

    tmp = arr;
    sort(tmp.begin(), tmp.end());
    tmp.erase(unique(tmp.begin() + 1, tmp.end()), tmp.end());
    for (int i = 1; i <= N; i++)
        arr[i] = lower_bound(tmp.begin(), tmp.end(), arr[i]) - tmp.begin();

    cin >> Q;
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
            res += ((++cnt[arr[--left]]) == 1);

        while (left < nLeft)
            res -= ((--cnt[arr[left++]]) == 0);

        while (nRight < right)
            res -= ((--cnt[arr[right--]]) == 0);

        while (right < nRight)
            res += ((++cnt[arr[++right]]) == 1);

        ans[nIdx] = res;
    }

    for (int i = 1; i <= Q; i++)
        cout << ans[i] << endl;

    return 0;
}