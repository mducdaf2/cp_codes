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

// Link problem: https://cses.fi/problemset/task/1690

#include <bits/stdc++.h> 
using namespace std;

const int MOD = 1e9+7;

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n; cin >> n;  
    int m; cin >> m;

    vector<int> adj[n+1];
    for (int i = 0; i < m; i++) {
    	int a, b; cin >> a >> b;  
    	adj[--b].push_back(--a);
    }

    vector<vector<long long>> dp((1 << n) + 1, vector<long long>(n + 1, 0));
    dp[1][0] = 1;
    for (int s = 2; s < (1 << n); s++) {
    	if (!(s & 1)) continue;
    	if ((s & (1 << (n - 1))) && s != ((1 << n) - 1)) continue;

    	for (int e = 0; e < n; e++) {
    		if ((s & (1 << e)) == 0) continue;

    		int prev = s - (1 << e);
    		for (int j : adj[e]) {
    			if ((s & (1 << j))) {
    				dp[s][e] += dp[prev][j];
    				dp[s][e] %= MOD;
    			}
    		}
    	}
    } 
    cout << dp[(1 << n) - 1][n-1];

    return 0; 
}
