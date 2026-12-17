/*
You are given an integer array nums.
You are allowed to replace at most one element in the array with any other integer value of your choice.
Return the length of the longest non-decreasing subarray that can be obtained after performing at most one replacement.
An array is said to be non-decreasing if each element is greater than or equal to its previous one (if it exists).
Example 1:
Input: nums = [1,2,3,1,2]

Output: 4
Explanation:
Replacing nums[3] = 1 with 3 gives the array [1, 2, 3, 3, 2].
The longest non-decreasing subarray is [1, 2, 3, 3], which has a length of 4.

Example 2:
Input: nums = [2,2,2,2,2]
Output: 5
Explanation:
All elements in nums are equal, so it is already non-decreasing and the entire nums forms a subarray of length 5.

Constraints:
1 <= nums.length <= 10^5
-109 <= nums[i] <= 10^9​​​​​​​
*/
// Understood the solution.
#include<iostream>
#include <vector>
#include <algorithm>
using namespace std;







// TC : O(n), SC: O(1)
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> left(n, 1), right(n, 1);

        // Longest non-decreasing subarray ending at i.
        for(int i = 1; i < n; i++)
            if(nums[i] >= nums[i - 1])
                left[i] = left[i - 1] + 1;

        // Longest non-decreasing subarray starting at i.
        for(int i = n - 2; i >= 0; i--)
            if(nums[i] <= nums[i + 1])
                right[i] = right[i + 1] + 1;


        int ans = *max_element(left.begin(), left.end());

        // Try replacing each element.
        for(int i = 0; i < n; i++) {
            if(i > 0)
                ans = max(ans, left[i - 1] + 1);

            if(i + 1 < n)
                ans = max(ans, right[i + 1] + 1);

            if(i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1])
                ans = max(ans, left[i - 1] + 1 + right[i + 1]);
        }

        return min(ans, n);
    }
};