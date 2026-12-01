class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        // Use long long to avoid overflow when computing LCMs
        long long la = a, lb = b, lc = c;
        long long ab = (la / gcd(la, lb)) * lb;
        long long bc = (lb / gcd(lb, lc)) * lc;
        long long ac = (la / gcd(la, lc)) * lc;
        long long abc = (ab / gcd(ab, lc)) * lc;
        
        long long low = 1, high = 2000000000LL; // 2 * 10^9
        
        while (low < high) {
            long long mid = low + (high - low) / 2;
            
            // Count numbers in [1, mid] divisible by a, b, or c
            long long count = (mid / la) + (mid / lb) + (mid / lc)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
            
            if (count < n) {
                low = mid + 1;
            } else {
                high = mid; // mid might be the answer, keep searching left for the smallest
            }
        }
        
        return (int)low;
    }
};
