class Solution {
  public:
    bool isBipartite(vector<vector<int>> &adj) {
        int V = adj.size();
        // -1: uncolored, 0: color A, 1: color B
        vector<int> color(V, -1);

        // Loop through all vertices to handle disconnected components
        for (int i = 0; i < V; ++i) {
            if (color[i] == -1) {
                queue<int> q;
                q.push(i);
                color[i] = 0;

                while (!q.empty()) {
                    int curr = q.front();
                    q.pop();

                    for (int neighbor : adj[curr]) {
                        if (color[neighbor] == -1) {
                            // Assign opposite color to neighbor
                            color[neighbor] = 1 - color[curr];
                            q.push(neighbor);
                        } else if (color[neighbor] == color[curr]) {
                            // Adjacent nodes have the same color -> Odd cycle found
                            return false;
                        }
                    }
                }
            }
        }

        return true;
    }
};