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

// Link problem: https://tlx.toki.id/problems/icpc-jakarta-2026/A

#include <bits/stdc++.h> 
using namespace std;

struct Point {
	int x, y;
	Point(int _x, int _y) : x(_x), y(_y) {}
};

long double cross(Point a, Point b) {
	return (long double)a.x * b.y - a.y * b.x;
}

const long double EPS = 1e-6;


int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, K; cin >> n >> K;
    if (2 * K > (n - 2) * (n - 3)) {
    	cout << "No\n";
    	return 0;
    }

    int t = 0;
    while (t * (t + 1) <= 2 * K) {
    	t++;
    }
    t--;
    // cout << t << " ";
    vector<Point> v;
    for (int i = 0; i < t+2; i++) {
    	v.push_back(Point(n * i, n * i * i));
    }

    long double R = K + 0.5 - t * (t + 1) / 2;
    long double L = R - 1;
    int xB = n * (t + 2);
    auto check = [&](int m) -> bool {
    	long double score = 0;
    	for (int i = 0; i <= t; i++) {
    		long double x = v[i].x, y = v[i].y;
    		long long dx = xB - x, dy = m - y;

    		long double dist = sqrt(dx * dx + dy * dy);
    		long double out = 0;
    		long double c0 = dx * (v[i+1].y - y) - dy * (v[i+1].x - x);
    		if (c0 < 0)
    		for (int j = i + 1; j <= t; j++) {
    			out = dist;
    			long double c1 = dx * (v[j].y - y) - dy * (v[j].x - x);
    			long double c2 = dx * (v[j+1].y - y) - dy * (v[j+1].x - x);

			    if ((c1 > 0 && c2 > 0) || (c1 < 0 && c2 < 0)) {
			        continue;
			    }

    			long double xp = (v[j+1].x * c1 - v[j].x * c2) / (c1 - c2);
    			long double yp = (v[j+1].y * c1 - v[j].y * c2) / (c1 - c2);
    			out = sqrt((xp-x)*(xp-x) + (yp-y)*(yp-y));
    			break;
    		}
	    	score += out / dist;
    	}
    	return score >= L + EPS;
    };

    int lo = 0, hi = n * (t+2) * (t+2);
    while (lo < hi) {
    	int m = (lo + hi) / 2; 
    	if (check(m)) {
    		hi = m;
    	} else {
    		lo = m + 1;
    	}
    }

    v.push_back(Point(n * (t+2), lo));
    int C = n - (t+2) - 1;
    for (int i = 0; i < C; i++) {
    	v.push_back(Point(n * (t + 2) - 1 - i, 0));
    }
    cout << "Yes\n";
    for (int i = 0; i < n; i++) {
    	cout << v[i].x << " " << v[i].y << "\n";
    }

    return 0; 
}
