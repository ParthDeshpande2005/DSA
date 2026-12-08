#include<bits/stdc++.h>
using namespace std;


//leetcode --> 300.Longest Increasing Subsequence.
//recrusion + memoization solution
//we will store the index in prev.
//striver improves one thing that he does not use -1.
//he start from 0 insted of -1 so basicaly we use 1 based indixing.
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
//dp + space optimized solution -->
int lengthOfLIS_spaceoptimized(vector<int>& nums) {
    int n = nums.size();

    vector<int> dp(n,1);
    int result = 1;

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < i; j++){
            if(nums[i] > nums[j] && dp[j]+1 > dp[i]){
                dp[i] = dp[j] + 1;
            }
        }
        result = max(result,dp[i]);
    }
    return result;
}
//crazy intution and crazy algorithm
//crazy 
//see striver video to get the full idea
//most optimal 
//using binary search
//we will travel throughout the nums and all ways insert the new number in the vector that we are maintaining
//we use lowerboud to insert it.
//in the end we will return the length of this vector.
int lengthOfLIS_BS(vector<int>& nums) {
    int n = nums.size();

    vector<int> result;

    for(int i = 0; i < n; i++) {

        if(result.empty() || result.back() < nums[i]){
            result.push_back(nums[i]);
        }
        else{
            auto ind = lower_bound(result.begin(),result.end(),nums[i]);
            *ind = nums[i];
        }
    }

    return result.size();
}



//print longest increasing subsequence
//IMP...
//this is a very clever way to print the longest subsequence.
vector<int> longestIncreasingSubsequence(vector<int>& arr) {
    int n = arr.size();

    vector<int> dp(n,1);
    vector<int> hash(n);

    int maxi = 1;
    int idx = 0;

    for(int i = 0; i < n; i++){
        hash[i]=i;
        for(int j = 0; j < i; j++){
            if(arr[i] > arr[j] && dp[j] + 1 > dp[i]){
                dp[i] = dp[j] + 1;
                hash[i] = j;
            }
        }
        if(maxi < dp[i]){
            maxi = dp[i];
            idx = i;
        }
    }

    int cur = idx;
    vector<int> result;
    while(hash[cur] != cur){
        result.push_back(arr[cur]);
        cur = hash[cur];
    }
    result.push_back(arr[cur]);

    reverse(result.begin(),result.end());

    return result;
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



//leetcode-> 673.Number of longest increasing subssequence
//imp .. my first appoarch was to use map with the lis(longest increasing subsequence) solution but it does not work.
// so this is important.
int findNumberOfLIS(vector<int>& nums) {
    int n = nums.size();

    vector<int> dp(n,1), cnt(n,1);
    int maxi = 1;

    for(int i = 0; i < n; i++) {
        for(int prev = 0; prev < i; prev++) {
            if(nums[i] > nums[prev] && dp[i] < dp[prev] + 1) {
                dp[i] = dp[prev] + 1;
                cnt[i] = cnt[prev];
            }
            else if(nums[i] > nums[prev] && dp[i] == dp[prev] + 1) {
                cnt[i] += cnt[prev];
            }
        }
        maxi = max(maxi,dp[i]);
    }

    int result = 0;
    for(int i = 0; i < n; i++) {
        if(dp[i] == maxi) {
            result += cnt[i];
        }
    }

    return result;
}







int main(){


    return 0;
}