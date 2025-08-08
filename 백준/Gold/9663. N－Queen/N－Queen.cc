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

void func(int cnt);
bool check(int cnt);

int N;
int res = 0;
bool v[14] = {false};
int board[14] = {0};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;

    func(0);

    cout << res;

    return 0;
}

void func(int cnt)
{
    if (cnt == N)
    {
        res++;

        return;
    }

    for (int i = 0; i < N; i++)
    {
        if (!v[i])
        {
            board[cnt] = i;

            if (!check(cnt))
                continue;

            v[i] = true;

            func(cnt + 1);

            v[i] = false;
        }
    }
}

bool check(int cnt)
{
    for (int i = cnt; i > 0; i--)
    {
        for (int j = i - 1; j >= 0; j--)
        {
            if (abs(board[j] - board[i]) == abs(j - i))
                return false;
        }
    }

    return true;
}