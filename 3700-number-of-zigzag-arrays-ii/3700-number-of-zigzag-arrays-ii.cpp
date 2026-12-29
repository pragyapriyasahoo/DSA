class Solution {
    static constexpr long long MOD = 1000000007;

    using Matrix = vector<vector<long long>>;

    Matrix multiply(const Matrix& a, const Matrix& b, int m) {
        Matrix res(m, vector<long long>(m, 0));
        for (int i = 0; i < m; ++i) {
            for (int k = 0; k < m; ++k) {
                if (a[i][k] == 0) continue;
                for (int j = 0; j < m; ++j) {
                    res[i][j] = (res[i][j] + a[i][k] * b[k][j]) % MOD;
                }
            }
        }
        return res;
    }

    Matrix power(Matrix base, long long exp, int m) {
        Matrix res(m, vector<long long>(m, 0));
        for (int i = 0; i < m; ++i) {
            res[i][i] = 1;
        }
        while (exp > 0) {
            if (exp & 1) {
                res = multiply(res, base, m);
            }
            base = multiply(base, base, m);
            exp >>= 1;
        }
        return res;
    }

public:
    int zigZagArrays(int n, int l, int r) {
        int m = r - l + 1;
        Matrix t(m, vector<long long>(m, 0));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < m - 1 - i; ++j) {
                t[i][j] = 1;
            }
        }

        Matrix p = power(t, n - 1, m);
        long long total = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < m; ++j) {
                total = (total + p[i][j]) % MOD;
            }
        }
        return (int)((total * 2) % MOD);
    }
};