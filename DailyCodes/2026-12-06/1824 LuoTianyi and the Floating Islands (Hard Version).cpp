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

// Link problem: https://codeforces.com/contest/1824/problem/B2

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

    if (k % 2 == 1) {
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

    function<void(int, int)> dfs = [&](int u, int p) {
    	sz[u] = 1; 

    	for (int v : adj[u]) {
    		if (v == p) continue;
    		dfs(v, u);

    		sz[u] += sz[v];
    	}
    };
    dfs(1, 0);

    int N = 2e5+1;
    vector<ll> fact(N, 1), inv_fact(N, 1);

    for (int i = 2; i < N; i++) {
        fact[i] = fact[i-1] * i % M;
    }

    inv_fact[N-1] = power(fact[N-1], M-2); 
    for (int i = N-2; i >= 0; i--) {
        inv_fact[i] = inv_fact[i+1] * (i+1) % M;
    }

    auto C = [&](int a, int b) -> ll {
        if (a < b) return 0; 
        return (fact[a] * inv_fact[b] % M) * inv_fact[a-b] % M;
    };

    // cout << C(6, 2) << '\n';

    ll S = 0;
    ll temp = power(C(n, k), M - 2);
    for (int v = 2; v <= n; v++) {
    	// S = (S + 1LL * sz[v] * (n - sz[v])) % M;
        S = (S + C(sz[v], k/2) * C(n-sz[v], k/2) % M * temp % M ) % M;
    }

    // ll ans = S *  % M;
    cout << S + 1 << '\n';
    
    return 0; 
}
