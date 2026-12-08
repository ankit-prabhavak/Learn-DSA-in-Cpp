#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;



// Recursive Approach with Memoization
class Solution {
  public:

    int solve(int i, int j, vector<int> &arr, vector<vector<int>> &dp) {
        if(i >= j) return 0;
        if(dp[i][j] != -1) return dp[i][j];

        int ans = INT_MAX;

        for(int k = i; k < j; k++) {
            int temp = solve(i, k, arr, dp) + solve(k + 1, j, arr, dp) + arr[i - 1] * arr[k] * arr[j];
            ans = min(ans, temp);
        }

        return dp[i][j] = ans;
    }

    int matrixMultiplication(vector<int> &arr) {
        // code here
        int n = arr.size();
        // vector<vector<int>> dp(n, vector<int>(n, -1));
        // return solve(1, n - 1, arr, dp);

        int dp[n][n];
        for(int i = 0; i < n; i++) {
            
                dp[i][i] = 0;
        }

        for(int i = n - 1; i >= 1; i--) {
            for(int j = i + 1; j < n; j++) {
                int ans = INT_MAX;
                for(int k = i; k < j; k++) {
                    int temp = dp[i][k] + dp[k + 1][j] + arr[i - 1] * arr[k] * arr[j];
                    ans = min(ans, temp);
                }
                dp[i][j] = ans;
            }
        }

        return dp[1][n - 1];
    }
};