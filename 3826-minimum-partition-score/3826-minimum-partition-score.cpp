class Solution {
public:
    long long minPartitionScore(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + nums[i];
        }

        auto cost = [&](int j, int i) {
            long long s = pref[i] - pref[j];
            return s * (s + 1) / 2;
        };

        const long long INF = 4e18;
        vector<long long> prev(n + 1, INF), curr(n + 1, INF);
        prev[0] = 0;

        auto solve = [&](auto& self, int l, int r, int optL, int optR) -> void {
            if (l > r) return;
            int mid = l + (r - l) / 2;
            int bestJ = -1;
            long long bestVal = INF;

            int upper = min(mid - 1, optR);
            for (int j = optL; j <= upper; ++j) {
                if (prev[j] == INF) continue;
                long long val = prev[j] + cost(j, mid);
                if (val < bestVal) {
                    bestVal = val;
                    bestJ = j;
                }
            }

            curr[mid] = bestVal;
            if (bestJ == -1) {
                self(self, l, mid - 1, optL, optR);
                self(self, mid + 1, r, optL, optR);
            } else {
                self(self, l, mid - 1, optL, bestJ);
                self(self, mid + 1, r, bestJ, optR);
            }
        };

        for (int p = 1; p <= k; ++p) {
            fill(curr.begin(), curr.end(), INF);
            solve(solve, p, n, p - 1, n - 1);
            prev = curr;
        }

        return prev[n];
    }
};