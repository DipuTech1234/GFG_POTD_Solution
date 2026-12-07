class Solution {
public:
    int findCheapestCost(int V, vector<vector<int>>& edges, int src, int dst, int k) {
        const int INF = 1e9;
        vector<int> dp(V, INF);

        dp[src] = 0;

        for (int i = 0; i <= k; i++) {
            vector<int> temp = dp;

            for (auto &e : edges) {
                int u = e[0];
                int v = e[1];
                int w = e[2];

                if (dp[u] != INF) {
                    temp[v] = min(temp[v], dp[u] + w);
                }
            }

            dp = temp;
        }

        return dp[dst] == INF ? -1 : dp[dst];
    }
};
