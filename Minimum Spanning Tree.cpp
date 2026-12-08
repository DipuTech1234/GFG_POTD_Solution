class Solution {
public:
    int primMST(vector<vector<vector<int>>>& adj) {
        int n = adj.size();

        vector<int> vis(n, 0);

        priority_queue<pair<int, int>,
                       vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;

        pq.push({0, 0});

        int sum = 0;

        while (!pq.empty()) {
            auto it = pq.top();
            pq.pop();

            int wt = it.first;
            int node = it.second;

            if (vis[node]) continue;

            vis[node] = 1;
            sum += wt;

            for (auto edge : adj[node]) {
                int adjNode = edge[0];
                int edW = edge[1];

                if (!vis[adjNode]) {
                    pq.push({edW, adjNode});
                }
            }
        }

        return sum;
    }
};
