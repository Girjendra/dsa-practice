/*
You are given a string s, and an array of pairs of indices in the string pairs where pairs[i] = [a, b] indicates 2 indices(0-indexed) of the string.
You can swap the characters at any pair of indices in the given pairs any number of times.
Return the lexicographically smallest string that s can be changed to after using the swaps.

Example 1:
Input: s = "dcab", pairs = [[0,3],[1,2]]
Output: "bacd"
Explaination: 
Swap s[0] and s[3], s = "bcad"
Swap s[1] and s[2], s = "bacd"

Example 2:
Input: s = "dcab", pairs = [[0,3],[1,2],[0,2]]
Output: "abcd"
Explaination: 
Swap s[0] and s[3], s = "bcad"
Swap s[0] and s[2], s = "acbd"
Swap s[1] and s[2], s = "abcd"

Example 3:
Input: s = "cba", pairs = [[0,1],[1,2]]
Output: "abc"
Explaination: 
Swap s[0] and s[1], s = "bca"
Swap s[1] and s[2], s = "bac"
Swap s[0] and s[1], s = "abc"

Constraints:
1 <= s.length <= 10^5
0 <= pairs.length <= 10^5
0 <= pairs[i][0], pairs[i][1] < s.length
s only contains lower case English letters.
*/
// Completely solved and implemented by my own.
#include<iostream>
#include <vector>
#include <algorithm>
using namespace std;







// TC : O((NlogN + P) SC : O(N + P)
class Solution {
public:
    void DFS(int node, string& s, vector<vector<int>>& adj, vector<bool>& vis, vector<int>& temp1, vector<char>& temp2) {
        vis[node] = true;
        temp1.push_back(node);
        temp2.push_back(s[node]);

        for(int v : adj[node]) {
            if(!vis[v])
                DFS(v, s, adj, vis, temp1, temp2);
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<vector<int>> adj(n);
        vector<int> nodes(n, 0);
        for(auto it : pairs) {
            nodes[it[0]] = 1;
            nodes[it[1]] = 1;

            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }

        vector<vector<int>> indices;
        vector<vector<char>> characters;

        vector<bool> vis(n, false);
        for(int i = 0; i < n; i++) {
            if(nodes[i] && !vis[i]) {
                vector<int> temp1;
                vector<char> temp2;
                DFS(i, s, adj, vis, temp1, temp2);

                indices.push_back(temp1);
                characters.push_back(temp2);
            }
        }

        for(auto& it : indices)
            sort(it.begin(), it.end());

        for(auto& it : characters)
            sort(it.begin(), it.end());

        string ans = s;
        for(int i = 0; i < indices.size(); i++) {
            int k = 0;
            for(int j : indices[i])
                ans[j] = characters[i][k++];
        }
        
        return ans;
    }
};