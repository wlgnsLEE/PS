#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <stack>
#include <map>
#include <set>
using namespace std;

void sepStr(string tmp);

deque<int> dq;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int TC;
    cin >> TC;

    for (int i = 1; i <= TC; i++)
    {
        string p, arr;
        bool flag = true;
        bool flagR = true;
        int cntP = 0;
        int n;
        cin >> p;
        cin >> n;
        cin >> arr;

        cntP = p.size();

        sepStr(arr);

        for (int j = 0; j < cntP; j++)
        {
            if (p[j] == 'R' && p[j + 1] == 'R')
            {
                j++;

                continue;
            }

            if (p[j] == 'R' && p[j + 1] != 'R')
            {
                if (flagR)
                    flagR = false;

                else
                    flagR = true;

                continue;
            }

            if (p[j] == 'D' && n > 0)
            {
                if (flagR)
                {
                    dq.pop_front();

                    n--;

                    continue;
                }

                else
                {
                    dq.pop_back();

                    n--;

                    continue;
                }
            }

            if (p[j] == 'D' && n <= 0)
            {
                cout << "error" << '\n';

                flag = false;

                dq.clear();

                break;
            }
        }

        if (flag && flagR)
        {
            cout << '[';

            if (n > 0)
            {
                for (int k = 0; k < n - 1; k++)
                    cout << dq[k] << ',';

                cout << dq[n - 1];
            }

            cout << ']' << '\n';

            dq.clear();

            continue;
        }

        else if (flag && !flagR)
        {
            cout << '[';

            if (n > 0)
            {
                for (int k = n - 1; k > 0; k--)
                    cout << dq[k] << ',';

                cout << dq[0];
            }

            cout << ']' << '\n';

            dq.clear();

            continue;
        }
    }

    return 0;
}

void sepStr(string tmp)
{
    int elem = 0;
    int len = tmp.size();

    for (int i = 1; i < len - 1; i++)
    {
        elem = 0;

        while ('0' <= tmp[i] && tmp[i] <= '9')
        {
            elem *= 10;

            elem += (tmp[i] - '0');

            i++;
        }

        dq.push_back(elem);
    }
}