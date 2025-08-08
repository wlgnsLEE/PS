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
#define Y second
#define MAX (1'000'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))
#define int long long

PLL operator-(PLL p1, PLL p2)
{
    return {p1.X - p2.X, p1.Y - p2.Y};
}

long long CCW(PLL p1, PLL p2, PLL p3);
bool cmpMinY(PLL p1, PLL p2);
bool cmpCCW(PLL p1, PLL p2);
void getConvexHull(void);

int N, R;
vector<PLL> points, convex_hull;

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N >> R;
    for (int i = 1; i <= N; i++)
    {
        long long x, y;
        cin >> x >> y;

        points.push_back({x, y});
    }

    getConvexHull();

    double ans = INF;
    for (int i_cur = 0, j_cur = 1; i_cur < convex_hull.size(); i_cur++)
    {
        int i_next = (i_cur + 1) % convex_hull.size();
        PLL p1 = convex_hull[i_cur], p2 = convex_hull[i_next];
        int d_x = p2.X - p1.X, d_y = p2.Y - p1.Y, c = d_y * p1.X - d_x * p1.Y;

        double tmp_ans = 0.0;
        while (true)
        {
            PLL p3 = convex_hull[j_cur];
            tmp_ans = max(tmp_ans, (-d_y * p3.X + d_x * p3.Y + c) / sqrt(pow(d_x, 2) + pow(d_y, 2)));

            int j_next = (j_cur + 1) % convex_hull.size();

            if (CCW({0, 0}, convex_hull[i_next] - convex_hull[i_cur], convex_hull[j_next] - convex_hull[j_cur]) > 0)
                j_cur = j_next;

            else
                break;
        }

        ans = min(ans, tmp_ans);
    }

    cout << fixed;
    cout.precision(12);
    cout << ans;

    return 0;
}

long long CCW(PLL p1, PLL p2, PLL p3)
{
    return (p1.X * p2.Y + p2.X * p3.Y + p3.X * p1.Y) - (p1.Y * p2.X + p2.Y * p3.X + p3.Y * p1.X);
}

bool cmpMinY(PLL p1, PLL p2)
{
    if (p1.Y == p2.Y)
        return p1.X < p2.X;

    return p1.Y < p2.Y;
}

bool cmpCCW(PLL p1, PLL p2)
{
    long long ccw = CCW(points[0], p1, p2);

    if (ccw != 0)
        return ccw > 0;

    if (p1.Y == p2.Y)
        return p1.X < p2.X;

    return p1.Y < p2.Y;
}

void getConvexHull(void)
{
    sort(points.begin(), points.end(), cmpMinY);
    sort(points.begin() + 1, points.end(), cmpCCW);

    convex_hull.push_back(points[0]);
    convex_hull.push_back(points[1]);

    for (int i = 2; i < points.size(); i++)
    {
        while (convex_hull.size() >= 2)
        {
            PLL point2 = convex_hull.back();
            convex_hull.pop_back();
            PLL point1 = convex_hull.back();

            if (CCW(point1, point2, points[i]) > 0)
            {
                convex_hull.push_back(point2);

                break;
            }
        }

        convex_hull.push_back(points[i]);
    }
}