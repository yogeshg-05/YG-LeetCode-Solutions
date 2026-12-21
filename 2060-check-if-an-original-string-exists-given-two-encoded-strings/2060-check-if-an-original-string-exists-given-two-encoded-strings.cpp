class Solution {
    bool visited[41][41][2000];
    int n1, n2;

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        // Base case: reached the end of both strings
        if (i == n1 && j == n2) {
            return diff == 0;
        }

        // If this state was already explored and failed, skip it
        if (visited[i][j][diff + 1000]) {
            return false;
        }
        visited[i][j][diff + 1000] = true;

        // Case 1: Both strings are aligned and pointing to matching letters
        if (diff == 0 && i < n1 && j < n2 && !isdigit(s1[i]) && !isdigit(s2[j])) {
            if (s1[i] == s2[j] && dfs(s1, s2, i + 1, j + 1, 0)) {
                return true;
            }
        }

        // Case 2: s1 is behind or aligned (diff <= 0), advance s1
        if (diff <= 0 && i < n1) {
            if (isdigit(s1[i])) {
                int val = 0;
                for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (dfs(s1, s2, k + 1, j, diff + val)) {
                        return true;
                    }
                }
            } else if (diff < 0) {
                // Match s1[i] against a wildcard character from s2
                if (dfs(s1, s2, i + 1, j, diff + 1)) {
                    return true;
                }
            }
        }

        // Case 3: s2 is behind or aligned (diff >= 0), advance s2
        if (diff >= 0 && j < n2) {
            if (isdigit(s2[j])) {
                int val = 0;
                for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (dfs(s1, s2, i, k + 1, diff - val)) {
                        return true;
                    }
                }
            } else if (diff > 0) {
                // Match s2[j] against a wildcard character from s1
                if (dfs(s1, s2, i, j + 1, diff - 1)) {
                    return true;
                }
            }
        }

        return false;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        n1 = s1.size();
        n2 = s2.size();
        memset(visited, false, sizeof(visited));
        return dfs(s1, s2, 0, 0, 0);
    }
};