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

// Link problem: https://qoj.ac/contest/1446/problem/7916

#include <bits/stdc++.h> 
using namespace std;

struct Point {
	int x, y;  

	Point(int _x, int _y) : x(_x), y(_y) {}

	Point operator-(Point o) {
		return {x - o.x, y - o.y};
	}

	long double ang() {
		return atan2(y, x);
	}
};


long double dist(Point a, Point o, long double theta) {
	long double dx = a.x - o.x; 
	long double dy = a.y - o.y; 
	long double r = sqrt(dx*dx + dy*dy);

	long double alpha = Point(dx, dy).ang();
	return r * (abs(cos(alpha - theta)) + abs(sin(alpha - theta)));
}

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n; cin >> n;
    vector<Point> ps;
    for (int i = 0; i < n; i++) {
    	int x, y; cin >> x >> y; 
    	ps.push_back(Point(x, y));
    }

    vector<long double> angles;
    for (int i = 0; i < n-1; i++) {
    	for (int j = i + 1; j < n; j++) {
    		angles.push_back((ps[i] - ps[j]).ang());
    	}
    }

    long double MAX = 1e18;
    long double ans = MAX;

    for (long double ang : angles) {
    	vector<vector<long double>> dp((1 << n), vector<long double>(n, MAX));

    	vector<vector<long double>> d(n, vector<long double>(n));
    	for (int i = 0; i < n; i++) {
    		for (int j = 0; j < n; j++) {
    			d[i][j] = dist(ps[i], ps[j], ang);
    		}
    	}

    	for (int u = 0; u < n; u++) {
    		dp[(1 << u)][u] = 0.0;
    	}

    	for (int s = 1; s < (1 << n); s++) {
    		for (int u = 0; u < n; u++) {
    			if (!(s & (1 << u)) || dp[s][u] > MAX * 0.9) continue;
    			for (int v = 0; v < n; v++) {
    				if (s & (1 << v)) continue;
    				int nm = s | (1 << v);
    				// dp[nm][v] = min(dp[nm][v], dp[s][u] + dist(ps[u], ps[v], ang));
    				dp[nm][v] = min(dp[nm][v], dp[s][u] + d[u][v]);
    			}
    		}
    	}
    	for (int u = 0; u < n; u++) {
    		ans = min(ans, dp[(1<<n)-1][u]);
    	}
    }

    cout << fixed << setprecision(10) << ans << '\n';

    return 0; 
}
