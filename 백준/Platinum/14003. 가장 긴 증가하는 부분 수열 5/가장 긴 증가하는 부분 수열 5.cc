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

int N;
vector<int> ans, route;
int A[1000005];
int R[1000005];

int binSearch(int low, int high, int target);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    cin >> N;

    for (int i = 1; i <= N; i++)
    {
        cin >> A[i];
    }

    ans.push_back(A[1]);
    R[1] = 0;

    for (int i = 2; i <= N; i++)
    {
        if (A[i] > ans.back())
        {
            ans.push_back(A[i]);

            R[i] = ans.size() - 1;
        }

        else
        {
            int idx = binSearch(0, ans.size() - 1, A[i]);
            ans[idx] = A[i];
            R[i] = idx;
        }
    }

    cout << ans.size() << "\n";

    int idx = ans.size() - 1;
    for (int i = N; i >= 0; i--)
    {
        if (R[i] == idx)
        {
            idx--;

            route.push_back(A[i]);
        }
    }

    for (int i = route.size() - 1; i >= 0; i--)
        cout << route[i] << " ";

    return 0;
}

int binSearch(int low, int high, int target)
{
    while (low < high)
    {
        int mid = (low + high) / 2;

        if (ans[mid] < target)
        {
            low = mid + 1;
        }

        else
        {
            high = mid;
        }
    }

    return high;
}