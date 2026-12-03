#include <vector>
using namespace std;

class Solution {
  private:
    bool isSafe(int node, int c, const vector<vector<int>> &adj, const vector<int> &color) {
        for (int neighbor : adj[node]) {
            if (color[neighbor] == c) {
                return false;
            }
        }
        return true;
    }

    bool solve(int node, int V, int m, const vector<vector<int>> &adj, vector<int> &color) {
        // Base case: all vertices have been colored
        if (node == V) {
            return true;
        }

        // Try assigning each color from 1 to m
        for (int c = 1; c <= m; c++) {
            if (isSafe(node, c, adj, color)) {
                color[node] = c;

                if (solve(node + 1, V, m, adj, color)) {
                    return true;
                }

                // Backtrack if the current color doesn't lead to a solution
                color[node] = 0;
            }
        }

        return false;
    }

  public:
    bool graphColoring(vector<vector<int>> &adj, int m) {
        int V = adj.size();
        vector<int> color(V, 0);
        return solve(0, V, m, adj, color);
    }
};
