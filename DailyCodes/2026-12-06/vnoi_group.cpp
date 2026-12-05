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

// Link problem: https://oj.vnoi.info/problem/group

#include <bits/stdc++.h> 
using namespace std;

struct Line {
	long long m, b; 

	long long eval(long long x) const {
		return m * x + b; 
	}
};

bool bad(Line l1, Line l2, Line l3) {
	return (l2.b - l1.b) * (l2.m - l3.m) >= (l3.b - l2.b) * (l1.m - l2.m);
}

deque<Line> hull;  

void add(Line nw) {
	while (hull.size() >= 2 && bad(*(hull.end() - 2), hull.back(), nw)) {
		hull.pop_back();
	}

	hull.push_back(nw);
}

long long query(long long x) {
	while (hull.size() >= 2 && hull[0].eval(x) >= hull[1].eval(x)) {
		hull.pop_front();
	}

	return hull.front().eval(x);
}

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n; cin >> n;  
    pair<int, int> v[n];
    for (int i = 0; i < n; i++) {
    	cin >> v[i].first >> v[i].second;
    }

    sort(v, v + n);
    vector<pair<int, int>> p; 

    for (int i = 0; i < n; i++) {
    	if (p.empty()) {
    		p.push_back(v[i]);
    		continue;
    	}

    	while (!p.empty() && p.back().second <= v[i].second) {
    		p.pop_back();
    	}
    	p.push_back(v[i]);
    }     

    n = p.size();
    vector<long long> dp(n+1, 0);
    long long M = 1e18;

    // dp[i] = min(Mx + B)
    // for (int i = 1; i <= n; i++) {
    // 	dp[i] = M;
    // 	for (int j = 0; j < i; j++) {
    // 		dp[i] = min(dp[i], dp[j] + (long long)p[i-1].first * p[j].second);
    // 	}
    // }

    add({p[0].second, 0});
    for (int i = 1; i < n; i++) {
    	dp[i] = query(p[i-1].first);

    	add({p[i].second, dp[i]});
    }

    dp[n] = query(p[n-1].first);

    cout << dp[n] << '\n';

    return 0; 
}
