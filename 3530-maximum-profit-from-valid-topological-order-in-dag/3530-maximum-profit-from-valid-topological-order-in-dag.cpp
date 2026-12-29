class Solution {
public:
    long long maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n, 0);
        for (auto& e : edges) pre[e[1]] |= (1 << e[0]);

        int full = 1 << n;
        vector<long long> dp(full, -1);
        dp[0] = 0;

        for (int mask = 0; mask < full; mask++) {
            if (dp[mask] < 0) continue;
            int pos = __builtin_popcount(mask) + 1;
            for (int v = 0; v < n; v++) {
                if (mask & (1 << v)) continue;
                if ((pre[v] & mask) != pre[v]) continue;
                int nm = mask | (1 << v);
                dp[nm] = max(dp[nm], dp[mask] + (long long)score[v] * pos);
            }
        }
        return dp[full - 1];
    }
};