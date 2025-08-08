#include <bits/stdc++.h>
#define N 100001
using namespace std;

long long t, an[N];
int n, q, sqrt_n, seg[N], c[N];

struct _Query
{
    int s, e, i;

    bool operator<(const _Query other)
    {
        if ((this->s / sqrt_n) == (other.s / sqrt_n))
        {
            return this->e < other.e;
        }

        return (this->s / sqrt_n) < (other.s / sqrt_n);
    }
} Queries[N];

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> q;
    sqrt_n = sqrt(n);

    for (int i(1); i <= n; cin >> c[i++])
        ;
    for (int i{}; i < q; i++)
        cin >> Queries[i].s >> Queries[i].e, Queries[i].i = i;
}
void f(int p, int q)
{
    while (p <= N - 1)
        seg[p] += q, p += p & -p;
}
int g(int p, int r = 0)
{
    while (p)
        r += seg[p], p -= p & -p;
    return r;
}
void Solve(int s, int e)
{
    sort(Queries, Queries + q);

    for (int i{}; i < q; i++)
    {
        while (s > Queries[i].s)
            t += g(c[--s] - 1), f(c[s], 1);
        while (s < Queries[i].s)
            t -= g(c[s] - 1), f(c[s++], -1);
        while (e > Queries[i].e)
            t -= g(N - 1) - g(c[e]), f(c[e--], -1);
        while (e < Queries[i].e)
            t += g(N - 1) - g(c[++e]), f(c[e], 1);
        an[Queries[i].i] = t;
    }
    for (int i{}; i < q; cout << an[i++] << '\n')
        ;
}
int main()
{
    Init();
    Solve(Queries[0].s, Queries[0].s - 1);
}
