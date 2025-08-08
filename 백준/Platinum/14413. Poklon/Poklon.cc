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
#define Y second
#define MAX (500'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int N, Q, sqrt_N, arr[MAX], cnt[MAX], ans[MAX], res;
unordered_map<int, int> M;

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
    {
        cin >> arr[i];

        if (M.find(arr[i]) == M.end())
            M[arr[i]] = M.size() + 1;
    }

    for (int i = 1; i <= N; i++)
        arr[i] = M[arr[i]];

    for (int i = 1, s, e; i <= Q; i++)
    {
        cin >> s >> e;
        query.push_back({s, e, i});
    }

    sort(query.begin(), query.end());

    for (int i = 0, left = query[0].s, right = query[0].s - 1; i < Q; i++)
    {
        int nLeft = query[i].s, nRight = query[i].e, nIdx = query[i].n;

        while (nLeft < left)
        {
            ++cnt[arr[--left]];

            res += ((cnt[arr[left]]) == 2);
            res -= ((cnt[arr[left]]) == 3);
        }
        while (left < nLeft)
        {
            --cnt[arr[left]];

            res -= ((cnt[arr[left]]) == 1);
            res += ((cnt[arr[left]]) == 2);

            left++;
        }
        while (nRight < right)
        {
            --cnt[arr[right]];

            res -= ((cnt[arr[right]]) == 1);
            res += ((cnt[arr[right]]) == 2);

            right--;
        }
        while (right < nRight)
        {
            ++cnt[arr[++right]];

            res += ((cnt[arr[right]]) == 2);
            res -= ((cnt[arr[right]]) == 3);
        }

        ans[nIdx] = res;
    }

    for (int i = 1; i <= Q; i++)
        cout << ans[i] << endl;

    return 0;
}