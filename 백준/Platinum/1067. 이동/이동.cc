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

    int n, ans=0;
    vector<cpx> a, b;

    cin>>n;
    a.resize(2*n), b.resize(n);
    for(int i=0; i<n; i++)
    {
        int x;
        cin>>x;
    
        a[i] = a[i+n] = x;
    }
    for(int i=0; i<n; i++)
    {
        int y;
        cin>>y;
        
        b[(n-1)-i] = y;
    }

    vector<cpx> res_mul = mul(a,b);
    for(auto e : res_mul)
    {
        ans = max(ans,  (int)round(e.real()));
    }

    cout<<ans;

    return 0;
}