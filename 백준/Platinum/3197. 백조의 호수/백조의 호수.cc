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

int solve(void);
void InitState(void);
void SeparateArea(int r, int c, int num);
void melt(void);
int Find(int c);
void Union(int a, int b);

int r_move[4] = {1, -1, 0, 0};
int c_move[4] = {0, 0, 1, -1};

int R, C;
int areaNum = 1;
char lake[1501][1501];
int area_nums[1501][1501];
vector<int> area;
vector<int> area_swan;
queue<pair<int, int>> Q;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> R >> C;

    for (int r = 1; r <= R; r++)
    {
        for (int c = 1; c <= C; c++)
        {
            cin >> lake[r][c];
        }
    }

    cout << solve();

    return 0;
}

int Find(int c)
{
    if (c == area[c])
        return c;

    return area[c] = Find(area[c]);
}

void Union(int a, int b)
{
    int A = Find(a);
    int B = Find(b);

    if (A == B)
        return;

    area[A] = B;
}

int solve(void)
{
    int ret = 0;

    InitState();

    area.resize(areaNum + 1);
    for (int i = 0; i <= areaNum; i++)
        area[i] = i;

    while (true)
    {
        if (Find(area_swan[0]) == Find(area_swan[1]))
            return ret;

        melt();

        ret++;
    }
}

void melt(void)
{
    int QSize = Q.size();

    while (QSize--)
    {
        int cur_r = Q.front().first;
        int cur_c = Q.front().second;

        lake[cur_r][cur_c] = '.';

        Q.pop();

        for (int i = 0; i < 4; i++)
        {
            int next_r = cur_r + r_move[i];
            int next_c = cur_c + c_move[i];

            if (next_r < 1 || R < next_r || next_c < 1 || C < next_c)
                continue;

            if (lake[next_r][next_c] == 'X')
            {
                // lake[next_r][next_c] = '.';
                if (!area_nums[next_r][next_c])
                {
                    area_nums[next_r][next_c] = area_nums[cur_r][cur_c];
                    Q.push({next_r, next_c});
                    continue;
                }
            }

            if (((lake[next_r][next_c] == '.') || (lake[next_r][next_c] == 'L')) && (Find(area_nums[cur_r][cur_c]) != Find(area_nums[next_r][next_c])))
                Union(area_nums[cur_r][cur_c], area_nums[next_r][next_c]);
        }
    }
}

void InitState(void)
{
    for (int r = 1; r <= R; r++)
    {
        for (int c = 1; c <= C; c++)
        {
            if (!area_nums[r][c] && ((lake[r][c] == '.') || (lake[r][c] == 'L')))
            {
                SeparateArea(r, c, areaNum);

                areaNum++;
            }
        }
    }
}

void SeparateArea(int r, int c, int num)
{
    queue<pair<int, int>> q;

    area_nums[r][c] = num;

    q.push({r, c});

    while (!q.empty())
    {
        int cur_r = q.front().first;
        int cur_c = q.front().second;

        if (lake[cur_r][cur_c] == 'L')
            area_swan.push_back(num);

        q.pop();

        for (int i = 0; i < 4; i++)
        {
            int next_r = cur_r + r_move[i];
            int next_c = cur_c + c_move[i];

            if (next_r < 1 || R < next_r || next_c < 1 || C < next_c)
                continue;

            if (area_nums[next_r][next_c])
                continue;

            if (lake[next_r][next_c] == 'X')
            {
                // lake[next_r][next_c] = '.';
                area_nums[next_r][next_c] = num;
                Q.push({next_r, next_c});
                continue;
            }

            area_nums[next_r][next_c] = num;

            q.push({next_r, next_c});
        }
    }
}