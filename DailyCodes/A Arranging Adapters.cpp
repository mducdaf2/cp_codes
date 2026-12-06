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

// Link problem: https://qoj.ac/contest/1446/problem/7907

#include <bits/stdc++.h> 
using namespace std;

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n, s; cin >> n >> s; 
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
    	cin >> a[i];
    }

    sort(a.begin(), a.end());
    int ans = 0;

    int r = min({n, s, 2});
    for (int i = 0; i < r; i++) {
    	++ans;
    	--s;
    	a.pop_back();
    	--n;
    }

    vector<int> rem(3, 0);
    int v1 = 0; 

    for (int i = 0; i < n; i++) {
    	int d = a[i] / 3;
    	if (s < d) break;
    	if (a[i] % 3 == 0) {
    		ans++;
    		s -= d; 
    	} else if (a[i] % 3 == 1) {
    		if (rem[2]) {
    			ans++;
    			s -= d;
    			--rem[2];
    		} else if (rem[1]) {
    			ans++;
    			s -= d; 
    			--rem[1];
    			++v1;
    		} else {
    			if (s >= d+1) {
    				ans++;
    				++rem[1];
    				s -= d+1;
    			} 
    		}
    	} else {
    		if (rem[1]) {
    			ans++;
    			s -= d;
    			--rem[1];
    		} else {
    			if (s >= d+1) {
    				if (v1 > 0) {
	    				++rem[1];
	    				--v1;
    				} else {
    					++rem[2];
    				}
    				ans++;
    				s -= d+1;
    			}
    		}
    	}
    }

    cout << ans << '\n';

    return 0; 
}
