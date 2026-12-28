class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        
        // Step 1: Record intervals of existing working bulbs
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left] += 1;
                diff[right + 1] -= 1;
            }
        }
        
        // Step 2: Sweep line with greedy placement
        int active = 0;
        int added = 0;
        int coveredUntil = -1; // Furthest index covered by an added bulb
        
        for (int i = 0; i < n; ++i) {
            active += diff[i];
            
            // If position i is neither lit by an existing bulb nor an added one
            if (active == 0 && i > coveredUntil) {
                added++;
                coveredUntil = i + 2; // Place bulb at i + 1, covering [i, i + 2]
            }
        }
        
        return added;
    }
};