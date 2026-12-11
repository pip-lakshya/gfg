class Solution {
  private:
    // Helper BFS returning {farthestNode, maxDistance} from startNode
    pair<int, int> bfs(int startNode, int V, vector<vector<int>>& adj) {
        vector<int> dist(V, -1);
        queue<int> q;

        dist[startNode] = 0;
        q.push(startNode);

        int farthestNode = startNode;
        int maxDist = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                    if (dist[v] > maxDist) {
                        maxDist = dist[v];
                        farthestNode = v;
                    }
                }
            }
        }

        return {farthestNode, maxDist};
    }

  public:
    int diameter(vector<vector<int>>& adj) {
        int V = adj.size();

        // First BFS: Find one endpoint of the longest path starting from node 0
        auto firstPass = bfs(0, V, adj);

        // Second BFS: Find the farthest node from that endpoint to get the diameter
        auto secondPass = bfs(firstPass.first, V, adj);

        return secondPass.second;
    }
};