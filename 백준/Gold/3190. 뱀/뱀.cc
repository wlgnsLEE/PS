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
#define MAX (1'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

#define APPLE 101
#define RIGHT 0
#define DOWN 1
#define LEFT 2
#define UP 3

int d_r[4] = {0, 1, 0, -1};
int d_c[4] = {1, 0, -1, 0};

int board[101][101];
int N, K, L;
map<int, int> cmd;
deque<pair<int, int>> snake = {{1, 1}};
pair<int, int> head = {1, 1};

int func()
{
    int time = 0, d = RIGHT;

    while (true)
    {
        time++;

        int h_r, h_c, n_r, n_c;
        h_r = head.R, h_c = head.C;
        n_r = h_r + d_r[d], n_c = h_c + d_c[d];

        snake.push_front({n_r, n_c});

        if (n_r < 1 || N < n_r || n_c < 1 || N < n_c || board[n_r][n_c] == 1)
            break;

        if (board[n_r][n_c] != APPLE)
        {
            pair<int, int> tail = snake.back();
            board[tail.R][tail.C] = 0;
            snake.pop_back();
        }

        head = {n_r, n_c};
        board[n_r][n_c] = 1;

        if (cmd.find(time) != cmd.end())
            (cmd[time] == RIGHT) ? (d = (d + 1) % 4) : (d = (d + 3) % 4);
    }

    return time;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> K;
    while (K--)
    {
        int r, c;
        cin >> r >> c;

        board[r][c] = APPLE;
    }
    cin >> L;
    while (L--)
    {
        int i;
        char d;
        cin >> i >> d;

        (d == 'D') ? cmd[i] = RIGHT : cmd[i] = LEFT;
    }

    cout << func();

    return 0;
}
