#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> preNums(n + 1, 0), preCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            preNums[i + 1] = preNums[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }

        vector<long long> dp(n + 1, 1e18);
        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                long long curr = preNums[i] * (preCost[i] - preCost[j]) 
                               + 1LL * k * (preCost[n] - preCost[j]);
                dp[i] = min(dp[i], dp[j] + curr);
            }
        }

        return dp[n];
    }
};
