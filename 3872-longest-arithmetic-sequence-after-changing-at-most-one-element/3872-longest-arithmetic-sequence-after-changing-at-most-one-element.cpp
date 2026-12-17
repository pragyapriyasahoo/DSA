class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 3) return n;

        vector<int> L(n, 2);
        L[0] = 1;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            }
        }

        vector<int> R(n, 2);
        R[n - 1] = 1;
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            }
        }

        int ans = 3;
        for (int i = 0; i < n; ++i) {
            ans = max(ans, L[i]);
            ans = max(ans, R[i]);
        }

        for (int i = 0; i < n; ++i) {
            if (i > 0) {
                ans = max(ans, L[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, R[i + 1] + 1);
            }
            if (i > 0 && i + 1 < n) {
                long long diff = (long long)nums[i + 1] - nums[i - 1];
                if (diff % 2 == 0) {
                    long long d = diff / 2;
                    int len = 3;
                    if (i - 2 >= 0 && (long long)nums[i - 1] - nums[i - 2] == d) {
                        len += L[i - 1] - 1;
                    }
                    if (i + 2 < n && (long long)nums[i + 2] - nums[i + 1] == d) {
                        len += R[i + 1] - 1;
                    }
                    ans = max(ans, len);
                }
            }
        }

        return ans;
    }
};
        
