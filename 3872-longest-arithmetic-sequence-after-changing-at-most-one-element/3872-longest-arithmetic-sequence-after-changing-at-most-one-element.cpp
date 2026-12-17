class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n, 1), R(n, 1);
        L[1] = 2;
        for (int i = 2; i < n; i++)
            L[i] = ((long long)nums[i] - nums[i-1] == (long long)nums[i-1] - nums[i-2]) ? L[i-1] + 1 : 2;
        R[n-1] = 1;
        R[n-2] = 2;
        for (int i = n - 3; i >= 0; i--)
            R[i] = ((long long)nums[i+1] - nums[i] == (long long)nums[i+2] - nums[i+1]) ? R[i+1] + 1 : 2;

        int ans = 3; // n >= 4, any 3 consecutive elements always work
        for (int i = 0; i < n; i++) {
            // replaced element continues the left run
            if (i >= 2) {
                long long d1 = nums[i-1] - nums[i-2];
                int len = L[i-1] + 1;
                if (i + 1 < n && (long long)nums[i+1] - nums[i-1] == 2 * d1) {
                    len++;
                    if (i + 2 < n && (long long)nums[i+2] - nums[i+1] == d1)
                        len += R[i+1] - 1;
                }
                ans = max(ans, len);
            }
            // replaced element continues the right run
            if (i + 2 < n) {
                long long d2 = nums[i+2] - nums[i+1];
                int len = R[i+1] + 1;
                if (i >= 1 && (long long)nums[i+1] - nums[i-1] == 2 * d2) {
                    len++;
                    if (i >= 2 && (long long)nums[i-1] - nums[i-2] == d2)
                        len += L[i-1] - 1;
                }
                ans = max(ans, len);
            }
        }
        return min(ans, n);
    }
};