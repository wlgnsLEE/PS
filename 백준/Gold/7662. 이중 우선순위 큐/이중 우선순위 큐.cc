#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>
#include <map>
#include <set>
using namespace std;

map<int, int> q;
map<int, int>::iterator iter;
int tc, k, n;
char cmd;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> tc;

    while (tc--)
    {
        cin >> k;

        while (k--)
        {
            cin >> cmd >> n;

            if (cmd == 'I')
            {
                q[n]++;
            }

            else if (!q.empty())
            {
                if (n == -1)
                {
                    iter = q.begin();

                    if (iter->second > 1)
                        iter->second--;

                    else
                        q.erase(iter->first);
                }

                else
                {
                    if (q.rbegin()->second > 1)
                        q.rbegin()->second--;

                    else
                        q.erase(q.rbegin()->first);
                }
            }
        }

        if (q.empty())
            cout << "EMPTY" << '\n';

        else
            cout << q.rbegin()->first << " " << q.begin()->first << '\n';

        q.clear();
    }

    return 0;
}