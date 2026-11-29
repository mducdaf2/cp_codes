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

// Link problem: https://codeforces.com/gym/103260/problem/M

#include <bits/stdc++.h> 
using namespace std;

const long long M = 1000000000000000000LL + 31;
const int g = 42;  

long long power(long long a, long long b) {
	long long res = 1;  
	while (b > 0) {
		if (b % 2 == 1) res = ((__int128)res * a) % M; 
		a = ((__int128)a * a) % M; 
		b >>= 1; 
	}
	return res; 
}

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n; cin >> n;
    long long a = 300;
    int x = 1e6 - n; 
    for (int i = 0; i < x; i++) {
    	a = power(g, a);
    }
    cout << a << "\n";
    return 0; 
}
