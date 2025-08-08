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

void Plus(int x);
void Minus(int x);

int N, M, sqrt_N, arr[MAX], ans[MAX], table[MAX], cnt[2 * MAX], res = 0;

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

    while (cin >> N && N != 0)
    {
        res = 0;
        fill(ans, ans + MAX, 0);
        fill(arr, arr + MAX, 0);
        fill(table, table + MAX, 0);
        fill(cnt, cnt + 2 * MAX, 0);
        query.clear();

        cin >> M;
        sqrt_N = sqrt(N);
        for (int i = 1; i <= N; i++)
        {
            cin >> arr[i];
            arr[i] += MAX;
        }

        for (int i = 1, s, e; i <= M; i++)
        {
            cin >> s >> e;

            query.push_back({s, e, i});
        }

        sort(query.begin(), query.end());

        auto [left, right, idx] = query[0];
        for (int i = left; i <= right; i++)
            Plus(arr[i]);

        ans[idx] = res;

        for (int i = 1; i < M; i++)
        {
            auto [nLeft, nRight, nIdx] = query[i];

            while (nLeft < left)
                Plus(arr[--left]);

            while (left < nLeft)
                Minus(arr[left++]);

            while (nRight < right)
                Minus(arr[right--]);

            while (right < nRight)
                Plus(arr[++right]);

            ans[nIdx] = res;
        }

        for (int i = 1; i <= M; i++)
            cout << ans[i] << endl;
    }

    return 0;
}

void Plus(int x)
{
    if (cnt[x])
        table[cnt[x]]--;

    cnt[x]++;
    table[cnt[x]]++;
    res = max(res, cnt[x]);
}

void Minus(int x)
{
    table[cnt[x]]--;
    if (cnt[x] == res && !table[cnt[x]])
        res--;

    cnt[x]--;
    table[cnt[x]]++;
}