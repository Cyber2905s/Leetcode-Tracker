class Solution {
public:
    int count(vector<vector<int>> dp) {
        int m = dp.size();
        int n = dp[0].size();
        int total = 0;

        // Scan bottom-up so row r+1 is already computed
        for (int r = m - 2; r >= 0; r--) {
            for (int c = 1; c < n - 1; c++) {
                if (dp[r][c] == 1) {
                    dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                    total += dp[r][c] - 1;
                }
            }
        }
        return total;
    }

    int countPyramids(vector<vector<int>>& grid) {
        // 1. Count upright pyramids
        int ans = count(grid);

        // 2. Flip grid upside down and count inverse pyramids
        reverse(grid.begin(), grid.end());
        ans += count(grid);

        return ans;
    }
};

