class Solution {
    string a, b;
    int n, m;
    signed char memo[41][41][2000];

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;
        signed char &r = memo[i][j][diff + 1000];
        if (r != -1) return r;

        bool res = false;
        if (diff == 0) {
            if (i < n && isdigit(a[i])) {
                int v = 0;
                for (int k = i; k < n && k < i + 3 && isdigit(a[k]); k++) {
                    v = v * 10 + (a[k] - '0');
                    if (dfs(k + 1, j, v)) { res = true; break; }
                }
            } else if (j < m && isdigit(b[j])) {
                int v = 0;
                for (int k = j; k < m && k < j + 3 && isdigit(b[k]); k++) {
                    v = v * 10 + (b[k] - '0');
                    if (dfs(i, k + 1, -v)) { res = true; break; }
                }
            } else if (i < n && j < m && a[i] == b[j]) {
                res = dfs(i + 1, j + 1, 0);
            }
        } else if (diff > 0) {
            if (j < m) {
                if (isdigit(b[j])) {
                    int v = 0;
                    for (int k = j; k < m && k < j + 3 && isdigit(b[k]); k++) {
                        v = v * 10 + (b[k] - '0');
                        if (dfs(i, k + 1, diff - v)) { res = true; break; }
                    }
                } else {
                    res = dfs(i, j + 1, diff - 1);
                }
            }
        } else { // diff < 0
            if (i < n) {
                if (isdigit(a[i])) {
                    int v = 0;
                    for (int k = i; k < n && k < i + 3 && isdigit(a[k]); k++) {
                        v = v * 10 + (a[k] - '0');
                        if (dfs(k + 1, j, diff + v)) { res = true; break; }
                    }
                } else {
                    res = dfs(i + 1, j, diff + 1);
                }
            }
        }
        return r = res;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1; b = s2;
        n = a.size(); m = b.size();
        memset(memo, -1, sizeof(memo));
        return dfs(0, 0, 0);
    }
};