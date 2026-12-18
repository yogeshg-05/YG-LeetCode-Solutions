class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefNums(n + 1, 0), prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        // dp[i]: minimum cost to partition the first i elements
        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long subCost = prefNums[i] * (prefCost[i] - prefCost[j])
                                  + (long long)k * (prefCost[n] - prefCost[j]);
                dp[i] = min(dp[i], dp[j] + subCost);
            }
        }

        return dp[n];
    }
};