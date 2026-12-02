
#include<bits/stdc++.h>
using namespace std;

int main(){
    int cnt;
    cin>>cnt;
 
    for(int c=0;c<cnt;c++){
        int n,k;
        long long p;

        cin >> n >> k >> p;

        vector<int> arr;
        
        for(int i=0;i<n;i++){
            int temp;
            cin>>temp;
            arr.push_back(temp);
        }

        sort(arr.begin(),arr.end());

        int diff = 0;
        if(k<=n){
            for(int i = 0;i<k;i++){
                diff+= arr[i];
            }
        }

        long long osum = accumulate(arr.begin(),arr.end(),0ll);
        long long tempsum =0;
        long long sum = osum;
        for(int i =0;i<n;i++){
            tempsum+=arr[i];
            if((i+1)%k == 0){
                long long t = osum - tempsum + ((i+1)/k)*p;
                sum = max(sum,t);
            }
        }

        cout<<sum<<endl;

    }
    return 0;
}