class Solution {
  public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int V = adj.size();
        int minCycle = 1e9;
        vector<tuple<int, int, int>> edges;

        // 1. Collect all unique undirected edges
        for (int u = 0; u < V; ++u) {
            for (const auto& edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];
                if (u < v) {
                    edges.push_back({u, v, w});
                }
            }
        }

        // 2. For each edge, find the shortest path between u and v without using it
        for (const auto& [u, v, w] : edges) {
            vector<int> dist(V, 1e9);
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

            dist[u] = 0;
            pq.push({0, u});

            while (!pq.empty()) {
                auto [d, curr] = pq.top();
                pq.pop();

                if (d > dist[curr]) continue;
                if (curr == v) break; // Early exit once target is reached

                for (const auto& neighbor : adj[curr]) {
                    int nxt = neighbor[0];
                    int weight = neighbor[1];

                    // Skip the direct edge (u, v) currently being evaluated
                    if ((curr == u && nxt == v && weight == w) || 
                        (curr == v && nxt == u && weight == w)) {
                        continue;
                    }

                    if (dist[curr] + weight < dist[nxt]) {
                        dist[nxt] = dist[curr] + weight;
                        pq.push({dist[nxt], nxt});
                    }
                }
            }

            if (dist[v] != 1e9) {
                minCycle = min(minCycle, dist[v] + w);
            }
        }

        return minCycle;
    }
};
