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

void Z(int len, int x, int y);

int N, row, col;
int cnt = 0;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> N >> row >> col;

    Z(pow(2, N), 0, 0);

    return 0;
}

void Z(int len, int x, int y)
{
    if (len == 1)
    {
        cout << cnt;

        return;
    }

    int next_len = len / 2;
    int square = next_len * next_len;

    if (x + next_len <= col)
    {
        x += next_len;

        cnt += square;
    }

    if (y + next_len <= row)
    {
        y += next_len;

        cnt += 2 * square;
    }

    Z(next_len, x, y);
}