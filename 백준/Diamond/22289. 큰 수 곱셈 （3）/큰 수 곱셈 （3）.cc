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