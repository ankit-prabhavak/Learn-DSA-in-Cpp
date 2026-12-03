#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;


// best solution using dynamic programming


class Solution {
public:


   bool checkPredecessor(string &s1, string &s2) {
        if(s1.length() != s2.length() + 1) return false;

        int first = 0;
        int second = 0;

        while(first < s1.length()) {
            if(second < s2.length() && s1[first] == s2[second]) {
                first++;
                second++;
            } else {
                first++;
            }
        }

        return first == s1.length() && second == s2.length();
    }

    static bool compare(string &s1, string &s2) {
        return s1.length() < s2.length();
    }

     
    int longestStrChain(vector<string>& words) {

         int n = words.size();
        sort(words.begin(), words.end(), compare);
        vector<int> dp(n, 1);
        
        int maxi = 1;

        for(int i = 0; i < n; i++) {

            for(int j = 0; j < i; j++) {

                if(checkPredecessor(words[i], words[j]) && 1 + dp[j] > dp[i]) {

                    dp[i] = 1 + dp[j];

                }
            }

            if(dp[i] > maxi) {
                maxi = dp[i];
            }
        }

        return maxi;
    }
};


