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

// Link problem: https://codeforces.com/contest/380/problem/C

#include <bits/stdc++.h> 
using namespace std;

const int MAXN = 1e6 + 10;
string s;

struct Node {
	int optimal; 
	int open;
	int close; 

	Node() {}

	Node(int opt, int o, int c) : optimal(opt), open(o), close(c) {}
};

Node operator+(const Node& left, const Node& right) {
	Node res; 

	int tmp = min(left.open, right.close);

	res.optimal = left.optimal + right.optimal + tmp * 2;
	res.open = left.open + right.open - tmp;
	res.close = left.close + right.close - tmp;

	return res; 
}

Node st[MAXN * 4]; 

void build(int id, int l, int r) {
	if (l == r) {
		if (s[l] == '(') {
			st[id] = Node(0, 1, 0);
		} else {
			st[id] = Node(0, 0, 1);
		}
		return;
	}

	int mid = (l + r) / 2;
	build(id * 2, l, mid);
	build(id * 2 + 1, mid + 1, r);

	st[id] = st[id * 2] + st[id * 2 + 1];
}

Node query(int id, int l, int r, int u, int v) {
	if (v < l || r < u) {
		return Node(0, 0, 0);
	}

	if (u <= l && r <= v) {
		return st[id];
	}

	int mid = (l + r) / 2;
	return query(id * 2, l, mid, u, v) + query(id * 2 + 1, mid + 1, r, u, v);
}

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> s;  
    int n = s.size();
    s = '_' + s;
    build(1, 1, n);

    int m; cin >> m; 
    while (m--) {
    	int u, v; cin >> u >> v;  
    	cout << query(1, 1, n, u, v).optimal << '\n';
    }
    return 0; 
}
