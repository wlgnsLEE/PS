class Solution {
private: 
    bool check_row[9][10];
    bool check_col[9][10];
    bool check_square[9][10];
    vector<pair<int, int>> blank;

    bool fill_board(int n, vector<vector<char>>& board)
    {
        if (n == blank.size())
        {
            return true;
        }

        int cur_r = blank[n].first;
        int cur_c = blank[n].second;

        for (int i = 1; i <= 9; i++)
        {
            if (!check_row[cur_r][i] && !check_col[cur_c][i] && !check_square[(cur_r / 3) * 3 + (cur_c / 3)][i])
            {
                board[cur_r][cur_c] = i + '0';
                check_row[cur_r][i] = true;
                check_col[cur_c][i] = true;
                check_square[(cur_r / 3) * 3 + (cur_c / 3)][i] = true;

                if(fill_board(n + 1, board)) return true;
                else
                {
                    check_row[cur_r][i] = false;
                    check_col[cur_c][i] = false;
                    check_square[(cur_r / 3) * 3 + (cur_c / 3)][i] = false;
                }
            }
        }
        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        for (int r = 0; r < 9; r++)
        {
            for (int c = 0; c < 9; c++)
            {
                int cur_num = board[r][c]-'0';

                if (cur_num <= 0 || 9 < cur_num)
                {
                    blank.push_back({r, c});

                    continue;
                }

                check_row[r][cur_num] = true;
                check_col[c][cur_num] = true;
                check_square[(r / 3) * 3 + (c / 3)][cur_num] = true;
            }
        }
        fill_board(0, board);
    }
};