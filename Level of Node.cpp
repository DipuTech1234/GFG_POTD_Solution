class Solution {
public:
    int nodeLevel(vector<vector<int>>& adj, int x) {
        int n = adj.size();
        vector<int> vis(n, 0);
        queue<pair<int, int>> q;

        q.push({0, 0});
        vis[0] = 1;

        while (!q.empty()) {
            int node = q.front().first;
            int level = q.front().second;
            q.pop();

            if (node == x)
                return level;

            for (int it : adj[node]) {
                if (!vis[it]) {
                    vis[it] = 1;
                    q.push({it, level + 1});
                }
            }
        }

        return -1;
    }
};
