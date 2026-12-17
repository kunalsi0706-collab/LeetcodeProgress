
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> L(n, 2), R(n, 2);

        L[0] = 1;
        R[n - 1] = 1;

        // Longest arithmetic subarray ending at i
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            }
        }

        // Longest arithmetic subarray starting at i
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            }
        }

        // Change first or last element
        int ans = max(L[n - 2], R[1]) + 1;

        // Try changing every middle element
        for (int i = 1; i < n - 1; i++) {

            // Extend only the left or right side
            ans = max(ans, L[i - 1] + 1);
            ans = max(ans, R[i + 1] + 1);

            // Try joining both sides
            int diff = nums[i + 1] - nums[i - 1];

            if (diff % 2 == 0) {
                diff /= 2;

                int left = 1;
                int right = 1;

                // Can we extend the left arithmetic run?
                if (i > 1 &&
                    nums[i - 1] - nums[i - 2] == diff) {
                    left = L[i - 1];
                }

                // Can we extend the right arithmetic run?
                if (i + 2 < n &&
                    nums[i + 2] - nums[i + 1] == diff) {
                    right = R[i + 1];
                }

                ans = max(ans, left + 1 + right);
            }
        }

        return ans;
    }
};
