#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;

// best solution using dynamic programming
// Time complexity: O(n^2)


class Solution {
public:
    vector<int> largestDivisibleSubset(vector<int>& nums) {
        
        int n = nums.size();
        sort(nums.begin(), nums.end());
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

                if(nums[i] % nums[j] == 0 && 1 + dp[j] > dp[i]) {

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

        // Reconstruct LDS
        vector<int> lds;

        while(hash[lastIndex] != lastIndex) {
            lds.push_back(nums[lastIndex]);
            lastIndex = hash[lastIndex];
        }

        lds.push_back(nums[lastIndex]);

        reverse(lds.begin(), lds.end());

        
        return lds;
    }
};


