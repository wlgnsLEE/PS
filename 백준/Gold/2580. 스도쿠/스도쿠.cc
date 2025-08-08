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

void fill_board(int n);

int board[9][9];
bool check_row[9][10];
bool check_col[9][10];
bool check_square[9][10];
vector<pair<int, int>> blank;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            cin >> board[r][c];

            check_row[r][board[r][c]] = true;
            check_col[c][board[r][c]] = true;
            check_square[(r / 3) * 3 + (c / 3)][board[r][c]] = true;

            if (board[r][c] == 0)
            {
                blank.push_back({r, c});
            }
        }
    }

    fill_board(0);

    return 0;
}

void fill_board(int n)
{
    if (n == blank.size())
    {
        for (int r = 0; r < 9; r++)
        {
            for (int c = 0; c < 9; c++)
            {
                cout << board[r][c] << ' ';
            }

            cout << '\n';
        }

        exit(EXIT_SUCCESS);
    }

    int cur_r = blank[n].first;
    int cur_c = blank[n].second;

    for (int i = 1; i <= 9; i++)
    {
        if (!check_row[cur_r][i] && !check_col[cur_c][i] && !check_square[(cur_r / 3) * 3 + (cur_c / 3)][i])
        {
            board[cur_r][cur_c] = i;
            check_row[cur_r][i] = true;
            check_col[cur_c][i] = true;
            check_square[(cur_r / 3) * 3 + (cur_c / 3)][i] = true;

            fill_board(n + 1);

            check_row[cur_r][i] = false;
            check_col[cur_c][i] = false;
            check_square[(cur_r / 3) * 3 + (cur_c / 3)][i] = false;
        }
    }
}