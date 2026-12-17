#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 3) return n;

        vector<int> left(n, 1), right(n, 1);

        // Longest arithmetic subarray ending at i
        left[1] = 2;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        // Longest arithmetic subarray starting at i
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 3;
        for (int i = 0; i < n; ++i) {
            // Option 1: Extend left subarray
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }
            // Option 2: Extend right subarray
            if (i < n - 1) {
                ans = max(ans, right[i + 1] + 1);
            }
            // Option 3: Replace nums[i] to merge left and right
            if (i > 0 && i < n - 1) {
                int diff = nums[i + 1] - nums[i - 1];
                if (diff % 2 == 0) {
                    int d = diff / 2;
                    int L = (i >= 2 && nums[i - 1] - nums[i - 2] == d) ? left[i - 1] : 1;
                    int R = (i + 2 < n && nums[i + 2] - nums[i + 1] == d) ? right[i + 1] : 1;
                    ans = max(ans, L + 1 + R);
                }
            }
        }

        return ans;
    }
};
