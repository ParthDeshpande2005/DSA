#include<bits/stdc++.h>
using namespace std;


//leetcode 1143.Longest Common Subsequence.
//IMP problem i did not thought of this appoarch at first. 
//recursion and memoization solution -->
int recursion_LCS(int l, int r, string &text1, string &text2,vector<vector<int>> & memo) {
    if(l < 0 || r < 0) {
        return 0;
    }

    if(memo[l][r] != -1) {
        return memo[l][r];
    }

    if(text1[l] == text2[r]) {
        return memo[l][r] = 1 + recursion_LCS(l - 1, r - 1, text1, text2, memo);
    }

    int fun1 = recursion_LCS(l - 1, r, text1, text2, memo);
    int fun2 = recursion_LCS(l, r - 1, text1, text2, memo);

    return memo[l][r] = max(fun1,fun2);
}
int longestCommonSubsequence(string text1, string text2) {
    int n = text1.size();
    int m = text2.size();

    vector<vector<int>> memo(n,vector<int>(m,-1));

    return recursion_LCS(n-1,m-1,text1,text2,memo);
}
//dp + tabulation solution.
int longestCommonSubsequence_dp(string text1, string text2) {
    int n = text1.size();
    int m = text2.size();

    //create and initlize the dp.
    vector<vector<int>> dp(n + 1,vector<int>(m + 1,-1));
    for(int i = 0; i <= n; i++) dp[i][0] = 0;
    for(int j = 0; j <= m; j++) dp[0][j] = 0;

    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= m; j++) {
            if(text1[i-1] == text2[j-1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            }
            else{
                int fun1 = dp[i][j-1];
                int fun2 = dp[i-1][j];

            dp[i][j] = max(fun1,fun2);
            }
        }
    }

    return dp[n][m];
}
//space optimized solution -->
int longestCommonSubsequence_optimal(string text1, string text2) {
    int n = text1.size();
    int m = text2.size();

    //create and initlize the dp.
    vector<int> prev(m+1,0),cur(m+1,0);

    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= m; j++) {
            if(text1[i-1] == text2[j-1]) {
                cur[j] = 1 + prev[j - 1];
            }
            else{
                int fun1 = cur[j-1];
                int fun2 = prev[j];

                cur[j] = max(fun1,fun2);
            }
        }
        prev = cur;
    }

    return prev[m];
}
















































//leetcode 115. distinct subsequences -->
//solved recursively previously .
//lets try to wirte the dp solution directly
int numDistinct(string s, string t) {
    int n = s.size();
    int m = t.size();

    //making dp -->
    vector<vector<double>> dp(n+1,vector<double>(m+1,0)); // the result is garentated to be in int but we still use double.
    //we use double as the middle state can be greater than the int.

    //initilize dp-->
    for(int i = 0; i <= n; i++) {
        dp[i][m] = 1;
    }

    for(int i = n-1; i >= 0; i--) {
        for(int j = m-1; j >= 0; j--) {

            if(s[i] == t[j]){
                dp[i][j] += dp[i+1][j+1];
            }

            dp[i][j] += dp[i+1][j];
                
        }
    }

    return dp[0][0];
}
//space optimized -->
int numDistinct_optimal(string s, string t) {
    int n = s.size();
    int m = t.size();

    //making dp -->
    vector<double> next(m+1,0),cur(m+1,0);

    //initilize dp-->
    next[m] = cur[m] = 1;

    for(int i = n-1; i >= 0; i--) {
            
        for(int j = m-1; j >= 0; j--) {

            if(s[i] == t[j]){
                cur[j] += next[j+1];
            }
            else{
                cur[j] = next[j];
            }
        }
        next = cur;
    }

    return (int)next[0];
}



int main() {


    return 0;
}