#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

class Solution {
  public:
    int minDeques(vector<int>& arr) {
        int n = arr.size();

        // 1. Coordinate compression to get 0-based sorted ranks
        vector<int> sorted_arr = arr;
        sort(sorted_arr.begin(), sorted_arr.end());

        unordered_map<int, int> rank_map;
        for (int i = 0; i < n; i++) {
            rank_map[sorted_arr[i]] = i;
        }

        // 2. Track active contiguous intervals [left, right]
        // left_bound[r] = left end of interval ending at r
        // right_bound[l] = right end of interval starting at l
        unordered_map<int, int> left_bound, right_bound;
        int deques = 0;

        for (int x : arr) {
            int r = rank_map[x];

            bool can_append = left_bound.count(r - 1);
            bool can_prepend = right_bound.count(r + 1);

            if (can_append && can_prepend) {
                // Bridges two existing deques into one contiguous block
                // Note: In strict deque rules, an element goes into ONE deque, 
                // so we attach to one (e.g., append to left) and leave the other separate.
                int L = left_bound[r - 1];
                left_bound.erase(r - 1);
                left_bound[r] = L;
                right_bound[L] = r;
            } else if (can_append) {
                int L = left_bound[r - 1];
                left_bound.erase(r - 1);
                left_bound[r] = L;
                right_bound[L] = r;
            } else if (can_prepend) {
                int R = right_bound[r + 1];
                right_bound.erase(r + 1);
                right_bound[r] = R;
                left_bound[R] = r;
            } else {
                // Must start a new deque
                deques++;
                left_bound[r] = r;
                right_bound[r] = r;
            }
        }

        return deques;
    }
};
