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







//leetcode 1043. Partition Array for Maximum Sum.
//recursive + memoization solution -->
int n3;
int maxSumAfterPartitioning_R(int ind, vector<int>& arr, int k,vector<int>& memo) {
    if(ind == n3) {
        return 0;
    }
        
    if(memo[ind] != -1) {
        return memo[ind];
    }

    int maxi = arr[ind];
    int curmax = arr[ind];
    for(int i = ind; i < min(n3,ind+k); i++) {
        curmax = max(arr[i],curmax);
        int nextmax = (curmax * (i - ind + 1)) + maxSumAfterPartitioning_R(i+1,arr,k,memo);
        maxi = max(maxi,nextmax);
    }

    return memo[ind] = maxi;
}
int maxSumAfterPartitioning(vector<int>& arr, int k) {
    n3 = arr.size();
    vector<int> memo(n3,-1);
    return maxSumAfterPartitioning_R(0,arr,k,memo);
}
//dp solution --> 
int maxSumAfterPartitioning_dp(vector<int>& arr, int k) {
    int n = arr.size();

    //create dp and initalization
    vector<int> dp(n+1,-1);
    dp[n] = 0;
 
    for(int i = n-1; i >= 0; i--) {
        int maxi = arr[i];
        int curmax = arr[i];
        for(int j = i; j < min(n,i+k); j++) {
            curmax = max(arr[j],curmax);
            int nextmax = (curmax * (j - i + 1)) + dp[j+1];
            maxi = max(maxi,nextmax);
        }
        dp[i] = maxi;
    }

    return dp[0];
}





int main(){


    return 0;
}