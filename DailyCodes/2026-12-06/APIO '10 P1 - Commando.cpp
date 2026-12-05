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

// Link problem: https://dmoj.ca/problem/apio10p1

#include <bits/stdc++.h> 
using namespace std;

long long a, b, c; 
long long INF = 1e18;


struct Line {
	long long m, b; 

	long long eval(long long x) {
		return m * x + b;
	}
};

bool bad(Line l1, Line l2, Line l3) {
	return (l2.b - l1.b) * (l2.m - l3.m) >= (l3.b - l2.b) * (l1.m - l2.m);
}

deque<Line> st; 

void add(Line nw) {
	while (st.size() >= 2 && bad(st[st.size() - 2], st.back(), nw)) {
		st.pop_back();
	}
	st.push_back(nw);
}

long long query(long long x) {
	while (st.size() >= 2 && st.front().eval(x) <= st[1].eval(x)) {
		st.pop_front();
	}
	return st.front().eval(x);
}

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n; cin >> n;  
    cin >> a >> b >> c;  
    vector<int> v(n);
    for (int i = 0; i < n; i++) {
    	cin >> v[i];
    }

    vector<long long> pre(n+1);
    pre[0] = 0;
    for (int i = 1; i <= n; i++) {
    	pre[i] = pre[i-1] + v[i-1];
    }

    vector<long long> dp(n+1);
    dp[0] = 0;


    // for (int i = 1; i <= n; i++) {
    // 	dp[i] = - INF;

    // 	for (int j = 0; j < i; j++) {
    // 		long long X = pre[i] - pre[j];
    // 		dp[i] = max(dp[i], dp[j] + (long long)a * X * X + b * X + c);
    // 	}
    // }

    add({0, 0});
    for (int i = 1; i < n; i++) {
    	long long X = pre[i];
    	dp[i] = query(X) + a * X * X + b * X + c;

    	long long M = - 2 * a * pre[i];
    	long long B = dp[i] + a * pre[i] * pre[i] - b * pre[i];
    	add({M, B});
    }
	long long X = pre[n];
	dp[n] = query(X) + a * X * X + b * X + c;
    
    cout << dp[n] << '\n';

    return 0; 
}
