class Solution {
    unordered_map<string, int> memo;

    string encode(const vector<int>& needs) {
        string key;
        key.reserve(needs.size() * 2);
        for (int x : needs) {
            key += char('0' + x);
            key.push_back(',');
        }
        return key;
    }

    int dfs(const vector<int>& price, const vector<vector<int>>& special, vector<int>& needs) {
        string key = encode(needs);
        if (memo.count(key)) return memo[key];

        int n = price.size();
        int best = 0;
        for (int i = 0; i < n; ++i) {
            best += needs[i] * price[i];
        }

        for (const auto& offer : special) {
            vector<int> nextNeeds(n);
            bool valid = true;
            for (int i = 0; i < n; ++i) {
                if (offer[i] > needs[i]) {
                    valid = false;
                    break;
                }
                nextNeeds[i] = needs[i] - offer[i];
            }
            if (!valid) continue;
            best = min(best, offer[n] + dfs(price, special, nextNeeds));
        }

        return memo[key] = best;
    }

public:
    int shoppingOffers(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {
        vector<vector<int>> filtered;
        int n = price.size();
        for (const auto& offer : special) {
            int sumItems = 0;
            int regularCost = 0;
            for (int i = 0; i < n; ++i) {
                sumItems += offer[i];
                regularCost += offer[i] * price[i];
            }
            if (sumItems > 0 && offer[n] < regularCost) {
                filtered.push_back(offer);
            }
        }
        return dfs(price, filtered, needs);
    }
};