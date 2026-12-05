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

// Link problem: https://tlx.toki.id/contests/icpc-jakarta-2026-mirror/problems/A

#include <bits/stdc++.h> 
using namespace std;

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, q; cin >> n >> q;  
    // vector<int> musics(n);
    // multiset<int> musics;
    int M = 1e9;
    int m1 = M, m2 = -M;
    for (int i = 0; i < n; i++) {
    	int m, c; cin >> m >> c; 
    	// musics[i] = m;
        // musics.insert(m);
        m1 = min(m1, m);
        m2 = max(m2, m);
    }

    for (int i = 0; i < q; i++) {
    	int t; cin >> t;  
    	if (t == 1) {
    		int m, c; cin >> m >> c; 
            // musics.insert(m);
            m1 = min(m1, m);
            m2 = max(m2, m);
    	} else {
            int a, b; cin >> a >> b;
            // int ans = max()
            // int m1 = *(musics.rbegin()); 
            // int m2 = *(musics.begin());

            int ans = max(m1 * (a - b) + 100 * b, m2 * (a - b) + 100 * b);
            cout << ans << '\n'; 
        }
    }
    // a.m + b.(100 - m) = m(a - b) + 100b 
    return 0; 
}
