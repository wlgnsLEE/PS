#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <stack>
#include <map>
#include <set>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int DP[301] = {0};
    vector<int> stairs = {0};
    int N;
    cin >> N;

    for (int i = 1; i <= N; i++)
    {
        int score;
        cin >> score;

        stairs.push_back(score);
    }

    DP[1] = stairs[1];
    DP[2] = stairs[1] + stairs[2];
    DP[3] = max(stairs[1] + stairs[3], stairs[2] + stairs[3]);

    for (int i = 4; i <= N; i++)
    {
        DP[i] = max(DP[i - 3] + stairs[i - 1] + stairs[i], DP[i - 2] + stairs[i]);
    }

    cout << DP[N];

    return 0;
}