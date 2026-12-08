class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long totalSum = 0;
        long long prefixSum = 0;

        int n = nums.size();
        long long mini = LLONG_MAX;
        int ans = 0;

        // Calculate total sum
        for (int i = 0; i < n; i++) {
            totalSum += nums[i];
        }

        for (int i = 0; i < n; i++) {

            prefixSum += nums[i];

            // Average of first i+1 elements
            long long leftAvg = prefixSum / (i + 1);

            // Average of remaining elements
            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = (totalSum - prefixSum) / (n - i - 1);
            }

            // Calculate absolute difference
            long long diff = abs(leftAvg - rightAvg);

            if (diff < mini) {
                mini = diff;
                ans = i;
            }
        }

        return ans;
    }
};