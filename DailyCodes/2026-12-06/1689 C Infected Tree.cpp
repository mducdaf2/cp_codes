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

// Link problem: https://codeforces.com/contest/1689/problem/C

#include <bits/stdc++.h> 
using namespace std;

const int N = 3e5+10;
vector<int> adj[N];
int dp[N];
int sz[N];

void dfs(int v, int p) {
	sz[v] = 1;
	for (int u : adj[v]) {
		if (u != p) {
			dfs(u, v);
			sz[v] += sz[u];
		}
	}

	vector<int> u; 
	for (int j : adj[v]) {
		if (j != p) u.push_back(j);
	}

	if (u.size() == 0) {
		dp[v] = 0;
	} else if (u.size() == 1) {
		dp[v] = sz[u.front()] - 1;
	} else {
		dp[v] = max(dp[u[0]] + sz[u[1]] - 1, dp[u[1]] + sz[u[0]] - 1);
	}
}	

void solve() {
	int n; cin >> n; 

	for (int i = 0; i <= n; i++) {
		adj[i].clear();
	}
	memset(dp, 0, sizeof(dp));
	memset(sz, 0, sizeof(sz));

	for (int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;  
		adj[u].push_back(v);
		adj[v].push_back(u);
	}

	dfs(1, 0);

	// for (int i = 1; i <= n; i++) {
	// 	cout << dp[i] << ' ';
	// }
	// cout << '\n';

	cout << dp[1] << '\n';
}

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int tc; cin >> tc; while (tc--) solve();
    return 0; 
}
