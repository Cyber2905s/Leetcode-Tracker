class Solution {
public:
    long long appealSum(string s) {
        int n = s.size();
        vector<int> lastPos(26, -1); // Last seen index for each letter 'a'..'z'
        long long total = 0;

        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            long long leftChoices = i - lastPos[c];
            long long rightChoices = n - i;

            total += leftChoices * rightChoices;
            lastPos[c] = i;
        }

        return total;
    }
};
