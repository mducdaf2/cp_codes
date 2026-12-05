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

// Link problem: https://qoj.ac/contest/4934/problem/29039

#include <bits/stdc++.h> 
using namespace std;

long long mod; 

long long module(long long x) {
	return (x % mod + mod) % mod;
}

vector<long long> mul(vector<long long> &a, vector<long long> &b) {
	vector<long long> res(4); 
	res[0] = module(module(a[0] * b[0]) + module(a[1] * b[2]));
	res[1] = module(module(a[0] * b[1]) + module(a[1] * b[3])); 
	res[2] = module(module(a[2] * b[0]) + module(a[3] * b[2]));
	res[3] = module(module(a[2] * b[1]) + module(a[3] * b[3]));
	return res;
}

vector<long long> power(vector<long long> &M, long long b) {
	vector<long long> res = {1, 0, 0, 1};

	while (b) {
		if (b & 1) {
			res = mul(res, M);
		}
		M = mul(M, M);
		b >>= 1;
	}
	return res; 
}

long long calH(long long n, long long j) {
	if (j == 0) return 1;
	vector<long long> M = {1, 1, j, 1}; 

	vector<long long> MH = power(M, n-1);
	long long H = module( MH[0] + module(MH[1] * j % mod) );
	H = module(H + module( MH[2] + module(MH[3] * j % mod) ) );
	return H;
}

long long fastpow(long long a, long long b) {
	long long res = 1; 
	while (b) {
		if (b & 1) {
			res = res * a % mod; 
		}
		a = a * a % mod; 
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
    long long n, k; cin >> n >> k >> mod;

    long long K = 5e5+1;
    vector<long long> facts(K+1, 1), inv_fact(K+1, 1);
    for (long long i = 1; i <= K; i++) {
    	facts[i] = facts[i-1] * i % mod;
    }

    inv_fact[K] = fastpow(facts[K], mod-2);
    for (long long i = K-1; i >= 0; i--) {
    	inv_fact[i] = (inv_fact[i+1] * (i+1)) % mod;
    }

    auto C = [&](long long a, long long b) -> long long {
    	if (a < b) return 0;
    	return (module(facts[a] * inv_fact[b] % mod) * inv_fact[a-b]) % mod;
    	// return facts[a] * inv_fact[b] * inv_fact[a-b] % mod;
    };

    // cout << inv_fact[0] << '\n';
    // cout << C(6, 2) << '\n';
    // cout << module(-10) << '\n';

    long long ans = 0;  
    for (int i = 0; i <= k; i++) {
    	long long H = calH(n, i);
    	H = H * C(k, i) % mod;
    	if ((k - i) % 2 == 0) {
    		ans = (ans + H) % mod;
    	} else {
    		ans = (ans - H + mod) % mod;
    	}
    	// cout << "ans = " << ans << " " << "H = " << H << "\n";
    }

	// vector<long long> M = {1, 1, 2, 1}; 
    // auto mh = power(M, 3); 
    // for (int i : mh) cout << i << ' ';
    // 	cout << '\n';

    // cout << calH(3, 0) << ' ' << C(2, 1) << ' ';

    cout << ans << '\n';
    return 0; 
}
