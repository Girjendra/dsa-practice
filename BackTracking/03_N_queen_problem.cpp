/*
The N-Queens puzzle is the problem of placing N queens on an N * N chessboard such that no two queens attack each other. Two queens attack each other if they
are placed in the same row, the same column, or the same diagonal.
Given an integer n representing the number of queens, find all distinct solutions to this puzzle. Each solution should be represented as an array of size n,
where the ith element (1-based indexing) denotes the column position of the queen placed in the ith row.
Note: You may return the solutions in any order.

Examples:
Input: n = 1
Output: [1]
Explanation: Only one queen can be placed in the single cell available.

Input: n = 4
Output: [[2, 4, 1, 3], [3, 1, 4, 2]]
Explanation: There are 2 possible solutions for n = 4.

Input: n = 3
Output: []
Explanation: There are no possible solutions for n = 3.

Constraints:
1 ≤ n ≤ 10
*/
// GFG Problem, solved by my own logic, using backtracking and recursion.
#include <bits/stdc++.h> 
using namespace std;
// TC : O(N! * N) SC : O(N)
class Solution {
public:
    // Checks whether placing a queen at (r, c) is safe.
    bool isSafe(int r, int c, vector<int>& temp) {

        // Check all previously placed queens.
        for(int i = 0; i < temp.size(); i++) {
            int prevCol = temp[i];

            // Check whether both queens are in the same column.
            if(prevCol == c + 1)
                return false;

            // Check whether both queens lie on the same diagonal.
            // Two queens share a diagonal if the absolute difference
            // between their row and column positions is equal.
            if(abs(r - i) == abs(c + 1 - prevCol))
                return false;
        }

        return true;
    }

    // Recursively places queens row by row using backtracking.
    void solve(int r, vector<vector<int>>& ans, vector<int>& temp, int n) {

        // All n queens have been successfully placed.
        if(r == n) {
            ans.push_back(temp);
            return;
        }

        // Try placing a queen in every column of the current row.
        for(int c = 0; c < n; c++) {

            if(isSafe(r, c, temp)) {

                // Place the queen (using 1-based column indexing).
                temp.push_back(c + 1);

                // Move to the next row.
                solve(r + 1, ans, temp, n);

                // Backtrack: remove the queen and try another column.
                temp.pop_back();
            }
        }
    }

    vector<vector<int>> nQueen(int n) {
        vector<vector<int>> ans;
        vector<int> temp;

        // Start placing queens from the first row (0-based indexing).
        solve(0, ans, temp, n);
        return ans;
    }
};










/*
The n-queens puzzle is the problem of placing n queens on an n x n chessboard such that no two queens attack each other.
Given an integer n, return all distinct solutions to the n-queens puzzle. You may return the answer in any order.
Each solution contains a distinct board configuration of the n-queens' placement, where 'Q' and '.' both indicate a queen
and an empty space, respectively.


Example 1:
Input: n = 4
Output: [[".Q..","...Q","Q...","..Q."],["..Q.","Q...","...Q",".Q.."]]
Explanation: There exist two distinct solutions to the 4-queens puzzle as shown above

Example 2:
Input: n = 1
Output: [["Q"]]

Constraints:
1 <= n <= 9
*/
// Leetcode Problem, solved by my own logic, using backtracking and recursion.
#include<iostream>
using namespace std;
// TC : O(N! * N) SC : O(N)
class Solution {
public:
    // Checks whether placing a queen at (r, c) is safe.
    bool isSafe(int r, int c, int n, vector<string>& temp) {
        int i = r, j = c;

        // Check the upper-left diagonal.
        while(i >= 0 && j >= 0) {
            if(temp[i][j] == 'Q')
                return false;

            i--, j--;
        }

        // Check the upper-right diagonal.
        i = r, j = c;
        while(i >= 0 && j < n) {
            if(temp[i][j] == 'Q')
                return false;

            i--, j++;
        }

        // Check the same column above the current position.
        i = r;
        while(i >= 0) {
            if(temp[i][c] == 'Q')
                return false;

            i--;
        }

        // No attacking queen found, so the position is safe.
        return true;
    }

    // Recursively places queens row by row using backtracking.
    void solve(int r, vector<vector<string>>& ans, vector<string>& temp, int n) {

        // All n queens have been successfully placed.
        if(r == n) {
            ans.push_back(temp);
            return;
        }

        // Try placing a queen in every column of the current row.
        for(int c = 0; c < n; c++) {

            if(isSafe(r, c, n, temp)) {

                // Place the queen at the current position.
                temp[r][c] = 'Q';

                // Move to the next row.
                solve(r + 1, ans, temp, n);

                // Backtrack: remove the queen to try another position.
                temp[r][c] = '.';
            }
        }
    }

    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> ans;

        // Initialize an empty n x n chessboard.
        vector<string> temp(n, string(n, '.'));

        // Start placing queens from the first row.
        solve(0, ans, temp, n);

        return ans;
    }
};