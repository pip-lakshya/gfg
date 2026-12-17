class Solution {
  private:
    int findParent(int node, vector<int> &parent) {
        if (parent[node] == node) {
            return node;
        }
        return parent[node] = findParent(parent[node], parent);
    }

  public:
    bool isTree(int V, vector<vector<int>> &edges) {
        // A tree with V vertices must have exactly V - 1 edges
        if (edges.size() != V - 1) {
            return false;
        }

        vector<int> parent(V);
        for (int i = 0; i < V; i++) {
            parent[i] = i;
        }

        for (const auto &edge : edges) {
            int u = edge[0];
            int v = edge[1];

            // Self-loop check
            if (u == v) {
                return false;
            }

            int rootU = findParent(u, parent);
            int rootV = findParent(v, parent);

            // Cycle or duplicate edge check
            if (rootU == rootV) {
                return false;
            }

            // Union the two components
            parent[rootU] = rootV;
        }

        // V - 1 edges with no cycles guarantees all V nodes are connected
        return true;
    }
};
