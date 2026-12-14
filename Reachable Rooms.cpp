
class Solution {
public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> adj(n + 1), rev(n + 1);

        for (auto &e : gates) {
            adj[e[0]].push_back(e[1]);
            rev[e[1]].push_back(e[0]);
        }

        vector<bool> vis(n + 1, false);
        vector<int> order;

        function<void(int)> dfs1 = [&](int u) {
            vis[u] = true;
            for (int v : adj[u]) {
                if (!vis[v])
                    dfs1(v);
            }
            order.push_back(u);
        };

        for (int i = 1; i <= n; i++) {
            if (!vis[i])
                dfs1(i);
        }

        fill(vis.begin(), vis.end(), false);

        vector<int> comp(n + 1, -1);
        vector<int> sz;
        int cnt = 0;

        function<void(int)> dfs2 = [&](int u) {
            vis[u] = true;
            comp[u] = cnt;
            sz[cnt]++;

            for (int v : rev[u]) {
                if (!vis[v])
                    dfs2(v);
            }
        };

        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            if (!vis[u]) {
                sz.push_back(0);
                dfs2(u);
                cnt++;
            }
        }

        vector<int> out(cnt, 0);

        for (auto &e : gates) {
            int u = comp[e[0]];
            int v = comp[e[1]];

            if (u != v)
                out[u]++;
        }

        int ans = 0;
        int sinkCount = 0;

        for (int i = 0; i < cnt; i++) {
            if (out[i] == 0) {
                sinkCount++;
                ans = sz[i];
            }
        }

        return (sinkCount == 1) ? ans : 0;
    }
};
