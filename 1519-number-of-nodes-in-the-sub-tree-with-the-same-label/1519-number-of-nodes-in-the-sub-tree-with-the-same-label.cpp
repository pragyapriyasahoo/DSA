class Solution {
public:
    vector<int> ans;
    vector<vector<int>> adj;

    vector<int> dfs(int node, int parent, const string& labels) {
        vector<int> counts(26, 0);
        counts[labels[node] - 'a'] = 1;

        for (int child : adj[node]) {
            if (child == parent) continue;
            vector<int> childCounts = dfs(child, node, labels);
            for (int i = 0; i < 26; ++i) {
                counts[i] += childCounts[i];
            }
        }

        ans[node] = counts[labels[node] - 'a'];
        return counts;
    }

    vector<int> countSubTrees(int n, vector<vector<int>>& edges, string labels) {
        adj.assign(n, vector<int>());
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        ans.assign(n, 0);
        dfs(0, -1, labels);
        return ans;
    }
};