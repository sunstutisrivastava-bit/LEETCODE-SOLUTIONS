class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {

        int n = items.size();

        // Step 1: Find maximum factor and minimum price
        int maxFactor = 0;
        long long minPrice = LLONG_MAX;

        for (auto &item : items) {
            maxFactor = max(maxFactor, item[0]);
            minPrice = min(minPrice, (long long)item[1]);
        }

        // Step 2: Frequency of each factor
        vector<int> freq(maxFactor + 1, 0);

        for (auto &item : items) {
            freq[item[0]]++;
        }

        // Step 3: total[f] = number of items whose
        // factor is divisible by f
        vector<int> total(maxFactor + 1, 0);

        for (int f = 1; f <= maxFactor; f++) {

            for (int multiple = f;
                 multiple <= maxFactor;
                 multiple += f) {

                total[f] += freq[multiple];
            }
        }

        // Step 4: Create useful "value 2" batches
        // Only price < 2 * minPrice matters
        vector<pair<int, int>> special;

        for (auto &item : items) {

            int factor = item[0];
            int price = item[1];

            int gain = total[factor] - 1;

            if (gain > 0 && price < 2 * minPrice) {
                special.push_back({price, gain});
            }
        }

        // Cheapest special copies first
        sort(special.begin(), special.end());

        long long ans = 0;
        long long remaining = budget;

        // Step 5: Buy useful value-2 copies
        for (auto &p : special) {

            long long price = p.first;
            long long gain = p.second;

            long long canBuy = min(
                gain,
                remaining / price
            );

            ans += 2 * canBuy;

            remaining -= canBuy * price;
        }

        // Step 6: Remaining budget gives only value-1 copies
        ans += remaining / minPrice;

        return (int)ans;
    }
};