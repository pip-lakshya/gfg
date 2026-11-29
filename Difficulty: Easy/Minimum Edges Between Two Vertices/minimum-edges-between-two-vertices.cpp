

class Solution {
  public:
    int minEdges(vector<vector<int>>& adj, int u, int v) {
        if (u == v) return 0;

        int V = adj.size();
        vector<bool> visited(V, false);
        queue<pair<int, int>> q; // {vertex, distance}

        q.push({u, 0});
        visited[u] = true;

        while (!q.empty()) {
            int curr = q.front().first;
            int dist = q.front().second;
            q.pop();

            for (int neighbor : adj[curr]) {
                if (neighbor == v) {
                    return dist + 1;
                }
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push({neighbor, dist + 1});
                }
            }
        }

        return -1;
    }
};
