#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> bake_pi(const vector<int>& pat) {
    int n = pat.size();
    vector<int> pi(n, 0);
    int j = 0;

    for (int i = 1; i < n; ++i) {
        while (j > 0 && pat[i] != pat[j]) {
            j = pi[j - 1];
        }
        if (pat[i] == pat[j]) {
            ++j;
            pi[i] = j;
        }
    }
    return pi;
}

void solve() {
    int n;
    cin >> n;
    vector<int> pat(n);
    for (int i = 0; i < n; ++i) {
        cin >> pat[i];
    }

    reverse(pat.begin(), pat.end());

    int k = 0, p = 0;
    int total = 1e9;

    vector<int> pi = bake_pi(pat);

    for (int i = 0; i < pi.size(); ++i) {
        int kk = pi.size() - (i + 1);
        int pp = (i + 1) - pi[i];
        if (kk + pp < total) {
            total = kk + pp;
            k = kk;
            p = pp;
        }
    }

    cout << k << " " << p << endl;
}

int main() {
    solve();
    return 0;
}
