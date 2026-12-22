class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> cnt(26,0);
        int count = 0;
        for(char c: s){
            if(cnt[c-'a']==0) count++;
            cnt[c-'a']++;
        }
        if(count<=k) return 0;
        sort(cnt.begin(), cnt.end());
        int needToRemove = count - k;
        int deletions = 0;
        for (int num : cnt) {
            if (num > 0 && needToRemove > 0) {
                deletions += num;
                needToRemove--;
            }
        }
        return deletions;
    }
};
