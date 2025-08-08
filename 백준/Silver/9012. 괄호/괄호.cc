#include <iostream>
#include <vector>
using namespace std;

string func(string bracket);

int main()
{
	int N;
	cin >> N;

	for (int i = 0; i < N; i++) { string tmp; cin >> tmp; cout << func(tmp) << '\n'; }

	return 0;
}

string func(string bracket)
{
	if (bracket[0] == ')') return "NO";

	for (int i = 1; i < bracket.length(); i++)
	{
		if (bracket[i] == ')')
		{
			int flag = 1;
			for (int j = i-1; j >= 0; j--)
			{
				if (bracket[j] == '(') { bracket[j] = '0'; bracket[i] = '0'; flag = 0; break; }
			}
			if (flag) return "NO";
		}
	}

	for (int k = 0; k < bracket.length(); k++)
		if (bracket[k] != '0') return "NO";

	return "YES";
}