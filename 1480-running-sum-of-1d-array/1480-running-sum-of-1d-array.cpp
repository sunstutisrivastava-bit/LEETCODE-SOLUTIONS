class Solution {
public:
    std::vector<int> runningSum(std::vector<int>& nums) {
        int i,s=0,l=nums.size();
        for(i=0;i<l;i++){
            s=s+nums[i];
            nums[i]=s;
        }
        return nums;
    }
};