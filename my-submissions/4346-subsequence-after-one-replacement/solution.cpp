class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;
        if (n == 1) return true; // Any single char in s can match t[0]

        // 1. pref[i] = earliest index in t where s[0..i] finishes matching (-1 if impossible)
        vector<int> pref(n, -1);
        int j = 0;
        for (int i = 0; i < n && j < m; j++) {
            if (s[i] == t[j]) {
                pref[i] = j;
                i++;
            }
        }

        // Already a subsequence without any replacement
        if (pref[n - 1] != -1) return true;

        // 2. suff[i] = latest index in t where s[i..n-1] starts matching (-1 if impossible)
        vector<int> suff(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0 && j >= 0; j--) {
            if (s[i] == t[j]) {
                suff[i] = j;
                i--;
            }
        }

        // 3. Test replacing each character s[i] as a wildcard
        // Edge case: replace s[0] -> need s[1..n-1] to start at index >= 1 in t
        if (suff[1] >= 1) return true;

        // Edge case: replace s[n-1] -> need s[0..n-2] to finish at index <= m - 2 in t
        if (pref[n - 2] != -1 && pref[n - 2] <= m - 2) return true;

        // Middle characters: need at least one spare character between pref[i-1] and suff[i+1]
        for (int i = 1; i < n - 1; i++) {
            if (pref[i - 1] != -1 && suff[i + 1] != -1 && pref[i - 1] + 1 < suff[i + 1]) {
                return true;
            }
        }

        return false;
    }
};
