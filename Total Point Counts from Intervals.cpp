class Solution {
public:
    vector<int> pointCounts(int n, vector<vector<int>>& intervals) {
        vector<long long> diff(n + 1, 0);

        for (auto &it : intervals) {
            int l = it[0];
            int r = it[1];
            int cnt = it[2];

            diff[l] += cnt;
            diff[r + 1] -= cnt;
        }

        vector<int> ans(n);
        long long sum = 0;

        for (int i = 0; i < n; i++) {
            sum += diff[i];
            ans[i] = sum;
        }

        return ans;
    }
};
