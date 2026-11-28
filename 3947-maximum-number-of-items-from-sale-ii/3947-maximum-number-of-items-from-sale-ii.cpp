class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> freq(n + 1, 0);
        long long min_price = LLONG_MAX;

        for (const auto& item : items) {
            freq[item[0]]++;
            min_price = min(min_price, (long long)item[1]);
        }

        // mult[v] = number of items whose factor is a multiple of v
        vector<int> mult(n + 1, 0);
        for (int v = 1; v <= n; ++v) {
            for (int m = v; m <= n; m += v) {
                mult[v] += freq[m];
            }
        }

        // Collect (price, cap) for items that yield 2 copies cheaper than 2 * min_price
        vector<pair<long long, int>> bundles;
        bundles.reserve(n);
        for (const auto& item : items) {
            int cap = mult[item[0]] - 1;
            long long price = item[1];
            if (cap > 0 && price < 2 * min_price) {
                bundles.push_back({price, cap});
            }
        }

        sort(bundles.begin(), bundles.end());

        long long rem = budget;
        long long ans = 0;

        for (const auto& [price, cap] : bundles) {
            if (rem < price) break;
            long long take = min((long long)cap, rem / price);
            ans += 2 * take;
            rem -= take * price;
        }

        // Spend remaining budget on the cheapest single item
        ans += rem / min_price;
        return (int)ans;
    }
};