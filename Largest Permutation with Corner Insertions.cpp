class Solution {
public:
    vector<int> largestPermutation(vector<int>& arr) {
        deque<int> dq;
        int firstDiff = 0;

        for (int x : arr) {
            if (dq.empty()) {
                dq.push_back(x);
            }
            else if (x > dq.front()) {
                dq.push_front(x);

                if (x != dq[1]) {
                    firstDiff = 1;
                }
            }
            else if (x < dq.front()) {
                dq.push_back(x);

                if (firstDiff == 0) {
                    firstDiff = 1;
                }
            }
            else {
                if (firstDiff > 0) {
                    dq.push_front(x);
                }
                else {
                    dq.push_back(x);

                    if (firstDiff == 0 && dq.front() != x) {
                        firstDiff = 1;
                    }
                }
            }
        }

        return vector<int>(dq.begin(), dq.end());
    }
};
