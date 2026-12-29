
class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {

        int total = 1 << n;

        vector<int> prereq(n, 0);

        // Store prerequisites using bitmask
        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            prereq[v] |= (1 << u);
        }

        vector<long long> dp(total, LLONG_MIN);

        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == LLONG_MIN)
                continue;

            int count = __builtin_popcount(mask);

            int position = count + 1;

            for (int i = 0; i < n; i++) {

                // Already processed
                if (mask & (1 << i))
                    continue;

                // Check whether all prerequisites are processed
                if ((prereq[i] & mask) == prereq[i]) {

                    int newMask = mask | (1 << i);

                    long long profit =
                        dp[mask] + 1LL * score[i] * position;

                    dp[newMask] = max(dp[newMask], profit);
                }
            }
        }

        return dp[total - 1];
    }
};
