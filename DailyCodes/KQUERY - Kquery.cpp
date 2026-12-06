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

// Link problem: https://www.spoj.com/problems/KQUERY/

#include <bits/stdc++.h> 
using namespace std;

struct Query {
	int l;
	int r;
	int k;

	int id;

	Query() {}

	Query(int _l, int _r, int _k, int _id) : l(_l), r(_r), k(_k), id(_id) {}
};

bool operator<(const Query& a, const Query& b) {
	return tie(a.k, a.l, a.r, a.id) < tie(b.k, b.l, b.r, b.id);
}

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

	int q; cin >> q; 
	vector<Query> qs;
	for (int i = 0; i < q; i++) {
		int l, r, k; cin >> l >> r >> k;  
		qs.push_back(Query(l, r, k, i));
	}

	sort(qs.begin(), qs.end());

	

    return 0; 
}
