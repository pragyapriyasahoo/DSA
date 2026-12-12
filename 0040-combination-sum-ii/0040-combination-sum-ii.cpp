class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());
        vector<vector<int>> ans;
        vector<int> curr;
        backtrack(0, target, candidates, curr, ans);
        return ans;
    }

private:
    void backtrack(int idx, int remain, vector<int>& candidates, vector<int>& curr, vector<vector<int>>& ans) {
        if (remain == 0) {
            ans.push_back(curr);
            return;
        }
        for (int i = idx; i < candidates.size(); i++) {
            if (i > idx && candidates[i] == candidates[i - 1]) continue;
            if (candidates[i] > remain) break;
            curr.push_back(candidates[i]);
            backtrack(i + 1, remain - candidates[i], candidates, curr, ans);
            curr.pop_back();
        }
    }
};