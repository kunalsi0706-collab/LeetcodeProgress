class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int maxF = 0;

        for (auto &it : items)
            maxF = max(maxF, it[0]);

        // Frequency of each factor
        vector<int> freq(maxF + 1, 0);

        for (auto &it : items)
            freq[it[0]]++;

        // cnt[f] = number of item types whose factor
        // is divisible by f
        vector<int> cnt(maxF + 1, 0);

        for (int f = 1; f <= maxF; f++) {
            for (int multiple = f; multiple <= maxF; multiple += f) {
                cnt[f] += freq[multiple];
            }
        }

        // Sort items by price
        sort(items.begin(), items.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        int minPrice = items[0][1];
        long long ans = 0;
        long long remaining = budget;

        // Buy double-value copies greedily
        for (auto &it : items) {
            int factor = it[0];
            int price = it[1];

            if (price >= 2LL * minPrice)
                break;

            // Exclude the item itself
            int gain = cnt[factor] - 1;

            if (gain <= 0)
                continue;

            long long take = min(1LL * gain, remaining / price);

            ans += 2 * take;
            remaining -= take * price;
        }

        // Spend remaining budget on cheapest normal items
        ans += remaining / minPrice;

        return ans;
    }
};