class Solution {
private:
    int dr[4] = {1, 0, -1, 0};
    int dc[4] = {0, 1, 0, -1};

public:
    int minimumObstacles(vector<vector<int>>& grid) {
        int ans = INT_MAX;
        int row = grid.size();
        int col = grid[0].size();
        vector<vector<bool>> visited(row, vector<bool>(col, false));
        priority_queue<tuple<int,int,int>> pq;  // {cntRemoved, curRow, curCol}

        pq.push({0, 0, 0});
        visited[0][0] = true;
        while(!pq.empty())
        {
            int cntRemoved, curRow, curCol;
            tie(cntRemoved, curRow, curCol) = pq.top();
            pq.pop();

            cntRemoved *= (cntRemoved > 0) ? 1 : -1;

            if(curRow == row - 1 && curCol == col - 1)
            {
                ans = cntRemoved;

                break;
            }

            for(int dir = 0; dir < 4; dir++)
            {
                int nextRow = curRow + dr[dir];
                int nextCol = curCol + dc[dir];

                if(nextRow < 0 || row <= nextRow || nextCol < 0 || col <= nextCol)
                    continue;

                if(visited[nextRow][nextCol])
                    continue;

                bool isObstacle = grid[nextRow][nextCol];

                if(isObstacle) pq.push({-(cntRemoved+1), nextRow, nextCol});
                else pq.push({cntRemoved, nextRow, nextCol});

                visited[nextRow][nextCol] = true;
                
            }
        }

        return ans;
    }
};