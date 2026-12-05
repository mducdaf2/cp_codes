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

// Link problem: https://codeforces.com/gym/106849/problem/J

#include <bits/stdc++.h> 
using namespace std;

int main(){
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    long long R, C; cin >> R >> C; 
    if (R == 2 || C == 2) {
    	cout << "*\n";
    } else {
    	if (R == C) {
    		long long r1 = 1, r2 = 2; 
    		if (r1 + r2 == R || R == 4) {
    			cout << "*\n";
    		} else {
    			cout << r1 << " " << r2 << '\n';
    		}
    	} else {
	    	cout << 1 << ' ' << C - 1 << '\n';		
    	}
    }
    return 0; 
}
