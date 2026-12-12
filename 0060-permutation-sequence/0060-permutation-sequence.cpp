class Solution {
public:
    string getPermutation(int n, int k) {
        vector<int> fact(n + 1, 1);
        for (int i = 1; i <= n; i++) {
            fact[i] = fact[i - 1] * i;
        }

        string digits;
        for (int i = 1; i <= n; i++) {
            digits.push_back('0' + i);
        }

        k--;
        string ans;
        for (int i = n; i >= 1; i--) {
            int idx = k / fact[i - 1];
            ans.push_back(digits[idx]);
            digits.erase(digits.begin() + idx);
            k %= fact[i - 1];
        }

        return ans;
    }
};