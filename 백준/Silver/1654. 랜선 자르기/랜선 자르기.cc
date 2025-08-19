#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <stack>
#include <queue>
using namespace std;

int K, N;
int maxVal = 0;
vector<int> lans;

int binSearch(void);
bool check(long long val);

int main()
{
    int ans = 0;

    cin >> K >> N;

    for (int i = 0; i < K; i++)
    {
        int tmp;
        cin >> tmp;
        lans.push_back(tmp);

        if (maxVal < tmp)
            maxVal = tmp;
    }

    ans = binSearch();

    cout << ans;

    return 0;
}

int binSearch(void)
{
    long long first = 1;
    long long last = maxVal;
    long long mid, tmpAns;

    while (first <= last)
    {
        mid = (first + last) / 2;

        if (check(mid))
        {
            first = mid + 1;
            tmpAns = mid;
        }

        else last = mid - 1;
    }

    return tmpAns;
}

bool check(long long val)
{
    int tmpN = 0;

    for (int i = 0; i < lans.size(); i++)
        tmpN += lans[i] / val;

    if (tmpN >= N) return true;

    return false;
}