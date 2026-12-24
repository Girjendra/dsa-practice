/*
There are n bulbs that are initially off. You first turn on all the bulbs, then you turn off every second bulb.
On the third round, you toggle every third bulb (turning on if it's off or turning off if it's on). For the ith round, you toggle every i bulb.
For the nth round, you only toggle the last bulb.
Return the number of bulbs that are on after n rounds.

Example 1:
Input: n = 3
Output: 1
Explanation: At first, the three bulbs are [off, off, off].
After the first round, the three bulbs are [on, on, on].
After the second round, the three bulbs are [on, off, on].
After the third round, the three bulbs are [on, off, off]. 
So you should return 1 because there is only one bulb is on.

Example 2:
Input: n = 0
Output: 0

Example 3:
Input: n = 1
Output: 1

Constraints:
0 <= n <= 10^9
*/
//  First approach solved by me and understood the second approach. 
#include<iostream>
#include <vector>
#include <cmath>
using namespace std;











// TC : O(n * log(n)) SC: O(n)
class Solution {
public:
    int bulbSwitch(int n) {
        vector<bool> bulbs(n, false);
        for(int i = 1; i <= n; i++)
            for(int j = i; j <= n; j += i)
                bulbs[j - 1] = !bulbs[j - 1];

        int ans = 0;
        for(bool bulb : bulbs)
            if(bulb)
                ans++;

        return ans;
    }
};











// TC : O(1) SC: O(1)
class Solution {
public:
    int bulbSwitch(int n) {
        return sqrt(n);
    }
};