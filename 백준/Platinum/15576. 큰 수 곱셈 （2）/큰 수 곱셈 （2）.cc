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
#include <complex>
using namespace std;

#define INF 1'000'000'000
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (3'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

typedef complex<double> cpx;

const double PI = acos(-1);

void FFT(vector<cpx> &f, cpx w)
{
    int n = f.size();

    if (n == 1)
        return;

    vector<cpx> f_even(n >> 1), f_odd(n >> 1);
    for (int i = 0; i < n; i++)
    {
        (i & 1) ? f_odd[i >> 1] = f[i] : f_even[i >> 1] = f[i];
    }

    FFT(f_even, w * w), FFT(f_odd, w * w);
    cpx w_i(1, 0);
    for (int i = 0; i < n / 2; i++)
    {
        f[i] = f_even[i] + w_i * f_odd[i];
        f[i + n / 2] = f_even[i] - w_i * f_odd[i];

        w_i *= w;
    }
}

vector<cpx> mul(vector<cpx> a, vector<cpx> b)
{
    int n = 1;

    while (n <= a.size() || n <= b.size())
        n <<= 1;
    n <<= 1;
    a.resize(n), b.resize(n);
    vector<cpx> c;

    cpx w(cos(2 * PI / n), sin(2 * PI / n));

    FFT(a, w), FFT(b, w);

    for (int i = 0; i < n; i++)
        c.push_back(a[i] * b[i]);

    FFT(c, cpx(w.real(), -w.imag()));
    for (int i = 0; i < n; i++)
        c[i] /= cpx(n, 0);

    return c;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    vector<cpx> a, b;
    string A, B;

    cin >> A >> B;

    for (int i = A.size() - 1; i >= 0; i--)
        a.push_back(A[i] - '0');

    for (int i = B.size() - 1; i >= 0; i--)
        b.push_back(B[i] - '0');

    vector<cpx> res_mul = mul(a, b);
    vector<int> ans;

    for (auto c : res_mul)
        ans.push_back(int(c.real() + 0.5));

    for (int i = 0; i < ans.size(); i++)
    {
        ans[i + 1] += ans[i] / 10;
        ans[i] %= 10;
    }

    while (!ans.empty() && ans.back() == 0)
        ans.pop_back();

    if (ans.empty())
        ans.push_back(0);

    reverse(ans.begin(), ans.end());

    for (auto c : ans)
        cout << c;

    return 0;
}