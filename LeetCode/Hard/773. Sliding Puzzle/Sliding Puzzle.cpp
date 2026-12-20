class Solution {
private:
    vector<vector<int>> solved = {
        {1, 2, 3},
        {4, 5, 0}
    };
    struct boardState{
        int r;
        int c;
        int score;
        vector<vector<int>> board;
    };
    int dr[4] = {1, -1, 0, 0};
    int dc[4] = {0, 0, 1, -1};
    set<vector<vector<int>>> visited;

    void getStartPoint(int &r, int &c, vector<vector<int>> &board)
    {
        for(r = 0; r < 2; r++)
            for(c = 0; c < 3; c++)
                if(board[r][c] == 0 )
                    return;
    }

    int solvePuzzle(int r, int c, vector<vector<int>>& board)
    {
        int ans = INT_MAX;
        queue<boardState> q;

        visited.insert(board);
        q.push({r, c, 0, board});
        while(!q.empty())
        {
            boardState curState = q.front();
            q.pop();

            int curR = curState.r;
            int curC = curState.c;
            int curScore = curState.score;
            vector<vector<int>> curBoard = curState.board;

            if(curBoard == solved)
            {
                ans = curScore;
                break;
            }

            for(int i = 0; i < 4; i++)
            {
                int nextR = curR + dr[i];
                int nextC = curC + dc[i];

                if(nextR < 0 || 1 < nextR || nextC < 0 || 2 < nextC)
                    continue;
                
                swap(curBoard[curR][curC], curBoard[nextR][nextC]);

                if(visited.find(curBoard) == visited.end())
                {
                    visited.insert(curBoard);
                    q.push({nextR, nextC, curScore+1, curBoard});
                }

                swap(curBoard[curR][curC], curBoard[nextR][nextC]);
            }
        }

        return ((ans != INT_MAX) ? ans : -1);
    }

public:
    int slidingPuzzle(vector<vector<int>>& board) {
        int r, c;
        getStartPoint(r, c, board);

        return solvePuzzle(r, c, board);
    }
};