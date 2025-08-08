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
using namespace std;

#define INF __INT_MAX__
#define endl '\n'
#define PLL pair<long long, long long>
#define X first
#define Y second
#define MAX (40000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

int N, TC;
double ans;
vector<PLL> points;
vector<PLL> convex_hull;

long long CCW(PLL p1, PLL p2, PLL p3);
bool cmp_MinY(PLL p1, PLL p2);
bool cmp_CCW(PLL p1, PLL p2);
void get_convex_hull(void);
void solution(void);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    while (cin >> N && N != 0)
    {
        points.clear();
        convex_hull.clear();

        for (int i = 1; i <= N; i++)
        {
            PLL p;
            cin >> p.X >> p.Y;

            points.push_back(p);
        }

        solution();

        cout << fixed;
        cout.precision(2);
        cout << "Case " << ++TC << ": " << ceil(ans * 100) / 100 << endl;
    }

    return 0;
}

long long CCW(PLL p1, PLL p2, PLL p3)
{
    return (p1.X * p2.Y + p2.X * p3.Y + p3.X * p1.Y) - (p1.Y * p2.X + p2.Y * p3.X + p3.Y * p1.X);
}

bool cmp_MinY(PLL p1, PLL p2)
{
    if (p1.Y == p2.Y)
        return p1.X < p2.X;

    return p1.Y < p2.Y;
}

bool cmp_CCW(PLL p1, PLL p2)
{
    long long ccw = CCW(points[0], p1, p2);

    if (ccw != 0)
        return ccw > 0;

    if (p1.Y == p2.Y)
        return p1.X < p2.X;

    return p1.Y < p2.Y;
}

void get_convex_hull(void)
{
    sort(points.begin(), points.end(), cmp_MinY);
    sort(points.begin() + 1, points.end(), cmp_CCW);

    convex_hull.push_back(points[0]);
    convex_hull.push_back(points[1]);
    for (int i = 2; i < N; i++)
    {
        while (convex_hull.size() >= 2)
        {
            PLL p2 = convex_hull.back();
            convex_hull.pop_back();
            PLL p1 = convex_hull.back();

            if (CCW(p1, p2, points[i]) > 0)
            {
                convex_hull.push_back(p2);

                break;
            }
        }
        convex_hull.push_back(points[i]);
    }
}

void solution(void)
{
    get_convex_hull();

    double res = INF;
    int S = convex_hull.size();
    for (int i = 0; i < S; i++)
    {
        double tmp_positive = 0, tmp_negative = 0;
        PLL p1 = convex_hull[i % S], p2 = convex_hull[(i + 1) % S];
        int d_x = p2.X - p1.X, d_y = p2.Y - p1.Y, c = d_y * p1.X - d_x * p1.Y;

        for (int s = 1; s <= S - 2; s++)
        {
            PLL p3 = convex_hull[(i + 1 + s) % S];
            double d = (-d_y * p3.X + d_x * p3.Y + c) / sqrt(pow(d_x, 2) + pow(d_y, 2));

            (d > 0) ? tmp_positive = max(tmp_positive, d) : tmp_negative = min(tmp_negative, d);
        }

        res = min(res, tmp_positive - tmp_negative);
    }

    ans = res;
}