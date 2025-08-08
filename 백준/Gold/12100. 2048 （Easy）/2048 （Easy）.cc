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
int board[21][21];
int ans = 0;

int move_up(void);
int move_down(void);
int move_left(void);
int move_right(void);
void copy_board(int A[21][21], int B[21][21]);

void solve(int cnt_recur, int tmp_max);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;

    for (int r = 1; r <= N; r++)
    {
        for (int c = 1; c <= N; c++)
        {
            cin >> board[r][c];

            ans = max(ans, board[r][c]);
        }
    }

    solve(0, 0);

    cout << ans;

    return 0;
}
void copy_board(int A[21][21], int B[21][21])
{
    for (int r = 1; r <= N; r++)
        for (int c = 1; c <= N; c++)
            A[r][c] = B[r][c];
}

int move_up(void)
{
    int ret = 0;

    for (int c = 1; c <= N; c++)
    {
        for (int r = 1; r < N; r++)
        {
            bool flag = false;

            if (board[r][c] == 0)
                flag = true;

            for (int i = r + 1; i <= N; i++)
            {
                if (board[i][c] == 0)
                    continue;

                if (flag)
                {
                    board[r][c] = board[i][c];
                    board[i][c] = 0;

                    r--;
                    break;
                }

                if (board[i][c] != board[r][c])
                {
                    break;
                }

                board[r][c] += board[i][c];
                board[i][c] = 0;

                ret = max(ret, board[r][c]);

                break;
            }
        }
    }

    return ret;
}

int move_down(void)
{
    int ret = 0;

    for (int c = 1; c <= N; c++)
    {
        for (int r = N; r > 1; r--)
        {
            bool flag = false;

            if (board[r][c] == 0)
                flag = true;

            for (int i = r - 1; i >= 1; i--)
            {
                if (board[i][c] == 0)
                    continue;

                if (flag)
                {
                    board[r][c] = board[i][c];
                    board[i][c] = 0;

                    r++;
                    break;
                }

                if (board[i][c] != board[r][c])
                {
                    break;
                }
                board[r][c] += board[i][c];
                board[i][c] = 0;

                ret = max(ret, board[r][c]);

                break;
            }
        }
    }

    return ret;
}

int move_left(void)
{
    int ret = 0;

    for (int r = 1; r <= N; r++)
    {
        for (int c = 1; c < N; c++)
        {
            bool flag = false;

            if (board[r][c] == 0)
                flag = true;

            for (int i = c + 1; i <= N; i++)
            {
                if (board[r][i] == 0)
                    continue;

                if (flag)
                {
                    board[r][c] = board[r][i];
                    board[r][i] = 0;

                    c--;
                    break;
                }

                if (board[r][i] != board[r][c])
                {
                    break;
                }

                board[r][c] += board[r][i];
                board[r][i] = 0;

                ret = max(ret, board[r][c]);

                break;
            }
        }
    }

    return ret;
}

int move_right(void)
{
    int ret = 0;

    for (int r = 1; r <= N; r++)
    {
        for (int c = N; c > 1; c--)
        {
            bool flag = false;

            if (board[r][c] == 0)
                flag = true;

            for (int i = c - 1; i >= 1; i--)
            {
                if (board[r][i] == 0)
                    continue;

                if (flag)
                {
                    board[r][c] = board[r][i];
                    board[r][i] = 0;

                    c++;
                    break;
                }

                if (board[r][i] != board[r][c])
                {
                    break;
                }

                board[r][c] += board[r][i];
                board[r][i] = 0;

                ret = max(ret, board[r][c]);

                break;
            }
        }
    }

    return ret;
}

void solve(int cnt_recur, int tmp_max)
{
    ans = max(ans, tmp_max);

    if (cnt_recur == 5)
        return;

    int origin_board[21][21];
    copy_board(origin_board, board);

    solve(cnt_recur + 1, move_up());
    copy_board(board, origin_board);

    solve(cnt_recur + 1, move_down());
    copy_board(board, origin_board);

    solve(cnt_recur + 1, move_left());
    copy_board(board, origin_board);

    solve(cnt_recur + 1, move_right());
    copy_board(board, origin_board);
}