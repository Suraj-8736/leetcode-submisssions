class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        const int INF = INT_MAX;

        // pre[i]: s[0..i-1] ko greedily left se match karne mein t ke kitne chars consume hue
        vector<int> pre(n + 1, INF);
        pre[0] = 0;
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) j++;
            if (j == m) break;
            j++;
            pre[i + 1] = j;
        }

        // suf[i]: s[i..n-1] ko greedily right se match karne par t mein start index
        vector<int> suf(n + 1, -1);
        suf[n] = m;
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;
            suf[i] = j;
            j--;
        }

        // s[i] ko replace karna hai: prefix aur suffix ke beech t mein kam se kam ek free char chahiye
        for (int i = 0; i < n; i++) {
            if (pre[i] != INF && suf[i + 1] != -1 && pre[i] < suf[i + 1])
                return true;
        }
        return false;
    }
};