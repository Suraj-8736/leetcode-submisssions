class Solution {
    unordered_set<string> res;
    string s;
    int n;

    void dfs(int i, int openRem, int closeRem, int bal, string& cur) {
        if (i == n) {
            if (openRem == 0 && closeRem == 0 && bal == 0) res.insert(cur);
            return;
        }
        char c = s[i];

        // Option 1: is parenthesis ko hata do
        if (c == '(' && openRem > 0)
            dfs(i + 1, openRem - 1, closeRem, bal, cur);
        else if (c == ')' && closeRem > 0)
            dfs(i + 1, openRem, closeRem - 1, bal, cur);

        // Option 2: rakho
        cur.push_back(c);
        if (c == '(') {
            dfs(i + 1, openRem, closeRem, bal + 1, cur);
        } else if (c == ')') {
            if (bal > 0) dfs(i + 1, openRem, closeRem, bal - 1, cur);
        } else {
            dfs(i + 1, openRem, closeRem, bal, cur);
        }
        cur.pop_back();
    }

public:
    vector<string> removeInvalidParentheses(string str) {
        s = str;
        n = s.size();

        int open = 0, openRem = 0, closeRem = 0;
        for (char c : s) {
            if (c == '(') open++;
            else if (c == ')') {
                if (open > 0) open--;
                else closeRem++;
            }
        }
        openRem = open;

        string cur;
        dfs(0, openRem, closeRem, 0, cur);
        return vector<string>(res.begin(), res.end());
    }
};