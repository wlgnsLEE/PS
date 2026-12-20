class Solution {
private:
    int dr[5] = {0, 0, 0, 1, -1};
    int dc[5] = {0, 1, -1, 0, 0};
    
public:
    int minCost(vector<vector<int>>& grid) {
        int row = grid.size();
        int col = grid[0].size();
        vector<vector<int>> costs(row, vector<int>(col, INT_MAX));
        priority_queue<tuple<int,int,int>> pq;  // {cost, curRow, curCost}

        pq.push({0, 0, 0});
        costs[0][0] = 0;
        while(!pq.empty())
        {
            int cost, curRow, curCol;
            tie(cost, curRow, curCol) = pq.top();
            pq.pop();
            cost *= -1;

            if(cost > costs[curRow][curCol] && !(curRow == 0 && curCol == 0)) continue;

            for(int dir = 1; dir <=4; dir++)
            {
                int nextRow = curRow + dr[dir];
                int nextCol = curCol + dc[dir];
                int cell = grid[curRow][curCol];

                if(nextRow < 0 || row <= nextRow || nextCol < 0 || col <= nextCol)
                    continue;
                
                if(dir == cell) 
                {
                    if(cost == costs[nextRow][nextCol]) continue;

                    pq.push({-cost, nextRow, nextCol});
                    costs[nextRow][nextCol] = min(costs[nextRow][nextCol], cost);
                }

                else
                {
                    if(cost + 1 == costs[nextRow][nextCol]) continue;

                    pq.push({-(cost + 1), nextRow, nextCol});
                    costs[nextRow][nextCol] = min(costs[nextRow][nextCol], cost + 1);
                }
            }
        }

        return costs[row-1][col-1];
    }
};