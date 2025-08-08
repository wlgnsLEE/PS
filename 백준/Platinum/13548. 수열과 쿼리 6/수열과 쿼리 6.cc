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

int N, Q, sqrt_N, res, cnt[MAX], ans[MAX], table[MAX], arr[MAX];

void PLUS(int x)
{
    if (cnt[x] != 0)
        table[cnt[x]]--;
    cnt[x]++;
    table[cnt[x]]++;
    res = max(res, cnt[x]);
}

void MINUS(int x)
{
    table[cnt[x]]--;
    if (cnt[x] == res && !table[cnt[x]])
        res--;
    cnt[x]--;
    table[cnt[x]]++;
}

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

    cin >> Q;
    for (int i = 1, s, e; i <= Q; i++)
    {
        cin >> s >> e;
        query.push_back({s, e, i});
    }

    sort(query.begin(), query.end());

    for (int i = 0, left = query[0].s, right = left - 1; i < Q; i++)
    {
        auto [nLeft, nRight, nIdx] = query[i];

        while (nLeft < left)
            PLUS(arr[--left]);

        while (left < nLeft)
            MINUS(arr[left++]);

        while (nRight < right)
            MINUS(arr[right--]);

        while (right < nRight)
            PLUS(arr[++right]);

        ans[nIdx] = res;
    }

    for (int i = 1; i <= Q; i++)
        cout << ans[i] << endl;

    return 0;
}