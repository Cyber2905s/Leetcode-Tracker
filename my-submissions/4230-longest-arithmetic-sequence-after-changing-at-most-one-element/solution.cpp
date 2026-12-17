class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 1), right(n, 1);

        // 1. Longest arithmetic subarray ending at i
        left[1] = 2;
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        // 2. Longest arithmetic subarray starting at i
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        // 3. Test replacing each index i
        int ans = 2;
        for (int i = 0; i < n; i++) {
            // Option A: Extend left or right chain by 1
            if (i > 0) ans = max(ans, left[i - 1] + 1);
            if (i + 1 < n) ans = max(ans, right[i + 1] + 1);

            // Option B: Bridge nums[i - 1] and nums[i + 1] using nums[i]
            if (i > 0 && i + 1 < n && (nums[i + 1] - nums[i - 1]) % 2 == 0) {
                int d = (nums[i + 1] - nums[i - 1]) / 2;

                bool matchLeft = (i >= 2 && nums[i - 1] - nums[i - 2] == d);
                bool matchRight = (i + 2 < n && nums[i + 2] - nums[i + 1] == d);

                if (matchLeft && matchRight) {
                    ans = max(ans, left[i - 1] + 1 + right[i + 1]);
                } else if (matchLeft) {
                    ans = max(ans, left[i - 1] + 2);
                } else if (matchRight) {
                    ans = max(ans, right[i + 1] + 2);
                } else {
                    ans = max(ans, 3);
                }
            }
        }

        return ans;
    }
};
