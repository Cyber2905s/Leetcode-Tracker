class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefN(n + 1, 0), prefC(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefN[i + 1] = prefN[i] + nums[i];
            prefC[i + 1] = prefC[i] + cost[i];
        }

        // dp[l] = min cost to partition suffix nums[l..n-1]
        const long long INF = 4e18;
        vector<long long> dp(n + 1, INF);
        dp[n] = 0;

        for (int l = n - 1; l >= 0; l--) {
            // Starting a new subarray at l adds +k to the multiplier
            // for every element from l to n-1
            long long kPenalty = 1LL * k * (prefC[n] - prefC[l]);

            for (int r = l; r < n; r++) {
                long long subCost = prefN[r + 1] * (prefC[r + 1] - prefC[l]);
                dp[l] = min(dp[l], subCost + kPenalty + dp[r + 1]);
            }
        }

        return dp[0];
    }
};
