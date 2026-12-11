class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) return false;

        // pref[i] = earliest index in t where s[i] can be matched (m if impossible)
        vector<int> pref(n, m);
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j < m) {
                pref[i] = j;
                ++j;
            } else {
                break;
            }
        }

        // suff[i] = latest index in t where s[i] can be matched (-1 if impossible)
        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                --j;
            }
            if (j >= 0) {
                suff[i] = j;
                --j;
            } else {
                break;
            }
        }

        // Try replacing s[i] with a wildcard
        for (int i = 0; i < n; ++i) {
            int L = (i == 0) ? -1 : pref[i - 1];
            int R = (i == n - 1) ? m : suff[i + 1];
            if (L + 1 < R) {
                return true;
            }
        }

        return false;
    }
};