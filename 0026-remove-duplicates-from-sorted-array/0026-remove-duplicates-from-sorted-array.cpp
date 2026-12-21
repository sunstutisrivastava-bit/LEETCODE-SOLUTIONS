class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int i,j=0,k=1;
        for(i=1;i<nums.size();i++){
            if(nums[j]!=nums[i]){
                nums[k]=nums[i];
                k++;
            }
            j++;
        }
        return k;
    }
};