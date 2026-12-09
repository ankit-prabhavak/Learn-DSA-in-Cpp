#include <bits/stdc++.h>
using namespace std;


// tabulation approach
class Solution {
public:
    int minCost(int n, vector<int>& cuts) {

        sort(cuts.begin(), cuts.end());

        cuts.insert(cuts.begin(), 0);
        cuts.push_back(n);

        int c = cuts.size();

        vector<vector<int>> dp(c, vector<int>(c, 0));

        // i = starting cut index
        // j = ending cut index

        for(int i = c - 2; i >= 1; i--) {

            for(int j = i; j <= c - 2; j++) {

                int mini = INT_MAX;

                for(int idx = i; idx <= j; idx++) {

                    int cost = cuts[j + 1] - cuts[i - 1]
                             + dp[i][idx - 1]
                             + dp[idx + 1][j];

                    mini = min(mini, cost);
                }

                dp[i][j] = mini;
            }
        }

        return dp[1][c - 2];
    }
};








// Recursive Approach with Memoization
class Solution {
public:

    int solve(int i, int j, vector<int>& cuts,
              vector<vector<int>>& dp) {

        if(i > j) return 0;

        if(dp[i][j] != -1) return dp[i][j];

        int mini = INT_MAX;

        for(int idx = i; idx <= j; idx++) {

            int cost = cuts[j + 1] - cuts[i - 1]
                     + solve(i, idx - 1, cuts, dp)
                     + solve(idx + 1, j, cuts, dp);

            mini = min(mini, cost);
        }

        return dp[i][j] = mini;
    }

    int minCost(int n, vector<int>& cuts) {

        sort(cuts.begin(), cuts.end());

        cuts.insert(cuts.begin(), 0);
        cuts.push_back(n);

        int c = cuts.size();

        vector<vector<int>> dp(c, vector<int>(c, -1));

        return solve(1, c - 2, cuts, dp);
    }
};




// recursive approach without memoization
class Solution {
public:

    int solve(int i, int j, vector<int>& cuts) {

        if(i > j) return 0;

        int mini = INT_MAX;

        for(int idx = i; idx <= j; idx++) {

            int cost = cuts[j + 1] - cuts[i - 1]
                     + solve(i, idx - 1, cuts)
                     + solve(idx + 1, j, cuts);

            mini = min(mini, cost);
        }

        return mini;
    }

    int minCost(int n, vector<int>& cuts) {

        sort(cuts.begin(), cuts.end());

        cuts.insert(cuts.begin(), 0);
        cuts.push_back(n);

        int c = cuts.size();

        return solve(1, c - 2, cuts);
    }
};
