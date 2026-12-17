class Solution {
public:
    int minimumPushes(string word) {
        map<char, int> charCounts;

        for(char c : word) charCounts[c]++;

        int pushes = 0;
        int usedChars = 0;
        multimap<int, char, greater<int>> tmp;

        for(pair<char, int> e : charCounts)
        {
            char c = e.first;
            int count = e.second;

            tmp.insert({count, c});
        }

        for(pair<int, char> e : tmp)
        {
            int count = e.first;

            pushes += count * ((usedChars / 8)+ 1);

            usedChars++;
        }

        return pushes;
    }
};