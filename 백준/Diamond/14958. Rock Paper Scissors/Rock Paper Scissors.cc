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

void FFT(vector<cpx> &f, bool isInv)
{
    int n = f.size();

    for (int i = 1, j = 0; i < n; i++)
    {
        int bit = n / 2;

        while (j >= bit)
        {
            j -= bit;
            bit /= 2;
        }

        j += bit;

        if (i < j)
            swap(f[i], f[j]);
    }

    for (int k = 1; k < n; k *= 2)
    {
        cpx w;
        (isInv) ? w = cpx(cos(-PI / k), sin(-PI / k)) : w = cpx(cos(PI / k), sin(PI / k));

        for (int i = 0; i < n; i += k * 2)
        {
            cpx w_i(1, 0);

            for (int j = 0; j < k; j++)
            {
                cpx even = f[i + j];
                cpx odd = f[i + j + k];

                f[i + j] = even + w_i * odd;
                f[i + j + k] = even - w_i * odd;

                w_i *= w;
            }
        }
    }
}

vector<cpx> mul(vector<cpx> a, vector<cpx> b)
{
    int n = 1;

    while (n <= a.size() || n <= b.size())
        n <<= 1;
    n <<= 1;
    a.resize(n), b.resize(n);
    vector<cpx> c(n);

    FFT(a, false), FFT(b, false);

    for (int i = 0; i < n; i++)
        c[i] = a[i] * b[i];

    FFT(c, true);
    for (int i = 0; i < n; i++)
        c[i] /= cpx(n, 0);

    return c;
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N, M; cin >> N >> M;

    string a, b; cin >> a >> b;

    vector<cpx> v(N), u(M), win(N+M-1);

    for(int i=0; i<N; i++) {
        if(a[i] == 'R') v[i] = 1;
        else v[i] = 0;
    }
    for(int i=0; i<M; i++) {
        if(b[(M-1)-i] == 'P') u[i] = 1;
        else u[i] = 0;
    }

    vector<cpx> w = mul(v, u);
    for(int i=0; i<N+M-1; i++) win[i] += w[i];


    for(int i=0; i<N; i++) {
        if(a[i] == 'P') v[i] = 1;
        else v[i] = 0;
    }
    for(int i=0; i<M; i++) {
        if(b[(M-1)-i] == 'S') u[i] = 1;
        else u[i] = 0;
    }

    w = mul(v, u);
    for(int i=0; i<N+M-1; i++) win[i] += w[i];


    for(int i=0; i<N; i++) {
        if(a[i] == 'S') v[i] = 1;
        else v[i] = 0;
    }
    for(int i=0; i<M; i++) {
        if(b[(M-1)-i] == 'R') u[i] = 1;
        else u[i] = 0;
    }

    w = mul(v, u);
    for(int i=0; i<N+M-1; i++) win[i] += w[i];


    int ans = 0;
    for(int i=M-1; i<N+M-1; i++) ans = max(ans, (int)round(win[i].real()));

    cout << ans << endl;

    return 0;
}