class Solution {
public:
    void dfs(int node, vector<vector<int>>& adj,
             vector<bool>& vis, stack<int>& st) {
        vis[node] = true;

        for (int v : adj[node]) {
            if (!vis[v]) {
                dfs(v, adj, vis, st);
            }
        }

        st.push(node);
    }

    void dfs2(int node, vector<vector<int>>& rev,
              vector<bool>& vis) {
        vis[node] = true;

        for (int v : rev[node]) {
            if (!vis[v]) {
                dfs2(v, rev, vis);
            }
        }
    }

    int countSCC(vector<vector<int>>& adj) {
        int n = adj.size();

        vector<bool> vis(n, false);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                dfs(i, adj, vis, st);
            }
        }

        vector<vector<int>> rev(n);

        for (int i = 0; i < n; i++) {
            for (int v : adj[i]) {
                rev[v].push_back(i);
            }
        }

        fill(vis.begin(), vis.end(), false);

        int count = 0;

        while (!st.empty()) {
            int node = st.top();
            st.pop();

            if (!vis[node]) {
                dfs2(node, rev, vis);
                count++;
            }
        }

        return count;
    }
};
