
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        if (n <= 2) return n;

        vector<int> L(n, 1), R(n, 1);
        vector<long long> dl(n), dr(n);

        // Longest arithmetic subarray ending at i
        for (int i = 1; i < n; i++) {
            dl[i] = (long long)nums[i] - nums[i - 1];

            if (i >= 2 &&
                dl[i] == dl[i - 1]) {
                L[i] = L[i - 1] + 1;
            } else {
                L[i] = 2;
            }
        }

        // Longest arithmetic subarray starting at i
        for (int i = n - 2; i >= 0; i--) {
            dr[i] = (long long)nums[i + 1] - nums[i];

            if (i + 2 < n &&
                dr[i] == dr[i + 1]) {
                R[i] = R[i + 1] + 1;
            } else {
                R[i] = 2;
            }
        }

        int ans = 2;

        for (int i = 0; i < n; i++) {
            ans = max(ans, L[i]);
            ans = max(ans, R[i]);

            // Change current element and extend left
            if (i > 0) {
                ans = max(ans, L[i - 1] + 1);
            }

            // Change current element and extend right
            if (i < n - 1) {
                ans = max(ans, R[i + 1] + 1);
            }

            // Change current element and connect both sides
            if (i > 0 && i < n - 1) {
                long long diff =
                    (long long)nums[i + 1] - nums[i - 1];

                if (diff % 2 == 0) {
                    diff /= 2;

                    int left = 1;
                    int right = 1;

                    if (i >= 2 && dl[i - 1] == diff) {
                        left = L[i - 1];
                    }

                    if (i + 2 < n && dr[i + 1] == diff) {
                        right = R[i + 1];
                    }

                    ans = max(ans, left + 1 + right);
                }
            }
        }

        return ans;
    }
};
