
class Solution {
public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> indegree(n, 0);
        vector<bool> visited(n, false);

        for (int i = 0; i < n; i++) {
            for (int v : adj[i]) {
                indegree[v]++;
            }
        }

        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        int ans = -1;

        for (int i = 0; i < n; i++) {
            if (indegree[i] > 0 && !visited[i]) {
                int cnt = 0;
                int u = i;

                while (!visited[u]) {
                    visited[u] = true;
                    cnt++;
                    u = adj[u][0];
                }

                ans = max(ans, cnt);
            }
        }

        return ans;
    }
};
