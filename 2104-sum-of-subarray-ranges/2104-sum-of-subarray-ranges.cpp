class Solution {
public:
    long long subArrayRanges(vector<int>& a) {
        int n = a.size();
        vector<int> mx, mn;            // monotonic stacks of indices
        mx.reserve(n);
        mn.reserve(n);
        long long res = 0;

        for (int i = 0; i <= n; i++) { // i == n acts as a sentinel to flush stacks
            // max stack: pop while a[top] <= a[i]  (next greater-or-equal on the right)
            while (!mx.empty() && (i == n || a[mx.back()] <= a[i])) {
                int mid = mx.back(); mx.pop_back();
                int l = mx.empty() ? -1 : mx.back();   // previous strictly greater
                res += (long long)a[mid] * (mid - l) * (i - mid);
            }
            mx.push_back(i);

            // min stack: pop while a[top] >= a[i]  (next smaller-or-equal on the right)
            while (!mn.empty() && (i == n || a[mn.back()] >= a[i])) {
                int mid = mn.back(); mn.pop_back();
                int l = mn.empty() ? -1 : mn.back();   // previous strictly smaller
                res -= (long long)a[mid] * (mid - l) * (i - mid);
            }
            mn.push_back(i);
        }
        return res;
    }
};