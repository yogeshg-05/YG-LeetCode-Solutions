class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);
        long long total = 0;
        long long cur = 0;

        for (int i = 0; i < s.size(); ++i) {
            int c = s[i] - 'a';
            cur += i - last[c];
            last[c] = i;
            total += cur;
        }

        return total;
    }
};