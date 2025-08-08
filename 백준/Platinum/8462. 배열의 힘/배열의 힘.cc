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
#define int long long

int N, Q, sqrt_N, arr[MAX], cnt[1'000'000 + 1], ans[MAX];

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

signed main()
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

    int left = query[0].s, right = query[0].e, res = 0;

    for (int cur = left; cur <= right; cur++)
    {
        res -= cnt[arr[cur]] * cnt[arr[cur]] * arr[cur];
        cnt[arr[cur]]++;
        res += cnt[arr[cur]] * cnt[arr[cur]] * arr[cur];
    }
    ans[query[0].n] = res;

    for (int i = 1; i < Q; i++)
    {
        while (query[i].s < left)
        {
            left--;
            res -= cnt[arr[left]] * cnt[arr[left]] * arr[left];
            cnt[arr[left]]++;
            res += cnt[arr[left]] * cnt[arr[left]] * arr[left];
        }
        while (left < query[i].s)
        {
            res -= cnt[arr[left]] * cnt[arr[left]] * arr[left];
            cnt[arr[left]]--;
            res += cnt[arr[left]] * cnt[arr[left]] * arr[left];
            left++;
        }
        while (query[i].e < right)
        {
            res -= cnt[arr[right]] * cnt[arr[right]] * arr[right];
            cnt[arr[right]]--;
            res += cnt[arr[right]] * cnt[arr[right]] * arr[right];
            right--;
        }
        while (right < query[i].e)
        {
            right++;
            res -= cnt[arr[right]] * cnt[arr[right]] * arr[right];
            cnt[arr[right]]++;
            res += cnt[arr[right]] * cnt[arr[right]] * arr[right];
        }
        ans[query[i].n] = res;
    }

    for (int i = 1; i <= Q; i++)
        cout << ans[i] << endl;

    return 0;
}