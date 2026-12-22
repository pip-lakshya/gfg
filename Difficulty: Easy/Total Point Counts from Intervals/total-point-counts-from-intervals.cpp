class Solution {
  public:
    vector<int> pointCounts(int n, vector<vector<int>> &intervals) {
        vector<int> res(n, 0);

        // Record range boundaries using the difference array technique
        for (const auto& interval : intervals) {
            int l = interval[0];
            int r = interval[1];
            int count = interval[2];

            res[l] += count;
            if (r + 1 < n) {
                res[r + 1] -= count;
            }
        }

        // Compute in-place prefix sum
        for (int i = 1; i < n; i++) {
            res[i] += res[i - 1];
        }

        return res;
    }
};
