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

// Link problem: https://codeforces.com/contest/2292/problem/B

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
    	int n, k, p; cin >> n >> k >> p; 
    	vector<int> a(n); 
    	for (int i = 0; i < n; i++) {
    		cin >> a[i];
    	}

    	sort(a.begin(), a.end());
    	vector<long long> pre(n+1, 0);
    	for (int i = 1; i <= n; i++) {
    		pre[i] = pre[i-1] + a[i-1];
    	}

    	int j = 0;
    	long long ans = 0;
    	while (j + k <= n) {
    		if (p < pre[j+k] - pre[j]) {
    			ans += (pre[j+k] - pre[j]);
	    		j = j + k;
    			break;
    		}

    		ans += p; 
    		j = j + k;
    	} 
    	ans += pre[n] - pre[j];
    	cout << ans << '\n';
    }
    return 0; 
}
