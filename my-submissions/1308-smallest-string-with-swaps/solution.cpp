class Solution {
public:
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }

    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra != rb) parent[ra] = rb;
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;

        // 1. Connect swappable indices into components
        for (auto& p : pairs) {
            unite(p[0], p[1]);
        }

        // 2. Group characters by their component root
        vector<vector<char>> groups(n);
        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(s[i]);
        }

        // 3. Sort each group descending so smallest char is at back()
        for (int i = 0; i < n; i++) {
            if (!groups[i].empty()) {
                sort(groups[i].rbegin(), groups[i].rend());
            }
        }

        // 4. Reconstruct lexicographically smallest string
        for (int i = 0; i < n; i++) {
            int root = find(i);
            s[i] = groups[root].back();
            groups[root].pop_back();
        }

        return s;
    }
};
