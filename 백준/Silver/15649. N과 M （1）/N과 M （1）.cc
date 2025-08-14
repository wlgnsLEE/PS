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

int N, M;

void back_tracking(vector<int> vec, bool selected[]);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    bool selected[9] = {false};
    vector<int> vec;

    cin >> N >> M;

    back_tracking(vec, selected);

    return 0;
}

void back_tracking(vector<int> vec, bool selected[])
{
    if (vec.size() > M)
        return;

    if (vec.size() == M)
    {
        for (int i = 0; i < M; i++)
            cout << vec[i] << ' ';

        cout << '\n';

        return;
    }

    for (int i = 1; i <= N; i++)
    {
        if (!selected[i])
        {
            selected[i] = true;

            vec.push_back(i);

            back_tracking(vec, selected);

            vec.pop_back();

            selected[i] = false;
        }
    }
}