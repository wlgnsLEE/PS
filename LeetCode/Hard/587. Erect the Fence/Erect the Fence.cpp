#define PLL pair<long long, long long>
#define X first
#define Y second

class Solution {
private:
    int N;
    static inline vector<PLL> points;

    vector<PLL> getPoints(vector<vector<int>>& trees)
    {
        vector<PLL> points;

        for(vector<int> tree : trees)
        {
            points.push_back({tree[0], tree[1]});
        }

        return points;
    }

    vector<vector<int>> toVector(vector<PLL> convexHull)
    {
        vector<vector<int>> v;

        for(PLL point : convexHull)
        {
            vector<int> vp(2, 0);
            vp[0] = point.X;
            vp[1] = point.Y;
            
            v.push_back(vp);
        }

        return v;
    }

    static long long CCW(PLL p1, PLL p2, PLL p3)
    {
        long long tmp1 = p1.X * p2.Y + p2.X * p3.Y + p3.X * p1.Y;
        long long tmp2 = p1.Y * p2.X + p2.Y * p3.X + p3.Y * p1.X;

        return tmp1-tmp2;
    }

    static bool cmpMinY(PLL p1, PLL p2)
    {
        if(p1.Y == p2.Y) return p1.X < p2.X;

        return p1.Y < p2.Y;
    }

    static bool cmpCCW(PLL p1, PLL p2)
    {
        long long ccw = CCW(points[0], p1, p2);

        if(ccw!=0) return ccw>0;

        if(p1.Y == p2.Y) return p1.X < p2.X;

        return p1.Y < p2.Y;
    }

    vector<PLL> getConvexHull(void)
    {
        vector<PLL> v;

        sort(points.begin(),points.end(),cmpMinY);
        stable_sort(points.begin()+1,points.end(),cmpCCW);

        int idx = N - 1;
        while (idx > 1 && CCW(points[0], points[idx - 1], points[idx]) == 0) {
            idx--;
        }
        reverse(points.begin() + idx, points.end());

        v.push_back(points[0]);
        v.push_back(points[1]);

        for(int i=2;i<N;i++)
        {
            while(v.size()>=2)
            {
                PLL front1 = v.back(); v.pop_back();
                PLL front2 = v.back();

                if(CCW(front2, front1, points[i])>=0)
                {
                    v.push_back(front1);

                    break;
                }
            }

            v.push_back(points[i]);
        }

        return v;
    }


public:
    vector<vector<int>> outerTrees(vector<vector<int>>& trees) {
        this->N = trees.size();

        if (N <= 3) return trees;
        
        this->points = getPoints(trees);

        vector<PLL> convexHull = getConvexHull();

        return toVector(convexHull);
    }
};