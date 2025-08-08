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
#define MAX (200'000 + 1)
#define MAX_LEVEL (int)floor(log2(MAX))

vector<string> tokenizer(string str)
{
    vector<string> ret;
    string tmp;

    for (auto c : str)
    {
        if (c == ' ')
        {
            ret.push_back(tmp);
            tmp = "";
        }

        tmp += c;
    }

    return ret;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int N;
    string str;

    cin >> N;
    cin.ignore();
    while (N-- && getline(cin, str))
    {
        vector<string> tokens = tokenizer(str + " ");

        if (tokens[0] == "Simon" && tokens[1] == " says")
        {
            for (int i = 2; i < tokens.size(); i++)
                cout << tokens[i];
            cout << endl;
        }
    }

    return 0;
}
