class Solution {
  public:
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {
        int V = adj.size();
        vector<int> inDegree(V, 0);

        for (int u = 0; u < V; u++) {
            for (int v : adj[u]) {
                inDegree[v]++;
            }
        }

        queue<int> q;
        for (int i = 0; i < V; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }

        vector<set<int>> ancestorSets(V);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                ancestorSets[v].insert(u);
                ancestorSets[v].insert(ancestorSets[u].begin(), ancestorSets[u].end());

                inDegree[v]--;
                if (inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        vector<vector<int>> ans(V);
        for (int i = 0; i < V; i++) {
            ans[i] = vector<int>(ancestorSets[i].begin(), ancestorSets[i].end());
        }

        return ans;
    }
};
