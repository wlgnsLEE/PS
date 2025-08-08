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

struct Gear
{
    vector<int> shape;
    int up = 0, right = 2, left = 6;

    Gear(void) {}
    Gear(vector<int> v) : shape(v) {}
};

vector<Gear> gears(4);

void rotate(int num, int dir, vector<bool> visited);
int score(void);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    for (int i = 0; i < 4; i++)
    {
        vector<int> v(8, 0);
        string shape;
        cin >> shape;

        for (int j = 0; j < 8; j++)
        {
            v[j] = shape[j] - '0';
        }

        gears[i] = Gear(v);
    }

    int k;
    cin >> k;
    while (k--)
    {
        int num, dir;
        cin >> num >> dir;

        rotate(num - 1, -dir, vector<bool>(4, false));
    }

    cout << score() << endl;

    return 0;
}

void rotate(int num, int dir, vector<bool> visited)
{
    if (num < 0 || num >= 4)
        return;

    if (visited[num])
        return;

    visited[num] = true;

    if (num >= 1 && (gears[num].shape[gears[num].left] + gears[num - 1].shape[gears[num - 1].right]) == 1)
        rotate(num - 1, -dir, visited);

    if (num <= 2 && (gears[num].shape[gears[num].right] + gears[num + 1].shape[gears[num + 1].left]) == 1)
        rotate(num + 1, -dir, visited);

    gears[num].left = (gears[num].left + dir + 8) % 8;
    gears[num].right = (gears[num].right + dir + 8) % 8;
    gears[num].up = (gears[num].up + dir + 8) % 8;
}

int score(void)
{
    int ret = 0;

    for (int i = 0; i < 4; i++)
        ret += gears[i].shape[gears[i].up] * pow(2, i);

    return ret;
}