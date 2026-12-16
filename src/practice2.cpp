#include<bits/stdc++.h>
using namespace std;


int main(){
    vector<int> arr = {2,-4,-2};
    int n = arr.size();

    //corner case 
    if(n == 1 || n == 2){
        return n;
    }

    vector<int> inc(n,0);
    vector<int> dec(n,0);

    
    inc[0] = 1;
    for(int i = 1; i < n; i++) {
        if(arr[i] >= arr[i-1]){
            inc[i] = inc[i-1] + 1;
        }
        else{
            inc[i] = 1;
        }
    }

    dec[n-1] = 1;
    for(int i = n-2; i >=0; i--) {
        if(arr[i] <= arr[i+1]){
            dec[i] = dec[i+1] + 1;
        }
        else{
            dec[i] = 1;
        }
    }

    int result = max(2,inc[n-1]);
    int prev,next;
    for(int i = 1; i < n - 1; i++) {

        prev = arr[i-1];
        next = arr[i+1];

        if(prev <= next){
            result = max(result,inc[i-1]+dec[i+1]+1);
        }
        else{
            result = max(result,inc[i] + 1);
            result = max(result,dec[i] + 1);
        }

    }

    cout<<result;



    return 0;
}