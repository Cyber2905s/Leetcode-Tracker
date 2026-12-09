class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = s.size();
        int m = sub.size();
        bool canMap[128][128] = {false};
        for (int c = 0; c < 128; c++) {
            canMap[c][c] = true;
        }
        for (const auto& m : mappings) {
            canMap[m[0]][m[1]] = true;
        }
        for (int i = 0; i <= n - m; i++) {
            bool ok = true;
            for (int j = 0; j < m; j++) {
                if (!canMap[sub[j]][s[i + j]]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return true;
        }
        
        return false;
    }
};
