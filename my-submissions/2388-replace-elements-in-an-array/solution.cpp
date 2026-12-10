class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        int m = operations.size();
        unordered_map<int,int> pos;
        for(int i=0;i<n;i++){
            pos[nums[i]] = i;
        }
        for(int i=0;i<m;i++){
            int ind = pos[operations[i][0]];
            nums[ind] = operations[i][1];
            pos.erase(operations[i][0]);
            pos[operations[i][1]] = ind;
        }
        return nums;
    }
};
