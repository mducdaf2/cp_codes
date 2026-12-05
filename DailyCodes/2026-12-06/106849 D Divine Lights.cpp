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

// Link problem: https://codeforces.com/gym/106849/problem/D

#include <bits/stdc++.h> 
using namespace std;

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s; cin >> s;  
    int n = s.size(); 

    vector<int> pre(n+1), suf(n+2);
    pre[0] = 0; suf[n+1] = 0;   

    for (int i = 1; i <= n; i++) {
    	pre[i] = pre[i-1] + (s[i-1] - '0');
    }

    for (int i = n; i >= 1; i--) {
    	suf[i] = suf[i+1] + (s[i-1] - '0');
    }

    int m = n, M = 0; 

    for (int i = 1; i <= n; i++) {
    	int cnt = 0;
    	if (i % 2 == 0) {
    		cnt = cnt + i-1 - pre[i-1]; 
    		cnt += (s[i-1] == '1' ? 0 : 1);
    		cnt = cnt + suf[i+1];
    		m = min(cnt, m);
    		M = max(cnt, M);
    	} else {
    		cnt = cnt + pre[i-1]; 
    		cnt += (s[i-1] == '1' ? 1 : 0);
    		cnt = cnt + n - i - suf[i+1];
    		m = min(cnt, m);
    		M = max(cnt, M);
    	}
    }
    cout << m << ' ' << M << '\n';
    return 0; 
}
