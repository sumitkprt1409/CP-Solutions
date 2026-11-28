
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freq(n + 1, 0);
        int mn = INT_MAX;

        for(auto &it : items) {
            freq[it[0]]++;
            mn = min(mn, it[1]);
        }

        vector<int> cnt(n + 1, 0);

        for(int i = 1; i <= n; i++) {
            for(int j = i; j <= n; j += i) {
                cnt[i] += freq[j];
            }
        }

        vector<pair<int, int>> v;

        for(auto &it : items) {
            int factor = it[0];
            int price = it[1];

            int gain = cnt[factor] - 1;

            if(gain > 0 && price < 2 * mn) {
                v.push_back({price, gain});
            }
        }

        sort(v.begin(), v.end());

        long long ans = 0;
        long long rem = budget;

        for(auto &it : v) {
            long long price = it.first;
            long long gain = it.second;

            long long take = min(gain, rem / price);

            ans += take * 2;
            rem -= take * price;
        }

        ans += rem / mn;

        return (int)ans;
    }
};
