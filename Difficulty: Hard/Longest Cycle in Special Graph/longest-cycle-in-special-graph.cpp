class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        // visTime[i] records the global step count when node i was visited
        vector<int> visTime(n, 0);
        int currentTime = 1;
        int maxCycleLen = -1;

        for (int i = 0; i < n; ++i) {
            if (visTime[i] != 0) continue;

            int startTime = currentTime;
            int curr = i;

            // Follow the single outgoing edge until dead-end or visited node
            while (curr != -1 && visTime[curr] == 0) {
                visTime[curr] = currentTime++;
                curr = adj[curr].empty() ? -1 : adj[curr][0];
            }

            // If we hit a node visited in THIS current traversal, a cycle is found
            if (curr != -1 && visTime[curr] >= startTime) {
                maxCycleLen = max(maxCycleLen, currentTime - visTime[curr]);
            }
        }

        return maxCycleLen;
    }
};