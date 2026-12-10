class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        sort(nums.begin(),nums.end());
        int mDiff = 1e9;
        int ans;
        for(int i=0;i<nums.size()-2;i++){
            int l = i+1;
            int r = nums.size()-1;
            while(l<r){
                int sum = nums[i]+nums[l]+nums[r];
                if(sum>target){
                    r--;
                    if(abs(sum-target)<mDiff){
                        ans = sum;
                        mDiff = abs(sum-target);
                    }
                }
                else if(sum<target){
                    l++;
                    if(abs(sum-target)<mDiff){
                        ans = sum;
                        mDiff = abs(sum-target);
                    }
                }
                else{
                    return sum;
                }
            }
        }
        return ans;
    }
};
