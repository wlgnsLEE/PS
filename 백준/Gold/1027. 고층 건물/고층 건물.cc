#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>
#include <map>
#include <set>
using namespace std;

int N;
int ans = 0;
int buildings[51];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;

    for (int i = 0; i < N; i++)
        cin >> buildings[i];

    for (int i = 0; i < N; i++)
    {
        double min_slope = 1000000000;
        double max_slope = -1000000000;
        int tmp_ans = 0;

        for (int l = i - 1; l >= 0; l--)
        {
            double tmp_slope = (buildings[i] - buildings[l]) / ((double)i - l);

            if (min_slope > tmp_slope)
            {
                min_slope = tmp_slope;

                tmp_ans++;
            }
        }

        for (int r = i + 1; r < N; r++)
        {
            double tmp_slope = (buildings[r] - buildings[i]) / ((double)r - i);

            if (max_slope < tmp_slope)
            {
                max_slope = tmp_slope;

                tmp_ans++;
            }
        }

        ans = max(ans, tmp_ans);
    }

    cout << ans;

    return 0;
}