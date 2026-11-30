#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;



// best solution using binary search 
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {

        int len = 1;
        vector<int> temp;
        temp.push_back(nums[0]);

        for(int i = 1; i < nums.size(); i++) {

            if(nums[i] > temp.back()) {

                temp.push_back(nums[i]);
                len++;
            } else {
                int idx = lower_bound(temp.begin(), temp.end(), nums[i]) - temp.begin();
                temp[idx] = nums[i];
            }
        }
        
        return len;
    }
};

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {

        int n = nums.size();

        vector<int> dp(n, 1);
        vector<int> hash(n);

        int maxi = 1;
        int lastIndex = 0;

        // Initialize hash array
        for(int i = 0; i < n; i++) {
            hash[i] = i;
        }

        for(int i = 0; i < n; i++) {

            for(int j = 0; j < i; j++) {

                if(nums[i] > nums[j] && 1 + dp[j] > dp[i]) {

                    dp[i] = 1 + dp[j];

                    // Store previous index
                    hash[i] = j;
                }
            }

            if(dp[i] > maxi) {
                maxi = dp[i];
                lastIndex = i;
            }
        }

        // Reconstruct LIS
        vector<int> lis;

        while(hash[lastIndex] != lastIndex) {
            lis.push_back(nums[lastIndex]);
            lastIndex = hash[lastIndex];
        }

        lis.push_back(nums[lastIndex]);

        reverse(lis.begin(), lis.end());

        // Print LIS
        for(int x : lis) {
            cout << x << " ";
        }

        cout << endl;

        return maxi;
    }
};



class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {

        int n = nums.size();

        vector<int> dp(n, 1);
        int maxi = 1;

        for(int i = 0; i < n; i++) {

            for(int j = 0; j < i; j++) {

                if(nums[i] > nums[j]) {
                    dp[i] = max(dp[i], 1 + dp[j]);
                }

            }

            maxi = max(maxi, dp[i]);
        }

        return maxi;
    }
};


// Space optimized code with next and curr
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {

        int n = nums.size();

        vector<int> next(n + 1, 0);
        vector<int> curr(n + 1, 0);

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int prev_idx = idx - 1; prev_idx >= -1; prev_idx--) {

                // Not Take
                int notTake = next[prev_idx + 1];

                // Take
                int take = 0;

                if(prev_idx == -1 || nums[idx] > nums[prev_idx]) {
                    take = 1 + next[idx + 1];
                }

                curr[prev_idx + 1] = max(take, notTake);
            }

            // Move to the previous row
            next = curr;
        }

        return next[0];
    }
};



// Tabulation solution
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {

        int n = nums.size();

        // dp[idx][prev_idx + 1]
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

        for(int idx = n - 1; idx >= 0; idx--) {
            for(int prev_idx = idx - 1; prev_idx >= -1; prev_idx--) {

                // Option 1: Do not take the current element
                int notTake = dp[idx + 1][prev_idx + 1];

                // Option 2: Take the current element
                int take = 0;

                if(prev_idx == -1 || nums[idx] > nums[prev_idx]) {
                    take = 1 + dp[idx + 1][idx + 1];
                }

                dp[idx][prev_idx + 1] = max(take, notTake);
            }
        }

        return dp[0][0];
    }
};



// recursive solution with memoization
class Solution {
public:

    int solve(int idx, int prevIdx, vector<int>& nums, vector<vector<int>>& memo) {

        if(idx == nums.size()) return 0;

        if(memo[idx][prevIdx + 1] != -1) return memo[idx][prevIdx + 1];

        int len = 0;

        if(prevIdx == -1 || nums[idx] > nums[prevIdx]) {
            len = 1 + solve(idx + 1, idx, nums, memo);
        }

        return memo[idx][prevIdx + 1] = max(len, solve(idx + 1, prevIdx, nums, memo));
    }

    int lengthOfLIS(vector<int>& nums) {

        int n = nums.size();

        vector<vector<int>> memo(n, vector<int>(n + 1, -1));

        return solve(0, -1, nums, memo);

    }
};

