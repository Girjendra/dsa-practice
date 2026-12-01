/*
An ugly number is a positive integer that is divisible by a, b, or c.
Given four integers n, a, b, and c, return the nth ugly number.

Example 1:
Input: n = 3, a = 2, b = 3, c = 5
Output: 4
Explanation: The ugly numbers are 2, 3, 4, 5, 6, 8, 9, 10... The 3rd is 4.

Example 2:
Input: n = 4, a = 2, b = 3, c = 4
Output: 6
Explanation: The ugly numbers are 2, 3, 4, 6, 8, 9, 10, 12... The 4th is 6.

Example 3:
Input: n = 5, a = 2, b = 11, c = 13
Output: 10
Explanation: The ugly numbers are 2, 4, 6, 8, 10, 11, 12, 13... The 5th is 10.

Constraints:
1 <= n, a, b, c <= 10^9
1 <= a * b * c <= 10^18
It is guaranteed that the result will be in range [1, 2 * 10^9].
*/
// First two solutions are solved by my own, last one is taken from leetcode discuss section and did not understand it completely, will try to understand it later;
#include<iostream>
#include<algorithm>
using namespace std;






// TC = O(n), SC = O(1)
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long count = min({a, b, c});
        
        while(n) {
            if((count % a) == 0 || (count % b) == 0 || (count % c) == 0)
                n--; 
            
            count++;
        }

        return count-1;
    }
};







// TC = O(n), SC = O(1)
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ac = a, bc = b, cc = c;
        n--;
        while(n) {
            if(ac <= bc && ac <= cc) {
                if(ac == bc)
                    bc += b;
                if(ac == cc)
                    cc += c;

                ac += a;
            }
            else if(bc <= ac && bc <= cc) {
                if(bc == ac)
                    ac += a;
                if(bc == cc)
                    cc += c;

                bc += b;
            }
            else {
                if(cc == ac)
                    ac += a;
                if(cc == bc)
                    bc += b;
                    
                cc += c;
            }

            n--;
        }

        return min({ac, bc, cc});
    }
};









// TC = O(log(max(a, b, c) + log(2e9)) SC = O(1)
class Solution {
public:
    long long lcm(long long a, long long b) {
        return (a / gcd(a, b)) * b;
    }

    long long gcd(long long a, long long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long bc = lcm(b, c);
        long long ac = lcm(a, c);
        long long abc = lcm(ab, c);

        auto count = [&](long long x) {
            return x / a + x / b + x / c
                - x / ab - x / bc - x / ac
                + x / abc;
        };

        long long low = 1, high = 2e9;

        while(low < high) {
            long long mid = low + (high - low) / 2;

            if(count(mid) >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return (int)low;
    }
};