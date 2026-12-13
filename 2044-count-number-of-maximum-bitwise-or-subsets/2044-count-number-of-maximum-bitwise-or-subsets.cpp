
class Solution {
public:
    int ans = 0;

    void solve(vector<int>& nums, int i, int curr, int maxi) {

        if(i == nums.size()) {
            if(curr == maxi) {
                ans++;
            }
            return;
        }

        // Include current element
        solve(nums, i + 1, curr | nums[i], maxi);

        // Exclude current element
        solve(nums, i + 1, curr, maxi);
    }

    int countMaxOrSubsets(vector<int>& nums) {

        int maxi = 0;

        for(int x : nums) {
            maxi |= x;
        }

        solve(nums, 0, 0, maxi);

        return ans;
    }
};
