class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 3) return n;

        // left[i]: length of longest arithmetic subarray ending at i
        vector<int> left(n, 2);
        left[0] = 1;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // right[i]: length of longest arithmetic subarray starting at i
        vector<int> right(n, 2);
        right[n - 1] = 1;
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 3;
        for (int i = 0; i < n; ++i) {
            // Case 1: Extend an existing arithmetic subarray by replacing an adjacent element
            if (i < n - 1) ans = max(ans, left[i] + 1);
            if (i > 0) ans = max(ans, right[i] + 1);

            // Case 2: Replace nums[i] to merge the left and right sides
            if (i > 0 && i < n - 1 && (nums[i + 1] - nums[i - 1]) % 2 == 0) {
                int d = (nums[i + 1] - nums[i - 1]) / 2;

                int leftLen = 1;
                if (i - 2 >= 0 && nums[i - 1] - nums[i - 2] == d) {
                    leftLen = left[i - 1];
                }

                int rightLen = 1;
                if (i + 2 < n && nums[i + 2] - nums[i + 1] == d) {
                    rightLen = right[i + 1];
                }

                ans = max(ans, leftLen + 1 + rightLen);
            }
        }

        return ans;
    }
};