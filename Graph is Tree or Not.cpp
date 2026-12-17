class Solution {
public:
    bool isTree(int V, vector<vector<int>>& edges) {
        vector<int> parent(V), sz(V, 1);

        for (int i = 0; i < V; i++)
            parent[i] = i;

        function<int(int)> find = [&](int x) {
            if (parent[x] != x)
                parent[x] = find(parent[x]);
            return parent[x];
        };

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            int pu = find(u);
            int pv = find(v);

            if (pu == pv)
                return false;

            if (sz[pu] < sz[pv])
                swap(pu, pv);

            parent[pv] = pu;
            sz[pu] += sz[pv];
        }

        int root = find(0);

        for (int i = 1; i < V; i++) {
            if (find(i) != root)
                return false;
        }

        return true;
    }
};
