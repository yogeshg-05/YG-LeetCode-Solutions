class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};
        for (int c = 0; c < 128; ++c) {
            can[c][c] = true;
        }
        for (const auto& mp : mappings) {
            can[(unsigned char)mp[0]][(unsigned char)mp[1]] = true;
        }

        int n = s.size();
        int m = sub.size();
        for (int i = 0; i <= n - m; ++i) {
            bool ok = true;
            for (int j = 0; j < m; ++j) {
                if (!can[(unsigned char)sub[j]][(unsigned char)s[i + j]]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return true;
        }

        return false;
    }
};