class Solution {
public:
    int count(vector<vector<int>> dp) {
        int m = dp.size();
        int n = dp[0].size();
        int ans = 0;

        for (int r = m - 2; r >= 0; --r) {
            for (int c = 1; c < n - 1; ++c) {
                if (dp[r][c] == 1) {
                    dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                    ans += dp[r][c] - 1;
                }
            }
        }
        return ans;
    }

    int countPyramids(vector<vector<int>>& grid) {
        int total = count(grid);
        reverse(grid.begin(), grid.end());
        total += count(grid);
        return total;
    }
};