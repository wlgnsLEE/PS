#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

const int SIZE = 100002;
const int L = 200000;

struct Query
{
    int idx, left, right;
};

int sqrtN, N, M, K;
long long res;
vector<int> A, tree;
vector<long long> ans;
vector<Query> queries;

bool comp(const Query &x, const Query &y)
{
    if (x.left / sqrtN == y.left / sqrtN)
    {
        if (x.right == y.right)
            return x.left < y.left;

        return x.right < y.right;
    }
    return x.left / sqrtN < y.left / sqrtN;
}

void add(int pos, int v)
{
    while (pos <= L)
    {
        tree[pos] += v;
        pos += (pos & -pos);
    }
}

int get(int pos)
{
    int ret = 0;
    while (pos > 0)
    {
        ret += tree[pos];
        pos -= (pos & -pos);
    }
    return ret;
}

void q_add(int x)
{
    res += get(A[x] + K) - get(A[x] - K - 1);
    add(A[x], 1);
}

void q_dis(int x)
{
    add(A[x], -1);
    res -= get(A[x] + K) - get(A[x] - K - 1);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    A.resize(SIZE);
    ans.resize(SIZE);
    tree.assign(8 * SIZE, 0);

    cin >> N >> K;
    sqrtN = sqrt(N);
    for (int i = 1; i <= N; ++i)
    {
        cin >> A[i];
    }

    cin >> M;
    queries.resize(M);
    for (int i = 0; i < M; ++i)
    {
        cin >> queries[i].left >> queries[i].right;
        queries[i].idx = i;
    }

    sort(queries.begin(), queries.end(), comp);

    int s = queries[0].left, e = queries[0].right;

    for (int i = s; i <= e; ++i)
    {
        q_add(i);
    }
    ans[queries[0].idx] = res;

    for (int i = 1; i < M; ++i)
    {
        while (s < queries[i].left)
            q_dis(s++);
        while (s > queries[i].left)
            q_add(--s);
        while (e < queries[i].right)
            q_add(++e);
        while (e > queries[i].right)
            q_dis(e--);
        ans[queries[i].idx] = res;
    }

    for (int i = 0; i < M; ++i)
    {
        cout << ans[i] << "\n";
    }

    return 0;
}
