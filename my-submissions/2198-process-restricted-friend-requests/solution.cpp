class DSU {
    vector<int> parent, rank_;
public:
    DSU(int n) : parent(n), rank_(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }
    
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }
    
    void unite(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        if (rx == ry) return;
        
        if (rank_[rx] < rank_[ry]) {
            parent[rx] = ry;
        } else if (rank_[rx] > rank_[ry]) {
            parent[ry] = rx;
        } else {
            parent[ry] = rx;
            rank_[rx]++;
        }
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);
        vector<bool> result;
        result.reserve(requests.size());
        
        for (const auto& req : requests) {
            int rootU = dsu.find(req[0]);
            int rootV = dsu.find(req[1]);
            
            // Already in the same friend group
            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }
            
            // Check if merging rootU and rootV violates any restriction
            bool canConnect = true;
            for (const auto& res : restrictions) {
                int rootX = dsu.find(res[0]);
                int rootY = dsu.find(res[1]);
                
                if ((rootX == rootU && rootY == rootV) || (rootX == rootV && rootY == rootU)) {
                    canConnect = false;
                    break;
                }
            }
            
            if (canConnect) {
                dsu.unite(rootU, rootV);
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }
        
        return result;
    }
};
