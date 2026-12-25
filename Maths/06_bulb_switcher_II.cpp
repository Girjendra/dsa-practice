/*
There is a room with n bulbs labeled from 1 to n that all are turned on initially, and four buttons on the wall. Each of the four buttons has a
different functionality where:

Button 1: Flips the status of all the bulbs.
Button 2: Flips the status of all the bulbs with even labels (i.e., 2, 4, ...).
Button 3: Flips the status of all the bulbs with odd labels (i.e., 1, 3, ...).
Button 4: Flips the status of all the bulbs with a label j = 3k + 1 where k = 0, 1, 2, ... (i.e., 1, 4, 7, 10, ...).
You must make exactly presses button presses in total. For each press, you may pick any of the four buttons to press.

Given the two integers n and presses, return the number of different possible statuses after performing all presses button presses.

Example 1:
Input: n = 1, presses = 1
Output: 2
Explanation: Status can be:
- [off] by pressing button 1
- [on] by pressing button 2

Example 2:
Input: n = 2, presses = 1
Output: 3
Explanation: Status can be:
- [off, off] by pressing button 1
- [on, off] by pressing button 2
- [off, on] by pressing button 3

Example 3:
Input: n = 3, presses = 1
Output: 4
Explanation: Status can be:
- [off, off, off] by pressing button 1
- [on, off, on] by pressing button 2
- [off, on, off] by pressing button 3
- [off, on, on] by pressing button 4

Constraints:
1 <= n <= 1000
0 <= presses <= 1000
*/
// Understood the first approach and no idea about the second approach. 
#include<iostream>
#include <set>
#include <unordered_set>
using namespace std;









// TC : O(4^presses * n) SC: O(4^presses * n)
class Solution {
public:
    unordered_set<string> st;

    void solve(string s, int presses) {
        if(presses == 0) {
            st.insert(s);
            return;
        }

        string temp = s;

        // Button 1: Flip all bulbs
        for(int i = 0; i < s.size(); i++)
            temp[i] = (temp[i] == '1' ? '0' : '1');
        solve(temp, presses - 1);

        temp = s;

        // Button 2: Flip even-labelled bulbs
        for(int i = 1; i < s.size(); i += 2)
            temp[i] = (temp[i] == '1' ? '0' : '1');
        solve(temp, presses - 1);

        temp = s;

        // Button 3: Flip odd-labelled bulbs
        for(int i = 0; i < s.size(); i += 2)
            temp[i] = (temp[i] == '1' ? '0' : '1');
        solve(temp, presses - 1);

        temp = s;

        // Button 4: Flip bulbs at positions 1, 4, 7, ...
        for(int i = 0; i < s.size(); i += 3)
            temp[i] = (temp[i] == '1' ? '0' : '1');
        solve(temp, presses - 1);
    }

    int flipLights(int n, int presses) {
        string s(n, '1');
        solve(s, presses);

        return st.size();
    }
};












// TC : O(16 * n) SC: O(16 * n)
class Solution {
public:
    int flipLights(int n, int presses) {
        set<string> st;
        for(int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if(cnt > presses || (presses - cnt) % 2 != 0)
                continue;

            string s(n, '1');

            for(int i = 0; i < n; i++) {
                int pos = i + 1;
                int flips = 0;

                if(mask & 1) flips++;
                if((mask & 2) && pos % 2 == 0) flips++;
                if((mask & 4) && pos % 2 == 1) flips++;
                if((mask & 8) && (pos - 1) % 3 == 0) flips++;

                if(flips % 2)
                    s[i] = '0';
            }

            st.insert(s);
        }

        return st.size();
    }
};