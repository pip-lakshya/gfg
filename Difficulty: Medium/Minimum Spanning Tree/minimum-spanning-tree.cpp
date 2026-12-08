class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        int V = adj.size();
        // Min-heap storing {edgeWeight, vertex}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        vector<bool> inMST(V, false);

        int mstWeight = 0;
        pq.push({0, 0}); // Start from vertex 0 with weight 0

        while (!pq.empty()) {
            auto [wt, u] = pq.top();
            pq.pop();

            // Skip if vertex is already included in MST
            if (inMST[u]) continue;

            inMST[u] = true;
            mstWeight += wt;

            for (auto &edge : adj[u]) {
                int v = edge[0];
                int edgeWt = edge[1];
                if (!inMST[v]) {
                    pq.push({edgeWt, v});
                }
            }
        }

        return mstWeight;
    }
};