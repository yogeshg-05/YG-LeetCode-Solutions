class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degree;
        adj.reserve(pairs.size());
        degree.reserve(pairs.size());

        for (const auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            degree[p[0]]++;
            degree[p[1]]--;
        }

        int startNode = pairs[0][0];
        for (const auto& [node, deg] : degree) {
            if (deg == 1) {
                startNode = node;
                break;
            }
        }

        vector<int> path;
        path.reserve(pairs.size() + 1);
        vector<int> stk;
        stk.push_back(startNode);

        while (!stk.empty()) {
            int u = stk.back();
            auto it = adj.find(u);
            if (it != adj.end() && !it->second.empty()) {
                int v = it->second.back();
                it->second.pop_back();
                stk.push_back(v);
            } else {
                path.push_back(u);
                stk.pop_back();
            }
        }

        vector<vector<int>> result;
        result.reserve(pairs.size());
        for (int i = path.size() - 1; i > 0; --i) {
            result.push_back({path[i], path[i - 1]});
        }

        return result;
    }
};