class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degree;

        // Build graph
        for (auto &p : pairs) {
            adj[p[0]].push_back(p[1]);

            degree[p[0]]++;
            degree[p[1]]--;
        }

        // Find starting node
        int start = pairs[0][0];

        for (auto &it : degree) {
            if (it.second == 1) {
                start = it.first;
                break;
            }
        }

        // Hierholzer's Algorithm
        vector<int> path;

        function<void(int)> dfs = [&](int node) {
            while (!adj[node].empty()) {
                int next = adj[node].back();
                adj[node].pop_back();

                dfs(next);
            }

            path.push_back(node);
        };

        dfs(start);

        // Reverse path
        reverse(path.begin(), path.end());

        // Convert path into pairs
        vector<vector<int>> ans;

        for (int i = 0; i < path.size() - 1; i++) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};