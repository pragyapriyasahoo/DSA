class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        vector<int> parent(n), rank(n, 0);
        iota(parent.begin(), parent.end(), 0);
        
        auto find = [&](auto& self, int x) -> int {
            if (parent[x] != x) {
                parent[x] = self(self, parent[x]);
            }
            return parent[x];
        };
        
        auto unite = [&](int a, int b) {
            int pa = find(find, a);
            int pb = find(find, b);
            if (pa == pb) return;
            if (rank[pa] < rank[pb]) swap(pa, pb);
            parent[pb] = pa;
            if (rank[pa] == rank[pb]) rank[pa]++;
        };
        
        unordered_map<string, int> emailToAccount;
        for (int i = 0; i < n; ++i) {
            for (int j = 1; j < (int)accounts[i].size(); ++j) {
                const string& email = accounts[i][j];
                if (emailToAccount.count(email)) {
                    unite(i, emailToAccount[email]);
                } else {
                    emailToAccount[email] = i;
                }
            }
        }
        
        unordered_map<int, vector<string>> groups;
        for (const auto& [email, idx] : emailToAccount) {
            groups[find(find, idx)].push_back(email);
        }
        
        vector<vector<string>> ans;
        for (auto& [root, emails] : groups) {
            sort(emails.begin(), emails.end());
            vector<string> merged;
            merged.reserve(emails.size() + 1);
            merged.push_back(accounts[root][0]);
            merged.insert(merged.end(), emails.begin(), emails.end());
            ans.push_back(move(merged));
        }
        
        return ans;
    }
};