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

int InitSegTree(int start, int end, int idx);
void Update(int start, int end, int idx, int target, int value);
int GetSum(int start, int end, int idx, int left, int right);

int N, M;
int arr[MAX];
int SegTree[4 * MAX];
vector<tuple<int, int, int, int, int>> query;
vector<pair<int, int>> ans;

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;
    for (int i = 1; i <= N; i++)
        cin >> arr[i];

    InitSegTree(1, N, 1);

    cin >> M;
    for (int m = 1, n = 1; m <= M; m++)
    {
        int Q, k, i, j, v;
        cin >> Q;

        switch (Q)
        {
        case 1:
            cin >> i >> v;
            query.push_back({n++, Q, i, v, 0});
            break;

        case 2:
            cin >> k >> i >> j;
            query.push_back({k, Q, i, j, m});
            break;
        }
    }

    sort(query.begin(), query.end());

    for (auto [n, Q, i, j, o] : query)
    {
        (Q == 1) ? Update(1, N, 1, i, j) : ans.push_back({o, GetSum(1, N, 1, i, j)});
    }

    sort(ans.begin(), ans.end());

    for (auto [n, a] : ans)
        cout << a << endl;

    return 0;
}

int InitSegTree(int start, int end, int idx)
{
    if (start == end)
        return SegTree[idx] = arr[start];

    int mid = (start + end) / 2;
    return SegTree[idx] = InitSegTree(start, mid, 2 * idx) + InitSegTree(mid + 1, end, 2 * idx + 1);
}

void Update(int start, int end, int idx, int target, int value)
{
    if (target < start || end < target)
        return;

    if (start == end)
    {
        SegTree[idx] = value;
        return;
    }

    int mid = (start + end) / 2;
    int left = 2 * idx, right = 2 * idx + 1;
    Update(start, mid, left, target, value);
    Update(mid + 1, end, right, target, value);
    SegTree[idx] = SegTree[left] + SegTree[right];
}

int GetSum(int start, int end, int idx, int left, int right)
{
    if (end < left || right < start)
        return 0;

    if (left <= start && end <= right)
        return SegTree[idx];

    int mid = (start + end) / 2;
    return GetSum(start, mid, 2 * idx, left, right) + GetSum(mid + 1, end, 2 * idx + 1, left, right);
}