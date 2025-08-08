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

vector<cpx> mul(vector<cpx> a)
{
    int n = 1;

    while (n <= a.size())
        n <<= 1;
    n <<= 1;
    a.resize(n);
    vector<cpx> c(n);

    cpx w(cos(2 * PI / n), sin(2 * PI / n));

    FFT(a, w);

    for (int i = 0; i < n; i++)
        c[i] = a[i] * a[i];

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

    vector<cpx> vec(200'000, 0);
    int N, M, ans = 0;

    cin >> N;
    for (int i = 1; i <= N; i++)
    {
        int num;
        cin >> num;

        vec[num] = 1;
    }
    vec[0] = 1;

    vector<cpx> res_mul = mul(vec);

    cin >> M;
    for (int i = 1; i <= M; i++)
    {
        int num;
        cin >> num;

        if (round(res_mul[num].real()) > 0)
            ans++;
    }

    cout << ans;

    return 0;
}