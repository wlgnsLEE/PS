class Solution {
private:
    vector<vector<int>> diagonals;

    void fillDiagonal(vector<vector<int>>& diagonals, vector<vector<int>>& mat, int n, int m)
    {
        int col = -(n-1);

        while(col < m)
        {
            vector<int> v;
            int cur_col = col;
            int cur_row = 0;

            for(int i = 0; i < n; i++)
            {
                if(0 <= cur_col && cur_col < m)
                {
                    v.push_back(mat[cur_row][cur_col]);
                }

                cur_row++;
                cur_col++;
            }

            col++;

            diagonals.push_back(v);
        }
    }

    void sort_diagonals(vector<vector<int>>& diagonals)
    {
        for(vector<int>& diagonal : diagonals)
        {
            sort(diagonal.begin(), diagonal.end());
        }
    }

    vector<vector<int>> rearrange_matrix(vector<vector<int>>& diagonals, int n,int m)
    {
        vector<vector<int>> matrix(n, vector<int>(m, 0));

        int col = -(n-1);
        int diag_idx = 0;

        while(col < m)
        {
            int elem_idx = 0;
            int cur_col = col;
            int cur_row = 0;

            for(int i = 0; i < n; i++)
            {
                if(0 <= cur_col && cur_col < m)
                {
                    matrix[cur_row][cur_col] = diagonals[diag_idx][elem_idx];
                    elem_idx++;
                }

                cur_row++;
                cur_col++;
            }

            diag_idx++;
            col++;
        }

        return matrix;
    }

public:
    vector<vector<int>> diagonalSort(vector<vector<int>>& mat) {
        int n = mat.size();
        int m = mat[0].size();

        fillDiagonal(diagonals, mat, n, m);
        sort_diagonals(diagonals);

        return rearrange_matrix(diagonals, n, m);
    }
};