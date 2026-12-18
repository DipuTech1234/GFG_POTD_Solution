class Solution {
public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {
        int n = adj.size();

        // Convert 1-based vertices to 0-based indices
        src--;
        dest--;

        if (src < 0 || src >= n || dest < 0 || dest >= n)
            return {-1};

        const long long INF = 1e18;

        vector<vector<pair<int, int>>> graph(n);

        // Build graph
        for (int u = 0; u < n; u++) {
            for (auto &e : adj[u]) {
                if (e.size() < 2) continue;

                int v = e[0] - 1;
                int w = e[1];

                if (v >= 0 && v < n && w > 0) {
                    graph[u].push_back({v, w});
                }
            }
        }

        // Dijkstra from destination
        vector<long long> dist(n, INF);

        priority_queue<
            pair<long long, int>,
            vector<pair<long long, int>>,
            greater<pair<long long, int>>
        > pq;

        dist[dest] = 0;
        pq.push({0, dest});

        while (!pq.empty()) {
            long long d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d != dist[u]) continue;

            for (auto &e : graph[u]) {
                int v = e.first;
                int w = e.second;

                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[src] == INF)
            return {-1};

        // Find lexicographically smallest shortest path
        vector<int> ans;
        int u = src;

        ans.push_back(u + 1);

        while (u != dest) {
            int next = -1;

            for (auto &e : graph[u]) {
                int v = e.first;
                int w = e.second;

                if (dist[v] != INF && dist[u] == dist[v] + w) {
                    if (next == -1 || v < next) {
                        next = v;
                    }
                }
            }

            if (next == -1)
                return {-1};

            u = next;
            ans.push_back(u + 1);
        }

        return ans;
    }
};
