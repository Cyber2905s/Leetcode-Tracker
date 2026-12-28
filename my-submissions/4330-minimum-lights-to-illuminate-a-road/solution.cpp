class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // 1. Mark all intervals already illuminated by existing bulbs
        for (int i = 0; i < n; i++) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        // 2. Compute prefix sum to know which positions are lit
        vector<bool> lit(n, false);
        int curr = 0;
        for (int i = 0; i < n; i++) {
            curr += diff[i];
            if (curr > 0) {
                lit[i] = true;
            }
        }

        // 3. Greedily cover remaining unlit positions
        int added = 0;
        for (int i = 0; i < n; ) {
            if (!lit[i]) {
                // Place a bulb at min(n - 1, i + 1), covering [i, i + 1, i + 2]
                added++;
                i += 3;
            } else {
                i++;
            }
        }

        return added;
    }
};
