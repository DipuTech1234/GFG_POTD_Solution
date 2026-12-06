class Solution {
public:
    vector<vector<int>> findAncestors(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<vector<int>> ans(n);

        for (int i = 0; i < n; i++) {
            vector<bool> vis(n, false);
            stack<int> st;

            for (int v : adj[i]) {
                st.push(v);
            }

            while (!st.empty()) {
                int u = st.top();
                st.pop();

                if (vis[u]) continue;

                vis[u] = true;
                ans[u].push_back(i);

                for (int v : adj[u]) {
                    st.push(v);
                }
            }
        }

        return ans;
    }
};
