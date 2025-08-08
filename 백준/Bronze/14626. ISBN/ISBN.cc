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
#define R first
#define Y second
#define C second
#define MAX (100 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int sum = 0, idx = 0;
    string isbn;
    cin >> isbn;

    for (int i = 0; i < isbn.size(); i++)
    {
        if (isbn[i] == '*')
        {
            idx = i;
            continue;
        }

        int num = isbn[i] - '0';

        sum += (1 + 2 * (i % 2)) * num;
    }

    for (int n = 0; n <= 9; n++)
        if ((sum + n * (1 + 2 * (idx % 2))) % 10 == 0)
            cout << n;

    return 0;
}
