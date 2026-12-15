#include<bits/stdc++.h>
using namespace std;



int main() {

    vector<int> arr = {1,2,1,3,3,5,4,2};
    int n = arr.size();

    int temp = 0;
    for(auto it: arr){
        temp = temp ^ it;
    }

    vector<int> arr1;
    vector<int> arr2;

    for(auto it:arr){
        if(it & temp){
            arr1.push_back(it);
        }
        else{
            arr2.push_back(it);
        }
    }

    int ans1 = 0;
    for(auto it:arr1) {
        ans1 = ans1 ^ it;
    }
    cout<<ans1<<endl;

    int ans2 = 0;
    for(auto it:arr2) {
        ans2 = ans2 ^ it;
    }

    cout<<ans2;


}






#include<bits/stdc++.h>
using namespace std;
 
 
 
int main() {
 
    vector<int> arr = {1,2,1,3,3,4,2};
    int n = arr.size();
 
    int temp = 0;
 
    for(auto it: arr) {
        temp = temp ^ it;
    }
 
    cout<<temp;
 
}





#include<bits/stdc++.h>
using namespace std;
 
 
 
 
int main() {
 
    vector<int> arr = {2,7,9,3,1};
    int n = arr.size();
 
    vector<int> dp(n,-1);
 
    //initilize the dp
 
 
    for(int i = 0; i < n; i++) {
 
        int last = 0;
        if(i > 0){
            last = dp[i - 1];
        }
        int second = arr[i];
        if(i > 1) {
            second += dp[i - 2];
        }
 
        dp[i] = max(last,second);
    }
   
    cout<<dp[n-1];
}