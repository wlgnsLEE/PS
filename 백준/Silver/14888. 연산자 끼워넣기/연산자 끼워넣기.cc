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

void compute(int idx);

int N;
vector<int> numbers;
int operators[4] = {0};
int res;
int res_max = -1000000000;
int res_min = 1000000000;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> N;

    for (int i = 1; i <= N; i++)
    {
        int tmp;
        cin >> tmp;

        numbers.push_back(tmp);
    }

    for (int i = 0; i < 4; i++)
        cin >> operators[i];

    res = numbers[0];

    compute(1);

    cout << res_max << '\n'
         << res_min;

    return 0;
}

void compute(int idx)
{
    if (idx == N)
    {
        res_max = max(res_max, res);
        res_min = min(res_min, res);

        return;
    }

    for (int i = 0; i < 4; i++)
    {
        if (operators[i] > 0)
        {
            int tmp_res = res;

            if (i == 0)
                res += numbers[idx];

            else if (i == 1)
                res -= numbers[idx];

            else if (i == 2)
                res *= numbers[idx];

            else
                res /= numbers[idx];

            operators[i]--;

            compute(idx + 1);

            operators[i]++;

            res = tmp_res;
        }
    }
}