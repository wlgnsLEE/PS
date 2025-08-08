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
#define MAX (1'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    bool flag = true;
    int N, max_speed = 0;
    vector<tuple<int, int, int>> v;

    cin >> N;
    for (int i = 0; i <= N; i++)
    {
        int x_i, y_i, E_i;
        cin >> x_i >> y_i >> E_i;

        v.push_back({x_i, y_i, E_i});
    }

    for (int i = 1; i <= N; i++)
    {
        auto [x_0, y_0, E_0] = v[0];
        auto [x_i, y_i, E_i] = v[i];
        int wifi = max(0, E_0 - (abs(x_i - x_0) + abs(y_i - y_0))), hotspot = 0;

        for (int j = 1; j <= N; j++)
        {
            auto [x_j, y_j, E_j] = v[j];
            hotspot += max(0, E_j - (abs(x_j - x_i) + abs(y_j - y_i)));
        }

        max_speed = max(max_speed, wifi - hotspot);
    }

    (max_speed > 0) ? cout << max_speed : cout << "IMPOSSIBLE";

    return 0;
}
