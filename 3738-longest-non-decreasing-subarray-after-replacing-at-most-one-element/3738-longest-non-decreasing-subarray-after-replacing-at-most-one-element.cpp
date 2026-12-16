class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<int> left(n, 1), right(n, 1);

        for (int i = 1; i < n; ++i) {
            if (nums[i - 1] <= nums[i]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;
        for (int i = 0; i < n; ++i) {
            // Extend subarray ending at i or starting at i by 1 element
            ans = max(ans, min(n, left[i] + 1));
            ans = max(ans, min(n, right[i] + 1));

            // Bridge left[i - 1] and right[i + 1] by replacing nums[i]
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, left[i - 1] + 1 + right[i + 1]);
            }
        }

        return ans;
    }
};
