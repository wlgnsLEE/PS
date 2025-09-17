#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

vector<int> v;
int target;
int cnt = 0;
int n;
int startPoint = 0;
int endPoint;

int main()
{
    cin >> n;

    endPoint = n - 1;

    for (int i = 0; i < n; i++)
    {
        int a;
        cin >> a;

        v.push_back(a);
    }

    cin >> target;

    sort(v.begin(), v.end());

    while (startPoint < endPoint)
    {
        int sum_ij = v[startPoint] + v[endPoint];

        if (sum_ij == target)
        {
            cnt++;
            startPoint++;
            endPoint = n - 1;
        }

        else if (sum_ij > target)
        {
            endPoint--;
        }

        else
            startPoint++;
    }

    cout << cnt;

    return 0;
}
