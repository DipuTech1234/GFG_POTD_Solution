class Solution {
public:
    static const long long MOD = 1000000007LL;

    long long modPow(long long a, long long b) {
        long long res = 1;
        while (b > 0) {
            if (b & 1)
                res = (res * a) % MOD;
            a = (a * a) % MOD;
            b >>= 1;
        }
        return res;
    }

    int findNthTerm(int n, vector<int>& arr) {
        int k = arr.size();

        if (n < k)
            return arr[n] % MOD;

        vector<long long> dp(arr.begin(), arr.end());

        long long product = 1;

        for (int i = 0; i < k; i++) {
            product = (product * arr[i]) % MOD;
        }

        for (int i = k; i <= n; i++) {
            long long curr = product;
            dp.push_back(curr);

            long long inv = modPow(dp[i - k], MOD - 2);

            product = (product * curr) % MOD;
            product = (product * inv) % MOD;
        }

        return dp[n];
    }
};
