class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        stack<int> highs, lows;
        long long ans = 0;

        for (int r = 0; r <= n; ++r) {
            while (!highs.empty() && (r == n || nums[highs.top()] <= nums[r])) {
                int i = highs.top();
                highs.pop();
                int left = highs.empty() ? -1 : highs.top();
                ans += 1LL * nums[i] * (i - left) * (r - i);
            }

            while (!lows.empty() && (r == n || nums[lows.top()] >= nums[r])) {
                int i = lows.top();
                lows.pop();
                int left = lows.empty() ? -1 : lows.top();
                ans -= 1LL * nums[i] * (i - left) * (r - i);
            }

            if (r < n) {
                highs.push(r);
                lows.push(r);
            }
        }
        return ans;
    }
};