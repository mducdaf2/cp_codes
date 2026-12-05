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

// Link problem: https://tlx.toki.id/contests/icpc-jakarta-2026-mirror/problems/B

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
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
    	cin >> a[i];
    }

    int q; cin >> q;
    while (q--) {
    	char t; cin >> t; 
    	if (t == '?') {
    		int p; cin >> p;
    		cout << a[p-1] << '\n';
    	} else {
    		
    	}
    }
    return 0; 
}
