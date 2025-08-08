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
using namespace std;

#define INF __INT_MAX__
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (200'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

pair<int, int> parseInput(string str)
{
    pair<int, int> ret;
    int w = 0, n, d = 1, tmp = 0;
    bool flag = false;

    for (int i = 0; i < str.size(); i++)
    {
        if (str[i] == ',')
        {
            w = tmp;
            tmp = 0;

            continue;
        }
        else if (str[i] == '/')
        {
            n = tmp;
            tmp = 0;

            flag = true;
            continue;
        }

        tmp *= 10;
        tmp += str[i] - '0';
    }
    (flag) ? d = tmp : n = tmp;

    ret = {w * d + n, d};

    return ret;
}

int getGCD(int num1, int num2)
{
    if (num2 == 0)
        return num1;

    return getGCD(num2, (num1 % num2));
}

pair<int, int> calc(vector<pair<int, int>> v)
{
    pair<int, int> ans = {v[0].first, v[0].second};

    for (int i = 1, gcd; i < v.size(); i++)
    {
        ans.first = ans.first * v[i].second + v[i].first * ans.second;
        ans.second = ans.second * v[i].second;

        gcd = getGCD(ans.first, ans.second);
        ans.first /= gcd;
        ans.second /= gcd;
    }

    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    for (int N, tc = 1; cin >> N && N != 0; tc++)
    {
        pair<int, int> ans;
        vector<pair<int, int>> v;

        while (N--)
        {
            string str;
            cin >> str;

            v.push_back(parseInput(str));
        }

        ans = calc(v);

        cout << "Test " << tc << ": ";
        if (ans.first == 0)
            cout << 0;

        else if (ans.first < ans.second)
            cout << ans.first << "/" << ans.second;

        else
        {
            int w = ans.first / ans.second;
            int n = ans.first % ans.second;

            if (n == 0)
                cout << w;

            else
                cout << w << "," << n << "/" << ans.second;
        }
        cout << endl;
    }

    return 0;
}
