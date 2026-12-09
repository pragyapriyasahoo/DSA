class Solution {
public:
    int largestSumAfterKNegations(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        for (int i = 0; i < nums.size() && k > 0 && nums[i] < 0; i++) {
            nums[i] = -nums[i];
            k--;
        }
        int totalSum = accumulate(nums.begin(), nums.end(), 0);
        if (k % 2 == 1) {
            int minVal = *min_element(nums.begin(), nums.end());
            totalSum -= 2 * minVal;
        }
        return totalSum;
    }
};