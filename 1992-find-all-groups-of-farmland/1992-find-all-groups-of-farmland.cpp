class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();
        vector<vector<int>> result;

        for (int r1 = 0; r1 < m; ++r1) {
            for (int c1 = 0; c1 < n; ++c1) {
                // Check if (r1, c1) is the top-left corner of a farmland group
                if (land[r1][c1] == 1 &&
                    (r1 == 0 || land[r1 - 1][c1] == 0) &&
                    (c1 == 0 || land[r1][c1 - 1] == 0)) {
                    
                    int r2 = r1;
                    int c2 = c1;

                    // Expand downwards to find the bottom row
                    while (r2 + 1 < m && land[r2 + 1][c1] == 1) {
                        ++r2;
                    }

                    // Expand rightwards to find the rightmost column
                    while (c2 + 1 < n && land[r1][c2 + 1] == 1) {
                        ++c2;
                    }

                    result.push_back({r1, c1, r2, c2});
                }
            }
        }

        return result;
    }
};