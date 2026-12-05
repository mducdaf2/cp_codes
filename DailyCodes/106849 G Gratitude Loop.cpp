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

// Link problem: https://codeforces.com/gym/106849/problem/G

#include <bits/stdc++.h> 
using namespace std;

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m; cin >> n >> m; 
    vector<int> a(m), c(n, 0);
    for (int i = 0; i < m; i++) {
    	cin >> a[i];
    	a[i]--;
    }

    vector<int> pre(n, -1);
    for (int i = 0; i < m; i++) {
    	int s = a[i];
    	if (pre[s] == -1) {
    		c[(s+1) % n]++;
    		pre[(s+1) % n] = s;
    	} else {
    		c[pre[s]]++;
    		pre[pre[s]] = s;
    	}
    }

    for (int i = 0; i < n; i++) {
    	cout << c[i] << ' ';
    }
    return 0; 
}
