
class Solution {
public:
    vector<int> pivotArray(vector<int>& nums, int pivot) {
        vector<int> small, equal, greater;

        for(int i = 0; i < nums.size(); i++) {
            if(nums[i] < pivot) {
                small.push_back(nums[i]);
            }
            else if(nums[i] == pivot) {
                equal.push_back(nums[i]);
            }
            else {
                greater.push_back(nums[i]);
            }
        }

        int k = 0;

        for(int i = 0; i < small.size(); i++) {
            nums[k++] = small[i];
        }

        for(int i = 0; i < equal.size(); i++) {
            nums[k++] = equal[i];
        }

        for(int i = 0; i < greater.size(); i++) {
            nums[k++] = greater[i];
        }

        return nums;
    }
};

