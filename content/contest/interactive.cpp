// Interactive: flush after every line (endl or cout << flush); debug output to cerr only.
// sync_with_stdio(0) is OK as long as you flush. Mixing printf/cout: fflush(stdout) too.
// Local test:  mkfifo p; ./judge < p | ./sol > p   (judge reads sol's output on stdin)
//   or python3 interactor: subprocess.Popen(["./sol"], stdin=PIPE, stdout=PIPE, text=True),
//   write + flush p.stdin, readline p.stdout.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll ask(ll x) {
	cout << "? " << x << endl;
	ll r; cin >> r;
	if (r == -1) exit(0); // wrong/too many queries: exit at once to get WA, not TLE
	return r;
}

int main() {
	ll n; cin >> n;
	ll lo = 1, hi = n; // example: guess hidden x in [1, n], reply is 1 if x <= query
	while (lo < hi) {
		ll m = (lo + hi) / 2;
		if (ask(m)) hi = m; else lo = m + 1;
	}
	cout << "! " << lo << endl;
}
