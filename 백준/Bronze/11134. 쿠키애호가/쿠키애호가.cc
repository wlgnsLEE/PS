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

#define INF 1'000'000'000
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (3'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int TC;

    cin >> TC;
    while (TC--)
    {
        int N, C;
        cin >> N >> C;

        cout << ((N % C == 0) ? (N / C) : (N / C + 1)) << endl;
    }

    return 0;
}
