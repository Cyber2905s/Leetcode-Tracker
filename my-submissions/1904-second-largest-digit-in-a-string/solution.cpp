class Solution {
public:
    int secondHighest(string s) {
        int l = -1;
        int ans = -1;
        int n = s.size();
        for(char c: s){
            if(!isdigit(c)) continue;
            int d = c-'0';
            if(d>l){
                ans = l;
                l = d;
            }
            else if(d<l && d>ans){
                ans = d;
            }
        }
        return ans;
    }
};
