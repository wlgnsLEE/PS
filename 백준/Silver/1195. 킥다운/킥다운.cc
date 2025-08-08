#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <stack>
#include <map>
#include <set>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int ans1 = 0, ans2 = 0;
    int size1, size2, size_max, size_min;
    string str1, str2, str_max, str_min;

    cin >> str1 >> str2;

    size1 = str1.size();
    size2 = str2.size();

    if (size1 >= size2)
    {
        size_max = size1;
        size_min = size2;

        str_max = str1;
        str_min = str2;
    }

    else
    {
        size_max = size2;
        size_min = size1;

        str_max = str2;
        str_min = str1;
    }

    ans1 = size_max + size_min;

    for (int i = 0; i < size_max && ans1 > size_max; i++)
    {
        bool flag = true;
        int lapped = 0;

        for (int j = 0; j < size_min && i >= j; j++)
        {
            if ((str_max[i - j] - '0') + (str_min[size_min - (j + 1)] - '0') == 4)
            {
                flag = false;

                break;
            }

            lapped = j + 1;
        }

        if (flag)
        {
            ans1 = size_max + (size_min - lapped);
        }
    }

    ans2 = size_max + size_min;

    reverse(str_min.begin(), str_min.end());
    reverse(str_max.begin(), str_max.end());

    for (int i = 0; i < size_max && ans2 > size_max; i++)
    {
        bool flag = true;
        int lapped = 0;

        for (int j = 0; j < size_min && i >= j; j++)
        {
            if ((str_max[i - j] - '0') + (str_min[size_min - (j + 1)] - '0') == 4)
            {
                flag = false;

                break;
            }

            lapped = j + 1;
        }

        if (flag)
        {
            ans2 = size_max + (size_min - lapped);
        }
    }

    cout << min(ans1, ans2);

    return 0;
}