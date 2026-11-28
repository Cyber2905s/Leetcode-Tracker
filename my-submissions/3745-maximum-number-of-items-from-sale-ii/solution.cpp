class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
       int n = items.size();
        
        // Step 1: Count frequency of each factor (1 <= factor_i <= n)
        vector<int> freq(n + 1, 0);
        long long min_price = 2e18;
        for (int i = 0; i < n; i++) {
            freq[items[i][0]]++;
            min_price = min(min_price, (long long)items[i][1]);
        }
        
        // Step 2: For each factor f, count how many j != i have f | factor_j
        vector<int> mult_count(n + 1, 0);
        for (int f = 1; f <= n; f++) {
            if (freq[f] == 0) continue;
            for (int mult = f; mult <= n; mult += f) {
                mult_count[f] += freq[mult];
            }
            mult_count[f] -= 1; // Exclude self (j != i)
        }
        
        // Step 3: Collect (price, available_bonus_copies) for each item
        vector<pair<long long, long long>> bonus_groups;
        bonus_groups.reserve(n);
        for (int i = 0; i < n; i++) {
            int c = mult_count[items[i][0]];
            if (c > 0) {
                bonus_groups.push_back({items[i][1], c});
            }
        }
        
        // Sort bonus groups by price ascending
        sort(bonus_groups.begin(), bonus_groups.end());
        
        // Step 4: Sweep m = number of bonus copies bought (2 copies each)
        // Baseline (m = 0): buy only Single Packages at min_price
        long long rem_budget = budget;
        long long bonus_taken = 0;
        long long ans = rem_budget / min_price;
        
        for (auto& [price, cap] : bonus_groups) {
            if (rem_budget < price) break;
            
            // How many bonus copies of this item can we afford?
            long long take = min(cap, rem_budget / price);
            if (take <= 0) break;
            
            // Note: Since price >= min_price, taking more bonus copies at `price`
            // is always >= or can be evaluated directly at the boundary `take`.
            // Checking `take` (and `take - 1` if needed) covers the exact optimum
            // because `2 * k + (rem - k * price) / min_price` is piecewise linear in `k`.
            
            // Check intermediate step `take - 1` (handles floor boundary effects)
            if (take > 1) {
                long long b1 = bonus_taken + (take - 1);
                long long r1 = rem_budget - (take - 1) * price;
                ans = max(ans, 2 * b1 + r1 / min_price);
            }
            
            bonus_taken += take;
            rem_budget -= take * price;
            ans = max(ans, 2 * bonus_taken + rem_budget / min_price);
        }
        
        return ans; 
    }
};
