#include<bits/stdc++.h>
using namespace std;


//leetcode --> 300.Longest Increasing Subsequence.
//recrusion + memoization solution
//we will store the index in prev.
int n;
int recursion_lengthofLIS(int idx,int prev,vector<int>& nums,vector<vector<int>>& memo){
    if(idx == n){
        return 0;
    }

    if(prev != -1 && memo[idx][prev] != -1){
        return memo[idx][prev];
    }

    int ans = 0;
    if(prev == -1 || nums[idx] > nums[prev]){ // we will consider the current index.
        ans =  1 + recursion_lengthofLIS(idx+1,idx,nums,memo);
    }
    //now not consider the current index;
    ans = max(ans, recursion_lengthofLIS(idx+1,prev,nums,memo));

    if(prev == -1){
        return ans;
    }
    return memo[idx][prev] = ans;

}
int lengthOfLIS_recursion(vector<int>& nums) {
    n = nums.size();

    vector<vector<int>> memo(n,vector<int>(n,-1));

    return recursion_lengthofLIS(0,-1,nums,memo);
}











// IMP --> very clever way to store the answer in the array.
// we use a hash which we can travel back usign lastIndex and maxi to find the vector result.
// really very intreasting and genius way.
//leetcode 368.Largest Divisible Subset
//sorting help in this question as then we can only check divisiblity by the last element in the array.
vector<int> largestDivisibleSubset(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n,1), hash(n);
    int maxi = 1;
    int lastIndex = 0;

    sort(nums.begin(),nums.end());

    for(int i = 0; i < n; i++) {
        hash[i] = i;
        for(int prev = 0; prev < i; prev++){
            if(nums[i] % nums[prev] == 0  && 1 + dp[prev] > dp[i]) {
                dp[i] = 1 + dp[prev];
                hash[i] = prev;
            }
        }
        if(dp[i] > maxi){
            maxi = dp[i];
            lastIndex = i;
        }
    }

    vector<int> result;
    result.push_back(nums[lastIndex]);
    while(hash[lastIndex] != lastIndex) {
        lastIndex = hash[lastIndex];
        result.push_back(nums[lastIndex]);
    }

    return result;

}










//longest bitonic subsequence
//this is very simillar to longes increasing subsequence
//we will find the longest increaseing subsequence form the front and the back
//then we store them in 2 different dp and go on adding for each index
//at last we can return the max of sum
//by reversing we check for increasing and the decreasing at the same time.
vector<int> longestincreasing(vector<int> arr){
    int n = arr.size();

    //making dp
    vector<int> dp(n,1);


    for(int i = 0; i < n; i++) {
        for(int j = 0; j < i; j++) {
            if(arr[i] > arr[j] && dp[i] < dp[j] + 1){
                dp[i] = dp[j] + 1;
            }
        }
    }

    return dp;

}
int LongestBitonicSequence(vector<int> arr) {
    int n = arr.size();

    vector<int> dp1 = longestincreasing(arr);

    reverse(arr.begin(),arr.end());

    vector<int> dp2 = longestincreasing(arr);
    //here i am reversing the dp instead of this we can calculte the longest increasing subsequence for right to left.
    //i dont want to write another for loop hence i am doing it this way.
    reverse(dp2.begin(),dp2.end());

    int result = 0;

    for(int i = 0; i < n; i++) {
        result = max(result, dp1[i] + dp2[i] - 1);
    }

    return result;
}




int main(){


    return 0;
}