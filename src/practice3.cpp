#include<bits/stdc++.h>
using namespace std;

int n,m;
bool recursion(int i, int j, string& s1, string& s2) {
    if(i == n && j == m) {
        return true;
    }
    if(i == n || j == m) {
        return false;
    }

    if(s1[i] == s2[j] || s1[i] == '?') {
        return recursion(i + 1, j + 1, s1, s2);
    }
    else if(s1[i] == '*') {
        bool donttake = recursion(i+1,j,s1,s2);
        bool takerepeat = recursion(i,j+1,s1,s2);

        return (donttake | takerepeat);
    }
    
    return false;

}
int main() {
    string s1 = "a*?y";
    string s2 = "azziy";

    n = s1.size();
    m = s2.size();

    cout << recursion(0,0,s1,s2);


    return 0;
}