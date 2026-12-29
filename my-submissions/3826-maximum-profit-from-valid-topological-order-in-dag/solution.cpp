class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // prereq[v] stores a bitmask of all nodes u such that u -> v
        vector<int> prereq(n, 0);
        for (const auto& e : edges) {
            int u = e[0], v = e[1];
            prereq[v] |= (1 << u);
        }

        int totalMasks = 1 << n;
        // dp[mask] = max profit from processing the subset 'mask' in valid order
        // Note: max possible profit is ~ (22 * 23 / 2) * 1e5 = 2.53e7, fits in int
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; mask++) {
            if (dp[mask] == -1) continue;

            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; v++) {
                // If v is not yet processed and all its prerequisites are done
                if (!(mask & (1 << v)) && (mask & prereq[v]) == prereq[v]) {
                    int nextMask = mask | (1 << v);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + pos * score[v]);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};
