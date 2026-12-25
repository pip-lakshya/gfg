
#include <vector>
#include <deque>
#include <algorithm>
using namespace std;

class Solution {
  public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = arr.size();
        deque<int> dq; // Stores indices in decreasing order of values
        int left = 0, max_len = 0;
        long long current_sum = 0; // Use long long to prevent overflow
        
        for (int right = 0; right < n; right++) {
            current_sum += arr[right];
            
            while (!dq.empty() && arr[dq.back()] <= arr[right]) {
                dq.pop_back();
            }
            dq.push_back(right);
            
            while ((long long)arr[dq.front()] * (right - left + 1) - current_sum > k) {
                current_sum -= arr[left];
                if (dq.front() == left) {
                    dq.pop_front();
                }
                left++;
            }
            
            max_len = max(max_len, right - left + 1);
        }
        
        return max_len;
    }
};
