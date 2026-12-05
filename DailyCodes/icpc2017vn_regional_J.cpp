/*
     _        __   ____  
  __| | __ _ / _| |___ \ 
 / _` |/ _` | |_    __) |
| (_| | (_| |  _|  / __/ 
 \__,_|\__,_|_|   |_____|
 
- Author: Mai Duc
- Codeforces: daf_2
- GitHub: mducdaf2
*/

// Link problem: https://open.kattis.com/problems/joiningnetwork

#include <bits/stdc++.h> 
using namespace std;

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n; cin >> n;  
    vector<int> A[n+1];
    for (int i = 0; i < n-1; i++) {
    	int u, v; cin >> u >> v; 
    	A[u].push_back(v);
    	A[v].push_back(u);
    }

    int m; cin >> m;  
    vector<int> B[m+1];
    for (int i = 0; i < m-1; i++) {
    	int u, v; cin >> u >> v; 
    	B[u].push_back(v);
    	B[v].push_back(u);
    }

    long long C;
    

    return 0; 
}
