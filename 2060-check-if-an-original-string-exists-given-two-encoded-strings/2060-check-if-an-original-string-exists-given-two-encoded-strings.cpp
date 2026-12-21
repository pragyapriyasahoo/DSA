class Solution {
    int dp[41][41][2000];
    bool visited[41][41][2000];

    bool solve(int i, int j, int diff, const string& s1, const string& s2) {
        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }
        int offset = diff + 1000;
        if (visited[i][j][offset]) {
            return dp[i][j][offset];
        }
        visited[i][j][offset] = true;

        bool res = false;

        if (i < s1.size() && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < s1.size() && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (solve(k + 1, j, diff + val, s1, s2)) {
                    res = true;
                    break;
                }
            }
        } else if (j < s2.size() && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < s2.size() && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (solve(i, k + 1, diff - val, s1, s2)) {
                    res = true;
                    break;
                }
            }
        } else if (diff > 0) {
            if (j < s2.size()) {
                res = solve(i, j + 1, diff - 1, s1, s2);
            }
        } else if (diff < 0) {
            if (i < s1.size()) {
                res = solve(i + 1, j, diff + 1, s1, s2);
            }
        } else {
            if (i < s1.size() && j < s2.size() && s1[i] == s2[j]) {
                res = solve(i + 1, j + 1, 0, s1, s2);
            }
        }

        return dp[i][j][offset] = res;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        memset(visited, false, sizeof(visited));
        return solve(0, 0, 0, s1, s2);
    }
};