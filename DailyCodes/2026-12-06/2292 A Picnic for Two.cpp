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

// Link problem: https://codeforces.com/contest/2292/problem/A

#include <bits/stdc++.h> 
using namespace std;

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int tc; cin >> tc; while (tc--) {
    	int l, a, b; cin >> l >> a >> b; 
    	vector<bool> la(l, false), lb(l, false);
    	int xa = 0;
    	while (!la[xa % l]) {
    		la[xa % l] = true;
    		xa += a;
    	}

    	int xb = 0;
    	while (!lb[xb % l]) {
    		lb[xb % l] = true;
    		xb += b;
    	}

    	int ans = 0;  
    	for (int i = 0; i < l; i++) {
    		if (la[i] & lb[i]) ans++;
    	}

    	cout << ans << '\n';
    }
    return 0; 
}
