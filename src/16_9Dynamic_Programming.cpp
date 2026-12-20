#include<bits/stdc++.h>
using namespace std;


//matrix chain mutliplication -->
//recursion and memoization solution ->
int f(int i, int j, vector<int> & arr, vector<vector<int>> & memo){
    if(i == j) return 0;
    int mini = 1e9;

    if(memo[i][j] != -1) {
        return memo[i][j];
    }

    for(int k = i; k < j; k++) {
        int steps = arr[i - 1] * arr[k] * arr[j] + f(i, k, arr, memo) + f(k + 1, j, arr, memo);
        if(steps < mini) {
            mini = steps;
        }
    }
    return memo[i][j] = mini;
}
int matrixMultiplication(vector<int>& nums) {
    int n = nums.size();
    vector<vector<int>> memo(n,vector<int>(n,-1));
    return f(1,n-1,nums,memo);
}
// dp solution -- > 
int matrixMultiplication_dp(vector<int>& arr) {
    int n = arr.size();
    vector<vector<int>> dp(n,vector<int>(n,0));
        
    for(int i = n-1; i >= 1; i--) {
        for(int j = i+1; j < n; j++) {
            int mini = 1e9;
            for(int k = i; k < j; k++) {
                int steps = arr[i-1] * arr[k] * arr[j] + dp[i][k] + dp[k+1][j];
                if(steps < mini) mini = steps;
            }
            dp[i][j] = mini;
        }
    }
    return dp[1][n-1];
}





 //leetcode 312. Burst Balloons.
//recursive + meoization solution -->
int recursive(int i, int j, vector<int> & nums, vector<vector<int>>& memo) {
    if(i > j) {
        return 0;
    }

    if(memo[i][j] != -1) {
        return memo[i][j];
    }

    int maxi = 0;
    for(int k = i; k <= j; k++) {
        int steps = nums[i-1] * nums[k] * nums[j+1] + recursive(i,k-1,nums,memo) + recursive(k+1,j,nums,memo);
        
        maxi = max(maxi,steps);
    }

    return memo[i][j] = maxi;
}
int maxCoins(vector<int>& nums) {
    int n = nums.size();

    nums.insert(nums.begin(),1);
    nums.push_back(1);

    vector<vector<int>> memo(n+2,vector<int>(n+2,-1));

    return recursive(1,n,nums,memo);
}










int main(){


    return 0;
}