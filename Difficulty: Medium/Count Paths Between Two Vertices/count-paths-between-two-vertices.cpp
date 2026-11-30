class Solution {
  private:
    const int MOD = 1e9 + 7;

    int dfs(int curr, int target, vector<vector<int>>& adj, vector<int>& dp) {
        if (curr == target) return 1;
        if (dp[curr] != -1) return dp[curr];

        long long paths = 0;
        for (int neighbor : adj[curr]) {
            paths = (paths + dfs(neighbor, target, adj, dp)) % MOD;
        }

        return dp[curr] = paths;
    }

  public:
    int countPaths(vector<vector<int>> &adj, int u, int v) {
        int V = adj.size();
        vector<int> dp(V, -1);
        return dfs(u, v, adj, dp);
    }
};