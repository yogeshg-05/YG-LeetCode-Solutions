class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {0};
        for (char c : s) {
            freq[c - 'a']++;
        }

        // Sort frequencies in descending order
        sort(freq, freq + 26, greater<int>());

        // Sum all frequencies beyond the top k characters
        int deletions = 0;
        for (int i = k; i < 26; ++i) {
            deletions += freq[i];
        }

        return deletions;
    }
};