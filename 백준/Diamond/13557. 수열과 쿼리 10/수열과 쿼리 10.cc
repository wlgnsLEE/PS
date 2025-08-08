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

#define INF 1'000'000'000
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (100'000)
#define MAX_LEVEL (int)floor(log2(MAX))

#define int long long

struct Node
{
    int left;
    int right;
    int total;
    int sum;

    Node() : left(-INF), right(-INF), total(-INF), sum(0) {}
    Node(int v1, int v2, int v3, int v4) : left(v1), right(v2), total(v3), sum(v4) {}
};

int N, M;
vector<int> arr;
vector<Node> segTree;

Node initSegTree(int start, int end, int idx);
Node getIntervalSum(int start, int end, int idx, int left, int right);
int getAns(int x1, int y1, int x2, int y2);

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;
    arr.resize(N + 1), segTree.resize(4 * (N + 1));
    for (int i = 1; i <= N; i++)
        cin >> arr[i];

    initSegTree(1, N, 1);

    cin >> M;
    for (int i = 1; i <= M; i++)
    {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        cout << getAns(x1, y1, x2, y2) << endl;
    }

    return 0;
}

Node initSegTree(int start, int end, int idx)
{
    if (start == end)
    {
        return segTree[idx] = Node(arr[start], arr[start], arr[start], arr[start]);
    }

    int mid = (start + end) / 2;
    Node left_child = initSegTree(start, mid, 2 * idx);
    Node right_child = initSegTree(mid + 1, end, 2 * idx + 1);

    return segTree[idx] = Node(max(left_child.left, left_child.sum + right_child.left),
                               max(right_child.right, right_child.sum + left_child.right),
                               max({left_child.total, right_child.total, left_child.right + right_child.left}),
                               left_child.sum + right_child.sum);
}

Node getIntervalSum(int start, int end, int idx, int left, int right)
{
    if (end < left || right < start)
        return Node(-INF, -INF, -INF, 0);

    if (left <= start && end <= right)
        return segTree[idx];

    int mid = (start + end) / 2;
    Node left_child = getIntervalSum(start, mid, 2 * idx, left, right);
    Node right_child = getIntervalSum(mid + 1, end, 2 * idx + 1, left, right);

    return Node(max(left_child.left, left_child.sum + right_child.left),
                max(right_child.right, right_child.sum + left_child.right),
                max({left_child.total, right_child.total, left_child.right + right_child.left}),
                left_child.sum + right_child.sum);
}

int getAns(int x1, int y1, int x2, int y2)
{
    int ans = 0;

    if (y1 < x2)
    {
        Node midInterval = getIntervalSum(1, N, 1, y1 + 1, x2 - 1);
        Node leftInterval = getIntervalSum(1, N, 1, x1, y1);
        Node rightInterval = getIntervalSum(1, N, 1, x2, y2);

        ans = leftInterval.right + midInterval.sum + rightInterval.left;
    }
    else
    {
        Node midInterval = getIntervalSum(1, N, 1, x2, y1);
        Node leftInterval = getIntervalSum(1, N, 1, x1, x2 - 1);
        Node rightInterval = getIntervalSum(1, N, 1, y1 + 1, y2);

        ans = max({midInterval.total,
                   leftInterval.right + midInterval.left,
                   midInterval.right + rightInterval.left,
                   leftInterval.right + midInterval.sum + rightInterval.left});
    }

    return ans;
}