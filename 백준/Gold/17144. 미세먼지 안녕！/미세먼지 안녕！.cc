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

void diffuse(void);
void purifier(int r_puri_u, int r_puri_d);
int func(int T);

int pos_purifier[2] = {0, 0};
int r_move[4] = {0, 0, 1, -1};
int c_move[4] = {1, -1, 0, 0};
int diffused[51][51];

int R, C, T;
int room[51][51];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> R >> C >> T;

    for (int r = 1; r <= R; r++)
    {
        for (int c = 1; c <= C; c++)
        {
            cin >> room[r][c];

            if (room[r][c] == -1)
            {
                if (pos_purifier[0] != 0)
                    pos_purifier[1] = r;

                else
                    pos_purifier[0] = r;
            }
        }
    }

    cout << func(T);

    return 0;
}

void diffuse(void)
{
    for (int r = 1; r <= R; r++)
        for (int c = 1; c <= C; c++)
            diffused[r][c] = 0;

    for (int r = 1; r <= R; r++)
    {
        for (int c = 1; c <= C; c++)
        {
            if (room[r][c] >= 5)
            {
                int cnt_diff = 0;
                int diff_val = room[r][c] / 5;

                for (int i = 0; i < 4; i++)
                {
                    int next_r = r + r_move[i];
                    int next_c = c + c_move[i];

                    if (1 <= next_r && next_r <= R && 1 <= next_c && next_c <= C)
                    {
                        if (room[next_r][next_c] != -1)
                        {
                            cnt_diff++;

                            diffused[next_r][next_c] += diff_val;
                        }
                    }
                }

                room[r][c] -= cnt_diff * diff_val;
            }
        }
    }

    for (int r = 1; r <= R; r++)
    {
        for (int c = 1; c <= C; c++)
        {
            room[r][c] += diffused[r][c];
        }
    }
}

void purifier(int r_puri_u, int r_puri_d)
{
    for (int r = r_puri_u - 1; r > 1; r--)
        room[r][1] = room[r - 1][1];

    for (int c = 1; c < C; c++)
        room[1][c] = room[1][c + 1];

    for (int r = 1; r < r_puri_u; r++)
        room[r][C] = room[r + 1][C];

    for (int c = C; c > 2; c--)
        room[r_puri_u][c] = room[r_puri_u][c - 1];

    room[r_puri_u][2] = 0;

    for (int r = r_puri_d + 1; r < R; r++)
        room[r][1] = room[r + 1][1];

    for (int c = 1; c < C; c++)
        room[R][c] = room[R][c + 1];

    for (int r = R; r > r_puri_d; r--)
        room[r][C] = room[r - 1][C];

    for (int c = C; c > 2; c--)
        room[r_puri_d][c] = room[r_puri_d][c - 1];

    room[r_puri_d][2] = 0;
}

int func(int T)
{
    int sum = 0;

    while (T--)
    {
        diffuse();

        purifier(pos_purifier[0], pos_purifier[1]);
    }

    room[pos_purifier[0]][1] = 0;
    room[pos_purifier[1]][1] = 0;

    for (int r = 1; r <= R; r++)
        for (int c = 1; c <= C; c++)
            sum += room[r][c];

    return sum;
}