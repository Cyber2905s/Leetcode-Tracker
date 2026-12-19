class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
       int i = 0; // pointer in s
        int n = s.size();

        for (const string& w : words) {
            for (char c : w) {
                if (i == n || s[i] != c) return false;
                i++;
            }
            // Only return true right after finishing a complete word
            if (i == n) return true;
        }
        return false; 
    }
};
