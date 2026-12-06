class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
       unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outMinusIn;

        // 1. Build directed graph and track (outDegree - inDegree)
        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outMinusIn[u]++;
            outMinusIn[v]--;
        }

        // 2. Find the start node (default to pairs[0][0] for Eulerian circuit)
        int startNode = pairs[0][0];
        for (const auto& [node, diff] : outMinusIn) {
            if (diff == 1) {
                startNode = node;
                break;
            }
        }

        // 3. Hierholzer's Algorithm (iterative stack avoids recursion limit)
        vector<int> path;
        vector<int> st = {startNode};

        while (!st.empty()) {
            int u = st.back();
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        // 4. Reverse post-order path and convert into pairs
        reverse(path.begin(), path.end());
        vector<vector<int>> result;
        result.reserve(pairs.size());

        for (int i = 1; i < path.size(); i++) {
            result.push_back({path[i - 1], path[i]});
        }

        return result; 
    }
};
