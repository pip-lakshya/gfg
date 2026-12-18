#include <vector>
#include <queue>
#include <climits>

using namespace std;

class Solution {
  public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {
        int V = adj.size();
        const long long INF = 1e18;

        vector<long long> dist(V + 1, INF);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

        // Run Dijkstra from dest to find shortest distance from every node to dest
        dist[dest] = 0;
        pq.push({0, dest});

        while (!pq.empty()) {
            long long d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u]) continue;

            // adj is 0-indexed, vertices are 1-indexed
            for (const auto &edge : adj[u - 1]) {
                int v = edge[0];
                long long w = edge[1];

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        // If destination is unreachable from source
        if (dist[src] == INF) {
            return {-1};
        }

        // Greedily reconstruct the lexicographically smallest path from src to dest
        vector<int> path;
        int cur = src;
        path.push_back(cur);

        while (cur != dest) {
            int best_next = INT_MAX;
            for (const auto &edge : adj[cur - 1]) {
                int v = edge[0];
                long long w = edge[1];

                if (dist[v] != INF && w + dist[v] == dist[cur]) {
                    if (v < best_next) {
                        best_next = v;
                    }
                }
            }
            cur = best_next;
            path.push_back(cur);
        }

        return path;
    }
};
