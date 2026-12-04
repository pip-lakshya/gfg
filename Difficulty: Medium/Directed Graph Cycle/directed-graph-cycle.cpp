class Solution {
  private:
    bool dfs(int u, vector<vector<int>>& adj, vector<int>& state) {
        state[u] = 1; // Mark as currently visiting (in recursion stack)

        for (int v : adj[u]) {
            if (state[v] == 1) {
                return true; // Back-edge found -> Cycle exists
            }
            if (state[v] == 0) {
                if (dfs(v, adj, state)) return true;
            }
        }

        state[u] = 2; // Mark as completely visited
        return false;
    }

  public:
    bool isCyclic(vector<vector<int>>& adj) {
        int V=adj.size();
        vector<int> state(V, 0);

        for (int i = 0; i < V; i++) {
            if (state[i] == 0) {
                if (dfs(i, adj, state)) return true;
            }
        }
        return false;
    }
};
