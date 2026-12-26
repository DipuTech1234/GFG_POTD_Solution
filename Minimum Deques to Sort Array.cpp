class Solution {
public:
    int minDeques(vector<int>& arr) {
        int n = arr.size();

        vector<int> v = arr;
        sort(v.begin(), v.end());

        set<int> st;
        vector<pair<int, int>> intervals;

        for (int x : arr) {
            int r = lower_bound(v.begin(), v.end(), x) - v.begin();

            auto it = st.lower_bound(r);

            if (it != st.end() && it != st.begin()) {
                int hi = *it;
                int lo = *prev(it);

                intervals.push_back({lo, hi});
            }

            st.insert(r);
        }

        sort(intervals.begin(), intervals.end(),
             [](const pair<int, int>& a, const pair<int, int>& b) {
                 return a.second < b.second;
             });

        int ans = 1;
        int lastCut = -1;

        for (auto &p : intervals) {
            int lo = p.first;
            int hi = p.second;

            if (lastCut < lo) {
                ans++;
                lastCut = hi - 1;
            }
        }

        return ans;
    }
};
