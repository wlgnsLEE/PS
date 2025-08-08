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

vector<int> arr(MAX);
vector<int> SegTree[4 * MAX];

void InitTree(int start, int end, int idx);
int GetAns(int start, int end, int idx, int left, int right, int value);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N, M;
    cin >> N;
    for (int i = 1; i <= N; i++)
        cin >> arr[i];

    InitTree(1, N, 1);

    cin >> M;
    for (int i = 1, last_ans = 0; i <= M; i++)
    {
        int a, b, c;
        cin >> a >> b >> c;
        a ^= last_ans, b ^= last_ans, c ^= last_ans;
        last_ans = GetAns(1, N, 1, a, b, c);

        cout << last_ans << endl;
    }

    return 0;
}

void InitTree(int start, int end, int idx)
{
    if (start == end)
    {
        SegTree[idx].push_back(arr[start]);
        return;
    }

    int mid = (start + end) / 2;
    int left = 2 * idx, right = 2 * idx + 1;
    InitTree(start, mid, left);
    InitTree(mid + 1, end, right);

    SegTree[idx].resize(end - start + 1);
    merge(SegTree[left].begin(), SegTree[left].end(), SegTree[right].begin(), SegTree[right].end(), SegTree[idx].begin());
}

int GetAns(int start, int end, int idx, int left, int right, int value)
{
    if (end < left || right < start)
        return 0;

    if (left <= start && end <= right)
        return (SegTree[idx].end() - upper_bound(SegTree[idx].begin(), SegTree[idx].end(), value));

    int mid = (start + end) / 2;
    return GetAns(start, mid, 2 * idx, left, right, value) + GetAns(mid + 1, end, 2 * idx + 1, left, right, value);
}