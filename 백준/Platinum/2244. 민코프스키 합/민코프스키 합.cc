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

int N, M;
double ans;
vector<PLL> polygonA, polygonB;
vector<PLL> points, convex_hull;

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

    cin >> N >> M;
    polygonA = vector<PLL>(N);
    polygonB = vector<PLL>(M);
    for (int n = 0; n < N; n++)
        cin >> polygonA[n].X >> polygonA[n].Y;
    for (int m = 0; m < M; m++)
        cin >> polygonB[m].X >> polygonB[m].Y;

    solution();

    cout << convex_hull.size() << endl;
    for (auto p : convex_hull)
        cout << p.X << " " << p.Y << endl;

    return 0;
}

long long CCW(PLL p1, PLL p2, PLL p3)
{
    return (p1.X * p2.Y + p2.X * p3.Y + p3.X * p1.Y) - (p1.Y * p2.X + p2.Y * p3.X + p3.Y * p1.X);
}

bool cmp_MinY(PLL p1, PLL p2)
{
    if (p1.X == p2.X)
        return p1.Y < p2.Y;

    return p1.X < p2.X;
}

bool cmp_CCW(PLL p1, PLL p2)
{
    long long ccw = CCW(points[0], p1, p2);

    if (ccw != 0)
        return ccw > 0;

    if (p1.X == p2.X)
        return p1.Y < p2.Y;

    return p1.X < p2.X;
}

void get_convex_hull(void)
{
    sort(points.begin(), points.end(), cmp_MinY);
    sort(points.begin() + 1, points.end(), cmp_CCW);

    convex_hull.push_back(points[0]);
    convex_hull.push_back(points[1]);
    for (int i = 2; i < N * M; i++)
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
    set<PLL> tmp_points;

    for (int n = 0; n < N; n++)
    {
        for (int m = 0; m < M; m++)
        {
            points.push_back({polygonA[n].X + polygonB[m].X, polygonA[n].Y + polygonB[m].Y});
        }
    }

    get_convex_hull();
}