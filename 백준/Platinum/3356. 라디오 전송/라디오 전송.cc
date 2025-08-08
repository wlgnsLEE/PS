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
using namespace std;

#define INF __INT_MAX__
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (360000)
#define MAX_LEVEL (int)floor(log2(MAX))

vector<int> fail(string ad);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int L;
    string ad;
    vector<int> pi;

    cin >> L >> ad;

    pi = fail(ad);
    cout << L - pi[L - 1];

    return 0;
}

vector<int> fail(string ad)
{
    vector<int> ret(ad.size(), 0);

    for (int i = 1, j = 0; i < ret.size(); i++)
    {
        while (j > 0 && ad[i] != ad[j])
            j = ret[j - 1];

        if (ad[i] == ad[j])
            ret[i] = ++j;
    }

    return ret;
}