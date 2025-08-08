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
#define MAX (2'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

struct Point
{
    int x;
    int y;
    int w;
};

struct Node
{
    int left;
    int right;
    int total;
    int sum;

    Node() : left(0), right(0), total(0), sum(0) {}
    Node(int v1, int v2, int v3, int v4) : left(v1), right(v2), total(v3), sum(v4) {}

    Node &operator+=(int value)
    {
        this->left += value;
        this->right += value;
        this->sum += value;
        this->total += value;

        return *this;
    }
};

int N1, N2, c1, c2, res;
vector<Point> arr(MAX);
vector<pair<int, int>> tmp_x, tmp_y, yy[MAX];
vector<Node> segTree(4 * MAX);

Node update(int start, int end, int idx, int target, int value);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N1;
    for (int i = 1; i <= N1; i++)
    {
        int x, y;
        cin >> x >> y;

        tmp_x.push_back({x, i});
        tmp_y.push_back({y, i});
    }

    cin >> N2;
    for (int i = N1 + 1; i <= N1 + N2; i++)
    {
        int x, y;
        cin >> x >> y;

        tmp_x.push_back({x, i});
        tmp_y.push_back({y, i});
    }

    cin >> c1 >> c2;
    for (int i = 1; i <= N1; i++)
        arr[i].w = c1;
    for (int i = N1 + 1; i <= N1 + N2; i++)
        arr[i].w = -c2;

    sort(tmp_x.begin(), tmp_x.end());
    sort(tmp_y.begin(), tmp_y.end());

    for (int i = 0, num_x = 1, num_y = 1; i < N1 + N2; i++)
    {
        if (i > 0 && tmp_x[i].first != tmp_x[i - 1].first)
            num_x++;

        if (i > 0 && tmp_y[i].first != tmp_y[i - 1].first)
            num_y++;

        arr[tmp_x[i].second].x = num_x;
        arr[tmp_y[i].second].y = num_y;
    }

    for (int i = 1; i <= N1 + N2; i++)
        yy[arr[i].y].push_back({arr[i].x, arr[i].w});

    for (int sy = 1; sy <= N1 + N2; sy++)
    {
        for (auto &node : segTree)
        {
            node = Node();
        }

        for (int ey = sy; ey <= N1 + N2; ey++)
        {
            for (auto p : yy[ey])
            {
                int hx = p.first, hw = p.second;

                update(1, N1 + N2, 1, hx, hw);
            }

            res = max(res, segTree[1].total);
        }
    }

    cout << res;

    return 0;
}

Node update(int start, int end, int idx, int target, int value)
{
    if (target < start || end < target)
        return segTree[idx];

    if (start == end)
        return segTree[idx] += value;

    int mid = (start + end) / 2;
    Node left_child = update(start, mid, 2 * idx, target, value);
    Node right_child = update(mid + 1, end, 2 * idx + 1, target, value);

    return segTree[idx] = Node(max(left_child.left, left_child.sum + right_child.left),
                               max(right_child.right, right_child.sum + left_child.right),
                               max({left_child.total, right_child.total, left_child.right + right_child.left}),
                               left_child.sum + right_child.sum);
}