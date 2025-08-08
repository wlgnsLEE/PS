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
#define MAX (10'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int check(int L, int R);

int N, C, M, sqrt_N, arr[300'000+1], cnt[MAX], ans[MAX];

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

    cin >> N >> C;
    sqrt_N = sqrt(N);
    for (int i = 1; i <= N; i++)
        cin >> arr[i];

    cin >> M;
    for (int i = 1, s, e; i <= M; i++)
    {
        cin >> s >> e;

        query.push_back({s, e, i});
    }

    sort(query.begin(), query.end());

    auto [left, right, idx] = query[0];
    for (int i = left; i <= right; i++)
        cnt[arr[i]]++;

    ans[idx] = check(left, right);

    for (int i = 1; i < M; i++)
    {
        auto [nLeft, nRight, nIdx] = query[i];

        while (nLeft < left)
            cnt[arr[--left]]++;

        while (left < nLeft)
            cnt[arr[left++]]--;

        while (nRight < right)
            cnt[arr[right--]]--;

        while (right < nRight)
            cnt[arr[++right]]++;

        ans[nIdx] = check(nLeft, nRight);
    }

    for (int i = 1; i <= M; i++)
        (ans[i] != 0) ? cout << "yes " << ans[i] << endl : cout << "no" << endl;

    return 0;
}

int check(int L, int R)
{
    int half = (R - L + 1) / 2;

    for (int i = 1; i <= C; i++)
        if (cnt[i] > half)
            return i;

    return 0;
}