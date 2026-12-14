class Solution {
public:
    int lengthAfterTransformations(string s, int t) {
        const int MOD = 1e9 + 7;
        vector<long long> cnt(26, 0);
        for (char c : s) {
            cnt[c - 'a']++;
        }
        
        while (t--) {
            vector<long long> nxt(26, 0);
            for (int i = 0; i < 25; ++i) {
                nxt[i + 1] = cnt[i];
            }
            nxt[0] = (nxt[0] + cnt[25]) % MOD;
            nxt[1] = (nxt[1] + cnt[25]) % MOD;
            cnt = nxt;
        }
        
        long long ans = 0;
        for (int i = 0; i < 26; ++i) {
            ans = (ans + cnt[i]) % MOD;
        }
        return ans;
    }
};