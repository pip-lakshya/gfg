#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int getMinDiff(vector<int> &arr, int k) {
        int n = static_cast<int>(arr.size());
        if (n <= 1) {
            return 0;
        }

        sort(arr.begin(), arr.end());

        int minDiff = arr[n - 1] - arr[0];
        int baseMin = arr[0] + k;
        int baseMax = arr[n - 1] - k;

        for (int i = 0; i < n - 1; ++i) {
            int loweredNext = arr[i + 1] - k;
            if (loweredNext < 0) {
                continue;
            }

            int currMin = min(baseMin, loweredNext);
            int currMax = max(baseMax, arr[i] + k);
            minDiff = min(minDiff, currMax - currMin);
        }

        return minDiff;
    }
};