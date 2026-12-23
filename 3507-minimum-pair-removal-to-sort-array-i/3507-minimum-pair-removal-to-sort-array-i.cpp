#include <vector>
#include <climits>

class Solution {
public:
    int minimumPairRemoval(std::vector<int>& nums) {
        int ops = 0;

        auto isNonDecreasing = [&](const std::vector<int>& arr) {
            for (size_t i = 1; i < arr.size(); ++i) {
                if (arr[i] < arr[i - 1]) return false;
            }
            return true;
        };

        while (!isNonDecreasing(nums)) {
            int minSum = INT_MAX;
            int bestIdx = 0;

            for (size_t i = 0; i + 1 < nums.size(); ++i) {
                int pairSum = nums[i] + nums[i + 1];
                if (pairSum < minSum) { // strict '<' keeps the leftmost tie
                    minSum = pairSum;
                    bestIdx = static_cast<int>(i);
                }
            }

            nums[bestIdx] = minSum;
            nums.erase(nums.begin() + bestIdx + 1);
            ++ops;
        }

        return ops;
    }
};
