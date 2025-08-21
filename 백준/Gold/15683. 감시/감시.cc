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

#define FILL -1
#define OG 0

pair<int, int> dir[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
vector<int> types[6] = {{}, {0}, {0, 2}, {0, 1}, {0, 1, 2}, {0, 1, 2, 3}};
int ans = 987654321;
int N, M;
int office[8 + 1][8 + 1];
vector<tuple<int, int, int>> cctvs; //{..., {type, row, column}, ...}

void copyOffice(int dest[8 + 1][8 + 1], int src[8 + 1][8 + 1])
{
    for (int r = 1; r <= N; r++)
        for (int c = 1; c <= M; c++)
            dest[r][c] = src[r][c];
}

void rotate(int cctv_num)
{
    int type, _, __;
    tie(type, _, __) = cctvs[cctv_num];

    if (type == 5)
        return;

    for (auto &d : types[type])
        d = (d + 1) % 4;
}

void fillArea(int cctv_num)
{
    int type, cctv_r, cctv_c;
    tie(type, cctv_r, cctv_c) = cctvs[cctv_num];

    for (auto d : types[type])
    {
        int dir_r = dir[d].R, dir_c = dir[d].C;
        int cur_r = cctv_r, cur_c = cctv_c;

        while (true)
        {
            cur_r = cur_r + dir_r, cur_c = cur_c + dir_c;

            if (office[cur_r][cur_c] == 6 || (cur_r < 1 || N < cur_r || cur_c < 1 || M < cur_c))
                break;

            if (1 <= office[cur_r][cur_c] && office[cur_r][cur_c] <= 5)
                continue;

            office[cur_r][cur_c] = FILL;
        }
    }
}

int cntBlindZone(void)
{
    int cnt = 0;

    for (int r = 1; r <= N; r++)
        for (int c = 1; c <= M; c++)
            if (office[r][c] == 0)
                cnt++;

    return cnt;
}

void getMaxArea(int cctv_num)
{
    if (cctv_num == cctvs.size())
    {
        ans = min(ans, cntBlindZone());
        return;
    }

    int office_copy[8 + 1][8 + 1];
    copyOffice(office_copy, office);

    for (int dir = 1; dir <= 4; dir++)
    {
        fillArea(cctv_num);

        getMaxArea(cctv_num + 1);

        copyOffice(office, office_copy);

        rotate(cctv_num);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> M;
    for (int r = 1; r <= N; r++)
        for (int c = 1; c <= M; c++)
        {
            int type;
            cin >> type;
            office[r][c] = type;

            if ((1 <= type) && (type <= 5))
                cctvs.push_back({type, r, c});
        }

    getMaxArea(0);

    cout << ans;

    return 0;
}
