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

// Link problem: https://codeforces.com/group/cvNeTg5xZR/contest/737428/problem/C1

#include <bits/stdc++.h> 
using namespace std;

const long long M = 1e9+7;
typedef long long ll; 


ll power(ll a, ll b) {
	ll res = 1; 
	while (b) {
		if (b & 1) res = res * a % M; 
		a = a * a % M;
		b >>= 1;
	}
	return res; 
}



int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k; cin >> n >> k; 
    if (k != 2) {
    	cout << 1 << '\n';
    	return 0;
    }


    vector<int> adj[n+1];
    for (int i = 0; i < n-1; i++) {
    	int u, v; cin >> u >> v; 
    	adj[u].push_back(v);
    	adj[v].push_back(u);
    }

    vector<int> sz(n+1, 1);

    // stack<int> s; 
    // vector<bool> visited(n+1, false);

    // s.push(1);
    // visited[1] = true;  

    // while (!s.empty()) {
    // 	int node = s.top(); s.pop(); 

    // 	int p = 0;
    // 	for (int j : adj[node]) {
    // 		if (visited[j]) {
    // 			p = j;
    // 			continue;
    // 		}
    // 		// sz[node] += sz[j];
    // 		visited[j] = true; 
    // 		s.push(j);
    // 	}
    // 	if (p != 0) sz[p] += sz[node];
    // }

    function<void(int, int)> dfs = [&](int u, int p) {
    	sz[u] = 1; 

    	for (int v : adj[u]) {
    		if (v == p) continue;
    		dfs(v, u);

    		sz[u] += sz[v];
    	}
    };
    dfs(1, 0);

    ll S = 0;
    for (int v = 2; v <= n; v++) {
    	S = (S + 1LL * sz[v] * (n - sz[v])) % M;
    }

    // for (auto i : sz) cout << i << ' ';

    ll ans = 2 * S % M;
    ans = ans * power(n, M-2) % M;
    ans = ans * power(n-1, M-2) % M;
    ans = (ans + 1) % M;

    cout << ans << '\n';
    
    return 0; 
}
