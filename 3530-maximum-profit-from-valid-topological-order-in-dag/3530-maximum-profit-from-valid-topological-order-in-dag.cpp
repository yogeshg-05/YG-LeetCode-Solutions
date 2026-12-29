class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> need(n, 0);
        for (const auto& e : edges) {
            need[e[1]] |= (1 << e[0]);
        }

        int totalMasks = 1 << n;
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == -1) continue;

            int pos = __builtin_popcount(mask) + 1;
            for (int i = 0; i < n; ++i) {
                if (!(mask & (1 << i)) && (mask & need[i]) == need[i]) {
                    int nextMask = mask | (1 << i);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[i] * pos);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};