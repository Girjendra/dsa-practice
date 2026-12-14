/*
A farmer has a rectangular grid of land with m rows and n columns that can be divided into unit cells. Each cell is either fertile (represented by a 1) or barren
(represented by a 0). All cells outside the grid are considered barren.
A pyramidal plot of land can be defined as a set of cells with the following criteria:
The number of cells in the set has to be greater than 1 and all cells must be fertile.
The apex of a pyramid is the topmost cell of the pyramid. The height of a pyramid is the number of rows it covers. Let (r, c) be the apex of the pyramid, and its
height be h. Then, the plot comprises of cells (i, j) where r <= i <= r + h - 1 and c - (i - r) <= j <= c + (i - r).
An inverse pyramidal plot of land can be defined as a set of cells with similar criteria:

The number of cells in the set has to be greater than 1 and all cells must be fertile.
The apex of an inverse pyramid is the bottommost cell of the inverse pyramid. The height of an inverse pyramid is the number of rows it covers. Let (r, c) be the
apex of the pyramid, and its height be h. Then, the plot comprises of cells (i, j) where r - h + 1 <= i <= r and c - (r - i) <= j <= c + (r - i).
Some examples of valid and invalid pyramidal (and inverse pyramidal) plots are shown below. Black cells indicate fertile cells.
Given a 0-indexed m x n binary matrix grid representing the farmland, return the total number of pyramidal and inverse pyramidal plots that can be found in grid.

Example 1:
Input: grid = [[0,1,1,0],[1,1,1,1]]
Output: 2
Explanation: The 2 possible pyramidal plots are shown in blue and red respectively.
There are no inverse pyramidal plots in this grid. 
Hence total number of pyramidal and inverse pyramidal plots is 2 + 0 = 2.

Example 2:
Input: grid = [[1,1,1],[1,1,1]]
Output: 2
Explanation: The pyramidal plot is shown in blue, and the inverse pyramidal plot is shown in red. 
Hence the total number of plots is 1 + 1 = 2.
Example 3:

Input: grid = [[1,1,1,1,0],[1,1,1,1,1],[1,1,1,1,1],[0,1,0,0,1]]
Output: 13
Explanation: There are 7 pyramidal plots, 3 of which are shown in the 2nd and 3rd figures.
There are 6 inverse pyramidal plots, 2 of which are shown in the last figure.
The total number of plots is 7 + 6 = 13.

Constraints:
m == grid.length
n == grid[i].length
1 <= m, n <= 1000
1 <= m * n <= 105
grid[i][j] is either 0 or 1.
*/
// First approach almost solved by my own. and did not understand the second approach properly. 
#include<iostream>
#include <vector>
#include <algorithm>
using namespace std;









// TC : O(m*n*min(m,n)^2) SC : O(1) 
class Solution {
public:
    bool isSafeheight(int i, int j, int h, int m, int n) {
        if(i + h - 1 >= m)
            return false;

        if(j - (h - 1) < 0 || j + (h - 1) >= n)
            return false;

        return true;
    }

    bool isFertile(int i, int j, int h, int m, int n, vector<vector<int>>& grid) {
        int left = j - (h - 1);
        int right = j + (h - 1);

        for(int c = left; c <= right; c++)
            if(grid[i + h - 1][c] == 0)
                return false;

        return true;
    }

    bool isSafeheightInverse(int i, int j, int h, int m, int n) {
        if(i - h + 1 < 0)
            return false;

        if(j - (h - 1) < 0 || j + (h - 1) >= n)
            return false;

        return true;
    }

    bool isFertileInverse(int i, int j, int h, vector<vector<int>>& grid) {
        int left = j - (h - 1);
        int right = j + (h - 1);

        for(int c = left; c <= right; c++)
            if(grid[i - h + 1][c] == 0)
                return false;

        return true;
    }

    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int ans = 0;
        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                if(grid[i][j] == 0)
                    continue;

                int height = 2;
                while(isSafeheight(i, j, height, m, n)) {
                    if(isFertile(i, j, height, m, n, grid)) {
                        ans++;
                        height++;
                    }
                    else
                        break;
                }
            }
        }
        
         // Count inverse pyramids
        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                if(grid[i][j] == 0)
                    continue;

                int height = 2;

                while(isSafeheightInverse(i, j, height, m, n)) {
                    if(isFertileInverse(i, j, height, grid)) {
                        ans++;
                        height++;
                    }
                    else
                        break;
                }
            }
        }

        return ans;
    }
};









// TX : O(m*n) SC : O(m*n)
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int ans = 0;

        vector<vector<int>> dp(m, vector<int>(n, 0));

        // Count normal pyramids (bottom to top)
        for(int i = m - 1; i >= 0; i--) {
            for(int j = 0; j < n; j++) {
                if(grid[i][j] == 0)
                    continue;

                if(i + 1 < m && j - 1 >= 0 && j + 1 < n) {
                    dp[i][j] = 1 + min({
                        dp[i + 1][j - 1],
                        dp[i + 1][j],
                        dp[i + 1][j + 1]
                    });
                }

                ans += dp[i][j] - 1;
            }
        }

        // Count inverse pyramids (top to bottom)
        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                if(grid[i][j] == 0)
                    continue;

                if(i - 1 >= 0 && j - 1 >= 0 && j + 1 < n) {
                    dp[i][j] = 1 + min({
                        dp[i - 1][j - 1],
                        dp[i - 1][j],
                        dp[i - 1][j + 1]
                    });
                }

                ans += dp[i][j] - 1;
            }
        }

        return ans;
    }
};