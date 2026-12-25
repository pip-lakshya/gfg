class Solution {
    const long long MOD = 1e9 + 7;

    long long power(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp % 2 == 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp /= 2;
        }
        return res;
    }

    long long modInverse(long long val) {
        return power(val, MOD - 2);
    }

  public:
    int findNthTerm(int n, vector<int>& arr) {
        int k = arr.size();
        if (n < k) return arr[n] % MOD;

        vector<long long> seq(n + 1);
        long long current_prod = 1;

        for (int i = 0; i < k; i++) {
            seq[i] = arr[i] % MOD;
            current_prod = (current_prod * seq[i]) % MOD;
        }
        seq[k] = current_prod;

        for (int i = k + 1; i <= n; i++) {
            long long prev = seq[i - 1];
            long long oldest = seq[i - k - 1];

            long long next_val = (prev * prev) % MOD;
            next_val = (next_val * modInverse(oldest)) % MOD;

            seq[i] = next_val;
        }

        return seq[n];
    }
};
