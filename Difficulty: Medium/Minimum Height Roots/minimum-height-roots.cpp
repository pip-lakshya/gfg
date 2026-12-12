class Solution {
  public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int V = adj.size();
        if (V <= 2) {
            vector<int> res;
            for (int i = 0; i < V; i++) res.push_back(i);
            return res;
        }

        vector<int> degree(V, 0);
        queue<int> q;

        for (int i = 0; i < V; i++) {
            degree[i] = adj[i].size();
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        int remaining = V;
        while (remaining > 2) {
            int layerSize = q.size();
            remaining -= layerSize;

            for (int i = 0; i < layerSize; i++) {
                int leaf = q.front();
                q.pop();

                for (int neighbor : adj[leaf]) {
                    degree[neighbor]--;
                    if (degree[neighbor] == 1) {
                        q.push(neighbor);
                    }
                }
            }
        }

        vector<int> ans;
        while (!q.empty()) {
            ans.push_back(q.front());
            q.pop();
        }
        return ans;
    }
};
