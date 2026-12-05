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

// Link problem: https://open.kattis.com/problems/parade

#include <bits/stdc++.h> 
using namespace std;

template <class T> int sgn(T x) { return (x > 0) - (x < 0); }
template <class T> 
struct Point {
    typedef Point P; 
    T x, y; 
    explicit Point(T x = 0, T y = 0) : x(x), y(y) {}
    bool operator<(P p) const { return tie(x, y) < tie(p.x, p.y); }
    bool operator==(P p) const { return tie(x, y) == tie(p.x, p.y); }
    
    P operator+(P p) const { return P(x + p.x, y + p.y); }
    P operator-(P p) const { return P(x - p.x, y - p.y); }
    P operator*(T d) const { return P(d * x, d * y); }
    P operator/(T d) const { return P(x / d, y / d); }

    T dot(P p) const { return x*p.x + y*p.y; }
    T cross(P p) const { return x*p.y - y*p.x; }
    T cross(P b, P c) const { return (b-*this).cross(c-*this); }

    T dist2() const { return x*x + y*y; }
    double dist() const { return sqrt((double)dist2()); }
    double angle() const { return atan2(y, x); }

    P unit() const { return *this / dist(); }
    P perp() const { return P(-y, x); }
    P normal() const { return perp().unit(); }

    P rotate(double a) const {
        return P(x*cos(a)-y*sin(a), x*sin(a)-y*cos(a)); 
    }

    friend ostream& operator<<(ostream& os, P p) {
        return os << "(" << p.x << ", " << p.y << ")"; 
    }
    friend istream& operator>>(istream& is, P& p) {
        return is >> p.x >> p.y;
    }
};

typedef Point<long long> P;

bool onSegment(P p, P a, P b) {
	if ((b-a).cross(p-a) != 0) return false;
	return (a-p).dot(b-p) <= 0;
}

bool pointInPolygon(const vector<P> &poly, P p) {
	bool inside = false; int n = (int)poly.size(); 
	for (int i = 0, j =n-1; i < n; j=i++) {
		P a = poly[j], b = poly[i]; 
		if (onSegment(p, a, b)) return true; 
		bool cross = (a.y > p.y) != (b.y > p.y);
		if (cross) {
			long double xc = (long double)a.x + (long double)(p.y - a.y) * (long double)(b.x - a.x) / (long double)(b.y - a.y);
			// long double xc = a.x + (p.y - a.y) * (b.x - a.x) / (b.y - a.y);
			if (xc > p.x) inside = !inside;
		}
	}
	return inside;
}

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n; cin >> n;  
    vector<P> nazi(n);
    for (int i = 0; i < n; i++) {
    	cin >> nazi[i];
    }

    int s; cin >> s;  
    vector<P> soviet(s);
    for (int i = 0; i < s; i++) {
    	cin >> soviet[i];
    }

    vector<P> hull1, hull2; 
    sort(nazi.begin(), nazi.end()); 

    P left = nazi[0], right = nazi.back(); 
    int c1 = 0;
    hull1.push_back(left);
    for (int i = 1; i < n; i++) {
    	P cur = nazi[i];
    	if (cur == hull1.back()) continue; 
    	if (hull1.size() < 2) {
    		hull1.push_back(cur);
    		continue;
    	}


    	while (hull1.size() > 1) {
	    	P mid = hull1.back(), prev = *(hull1.end() - 2);

    		if ((mid-prev).cross(cur-mid) >= 0) {
    			hull1.pop_back();
    		} else {
    			break;
    		}
    	}

    	hull1.push_back(cur);
    }
    hull1.pop_back();

    hull2.push_back(right);
    for (int i = n-2; i >= 0; i--) {
    	P cur = nazi[i];
    	if (cur == hull2.back()) continue; 
    	if (hull2.size() < 2) {
    		hull2.push_back(cur);
    		continue;
    	}


    	while (hull2.size() > 1) {
	    	P mid = hull2.back(), prev = *(hull2.end() - 2);

    		if ((mid-prev).cross(cur-mid) >= 0) {
    			hull2.pop_back();
    		} else {
    			break;
    		}
    	}

    	hull2.push_back(cur);
    }
    hull2.pop_back();

    hull1.insert(hull1.end(), hull2.begin(), hull2.end());

    if (hull1.size() < 3) {
    	cout << 0 << '\n';
    	return 0;
    } 
    if (hull1.size() == 3) {
	    bool hasInside = false;
	    P p1 = hull1[0], p2 = hull1[1], p3 = hull1[2];

	    for (P p : nazi) {
	    	bool check = onSegment(p, p1, p2) || onSegment(p, p3, p2) || onSegment(p, p1, p3);
	    	if (!check) {
	    		hasInside = true;
	    		break;
	    	} 
	    }

	    if (!hasInside) {
		    vector<vector<P>> quads;
		    for (int i = 0; i < 3; i++) {
		        P A = hull1[i];
		        P B = hull1[(i + 1) % 3];
		        P C = hull1[(i + 2) % 3];
		        P D, E;
		        bool foundD = false, foundE = false;

		        ll bestD = LLONG_MAX;
		        ll bestE = LLONG_MAX;

		        for (Point p : nazi) {
		            if (p == A || p == B || p == C)
		                continue;
		            if (onSegment(p, A, B)) {
		                ll d = (p - A).dist2();
		                if (d < bestD) {
		                    bestD = d;
		                    D = p;
		                    foundD = true;
		                }
		            }

		            if (onSegment(p, A, C)) {
		                ll d = (p - A).dist2();
		                if (d < bestE) {
		                    bestE = d;
		                    E = p;
		                    foundE = true;
		                }
		            }
		        }

		        if (foundD && foundE) {
		            quads.push_back({B, C, E, D});
		        }
		    }

		    int ans = 0;

		    for (P p : soviet) {
		        bool danger = false;

		        for (const auto& quad : quads) {
		            if (pointInPolygon(quad, p)) {
		                danger = true;
		                break;
		            }
		        }
		        if (danger) ans++;
		    }
		    cout << ans << '\n';
		    return 0;
	    }
    }



    int cnt = 0;
    for (int i = 0; i < s; i++) {
    	if (pointInPolygon(hull1, soviet[i])) {
    		cnt++;
    		// cout << soviet[i] << '\n';
    	}
    }
    	cout << cnt << '\n';

    return 0; 
}
