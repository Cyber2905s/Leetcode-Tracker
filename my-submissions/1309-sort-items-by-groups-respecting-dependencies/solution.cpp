class Solution {
    // Standard Kahn's Topological Sort helper
    vector<int> topoSort(int nodes, vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        for (int i = 0; i < nodes; i++) {
            if (indegree[i] == 0) q.push(i);
        }

        vector<int> order;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);

            for (int next : adj[curr]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        return (order.size() == nodes) ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Give each ungrouped item (-1) its own unique group ID
        int totalGroups = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // 2. Build Item Graph and Group Graph
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int curr = 0; curr < n; curr++) {
            for (int prev : beforeItems[curr]) {
                // Item dependency: prev -> curr
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                // Group dependency (only when items belong to different groups)
                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        // 3. Topologically sort both groups and items
        vector<int> groupOrder = topoSort(totalGroups, groupAdj, groupIndegree);
        vector<int> itemOrder = topoSort(n, itemAdj, itemIndegree);

        if (groupOrder.empty() || itemOrder.empty()) {
            return {};
        }

        // 4. Bucket sorted items by group, then output in groupOrder
        vector<vector<int>> groupedItems(totalGroups);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                result.push_back(item);
            }
        }

        return result;
    }
};
