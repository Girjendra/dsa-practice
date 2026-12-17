/*
You are given an integer array nums.
A subarray is arithmetic if the difference between consecutive elements in the subarray is constant.
You can replace at most one element in nums with any integer. Then, you select an arithmetic subarray from nums.
Return an integer denoting the maximum length of the arithmetic subarray you can select.

Example 1:
Input: nums = [9,7,5,10,1]
Output: 5
Explanation:
Replace nums[3] = 10 with 3. The array becomes [9, 7, 5, 3, 1].
Select the subarray [9, 7, 5, 3, 1], which is arithmetic because consecutive elements have a common difference of -2.

Example 2:
Input: nums = [1,2,6,7]
Output: 3
Explanation:
Replace nums[0] = 1 with -2. The array becomes [-2, 2, 6, 7].
Select the subarray [-2, 2, 6, 7], which is arithmetic because consecutive elements have a common difference of 4.

Constraints:
4 <= nums.length <= 10^5
1 <= nums[i] <= 10^5
*/
// Understood the solution. 
#include<iostream>
#include <algorithm>
#include <vector>
using namespace std;








// TC : O(n), SC : O(n)
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 1), right(n, 1);

        // Longest arithmetic subarray ending at each index.
        for(int i = 1; i < n; i++) {
            left[i] = 2;
            if(i >= 2 && (long long)nums[i] - nums[i - 1] == (long long)nums[i - 1] - nums[i - 2])
                left[i] = left[i - 1] + 1;
        }

        // Longest arithmetic subarray starting at each index.
        for(int i = n - 2; i >= 0; i--) {
            right[i] = 2;
            if(i + 2 < n && (long long)nums[i + 1] - nums[i] == (long long)nums[i + 2] - nums[i + 1])
                right[i] = right[i + 1] + 1;
        }

        int ans = *max_element(left.begin(), left.end());

        // Try replacing each element.
        for(int i = 0; i < n; i++) {

            // Extend an arithmetic subarray from the left.
            if(i > 0)
                ans = max(ans, left[i - 1] + 1);

            // Extend an arithmetic subarray from the right.
            if(i + 1 < n)
                ans = max(ans, right[i + 1] + 1);

            // Try joining both sides through the replaced element.
            if(i > 0 && i + 1 < n) {
                // Calculate the difference that would be needed for the replaced element.
                long long diff = (long long)nums[i + 1] - nums[i - 1];

                if(diff % 2 == 0) {
                    diff /= 2;

                    int leftLen = 1;
                    int rightLen = 1;

                    // Extend left side only if its difference matches.
                    if(i >= 2 && (long long)nums[i - 1] - nums[i - 2] == diff)
                        leftLen = left[i - 1];


                    // Extend right side only if its difference matches.
                    if(i + 2 < n && (long long)nums[i + 2] - nums[i + 1] == diff)
                        rightLen = right[i + 1];

                    ans = max(ans, leftLen + 1 + rightLen);
                }
            }
        }

        return min(ans, n);
    }
};