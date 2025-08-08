#include <bits/stdc++.h>
using namespace std;

const int MAX = 500001;
int cnt[MAX], arr[MAX], res[MAX], SQRT;
long long ans;

struct Query
{
    int idx;
    int l;
    int r;

    bool operator<(const Query other)
    {
        if ((this->l / SQRT) == (other.l / SQRT))
            return this->r < other.r;

        return (this->l / SQRT) < (other.l / SQRT);
    }
};
vector<Query> queries;

void add_recursive(int v, int n)
{
    ++cnt[v];
    if (v != 1 && cnt[v] == v)
    {
        cnt[v] = 0;
        ans++;
        if (v * v <= n)
        {
            add_recursive(v * v, n);
        }
    }
}

void sub_recursive(int v, int n)
{
    if (v != 1 && cnt[v] == 0)
    {
        if (v * v <= n)
        {
            sub_recursive(v * v, n);
        }
        cnt[v] = v;
        ans--;
    }
    cnt[v]--;
}

void add(int k, int n)
{
    int val = arr[k];
    if (val > n)
        return;
    add_recursive(val, n);
}

void sub(int k, int n)
{
    int val = arr[k];
    if (val > n)
        return;
    sub_recursive(val, n);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for (int test = 1; test <= t; test++)
    {
        memset(cnt, 0, sizeof(cnt));
        ans = 0;

        int n, q;
        cin >> n;
        SQRT = sqrt(n);

        for (int i = 0; i < n; i++)
        {
            cin >> arr[i];
        }

        cin >> q;
        queries.clear();
        for (int i = 0; i < q; i++)
        {
            int l, r;
            cin >> l >> r;
            queries.push_back({i, l - 1, r - 1});
        }

        // Sort queries using Mo's algorithm criteria
        sort(queries.begin(), queries.end());

        // Mo's algorithm to answer queries
        int x = 0, y = -1;
        for (int i = 0; i < q; i++)
        {
            int l = queries[i].l, r = queries[i].r, idx = queries[i].idx;

            while (y < r)
            {
                add(y + 1, n);
                y++;
            }
            while (y > r)
            {
                sub(y, n);
                y--;
            }
            while (x < l)
            {
                sub(x, n);
                x++;
            }
            while (x > l)
            {
                add(x - 1, n);
                x--;
            }

            res[idx] = ans;
        }

        // Output results
        cout << "Case #" << test << "\n";
        for (int i = 0; i < q; i++)
        {
            cout << res[i] << "\n";
        }
    }

    return 0;
}
