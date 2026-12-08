class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long pre = 0;
        long long mini = 1e9;
        int mInd = -1;
        long long tsum = 0;
        for(int i=0;i<n;i++){
            tsum+=nums[i];
        }
        for(int i=0;i<n;i++){
            pre+=nums[i];
            long long sum = tsum-pre;
            long long diff;
            long long right = (n-(i+1)==0)? 0:(sum/(n-(i+1))); 
            diff = abs((pre/(i+1))-right);
            if(diff<mini){
                mini = diff;
                mInd = i;
            }
        }
        return mInd;
    }
};
