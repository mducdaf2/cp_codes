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

// Link problem: https://qoj.ac/contest/1446/problem/7914

#include <bits/stdc++.h> 
using namespace std;

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n; cin >> n;  

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
    	cin >> a[i];
    }

    sort(a.begin(), a.end());

    string ans = "";

    int c1 = 0, c2 = 0;

    vector<vector<int>> b;

    for (int i = n-1; i >= 0; i--) {
    	if (a[i] >= 3) {
    		// ans += (i == 0 "" : "*") + to_string(a[i]);
    		b.push_back({a[i], a[i]});
    	} else if (a[i] == 2) c2++;
    	else c1++;
    }

    if (c2 == 0) {
    	while (c1 > 4 || c1 == 3) {
    		b.push_back({3, 1, 1, 1});
    		c1 -= 3;
    	}
    	if (c1 == 1) {
    		if (b.empty()) {
	    		b.push_back({1, 1}); 
    		} else {
	    		b.back()[0]++;
	    		b.back().push_back(1);
    		}	
			c1 = 0;
    	} else if (c1) {
    		b.push_back({2, 1, 1});
    		if (c1 == 4) {
	    		b.push_back({2, 1, 1});
    		}
    		c1 = 0;
    	}
    } else {
    	while (c2 > 0 && c1 > 0) {
    		b.push_back({3, 1, 2});
    		--c1; --c2;
    	}
    	if (c1) {
	    	while (c1 > 4 || c1 == 3) {
	    		b.push_back({3, 1, 1, 1});
	    		c1 -= 3;
	    	}
	    	if (c1 == 1) {
	    		if (b.empty()) {
		    		b.push_back({1, 1}); 
	    		} else {
		    		b.back()[0]++;
		    		b.back().push_back(1);
	    		}	
    			c1 = 0;
	    	} else if (c1) {
	    		b.push_back({2, 1, 1});
	    		if (c1 == 4) {
		    		b.push_back({2, 1, 1});
	    		}
	    		c1 = 0;
	    	}
    	} else if (c2) {
    		while (c2) {
	    		b.push_back({2, 2});
	    		--c2;
    		}
    	}
    }

    for (auto v : b) {
    	int s = v.size();
    	if (s == 2) ans += to_string(v[1]) + "*";
    	else {
    		ans += "(";
	    	for (int i = 1; i < s; ++i) {
	    		ans += to_string(v[i]) + "+";
	    	}    		
	    	ans.pop_back();
	    	ans += ")*";
    	}
    }	
    ans.pop_back();
    cout << ans << '\n';

    return 0; 
}
