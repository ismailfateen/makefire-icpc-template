#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/numerical/SubsetConvolution.h"
int main() {
	rep(it,0,2000) {
		int n = (int)rnd(0, 7), N = 1 << n;
		ll p = it % 3 == 0 ? 998244353 : it % 3 == 1 ? 2147483647LL : rnd(2, 10);
		vector<ll> a(N), b(N), c(N);
		for (ll& x : a) x = rnd(0, p - 1);
		for (ll& x : b) x = rnd(0, p - 1);
		rep(s,0,N) for (int t = s;; t = (t - 1) & s) {
			c[s] = (c[s] + a[t] * b[s ^ t]) % p;
			if (!t) break;
		}
		assert(subsetConv(a, b, p) == c);
	}
	int n = 20, N = 1 << n;
	vector<ll> a(N), b(N);
	for (ll& x : a) x = rnd(0, 998244352);
	for (ll& x : b) x = rnd(0, 998244352);
	auto t0 = clock();
	auto c = subsetConv(a, b, 998244353);
	cerr << "n=20: " << double(clock() - t0) / CLOCKS_PER_SEC << "s\n";
	assert(c[1] == (a[0] * b[1] + a[1] * b[0]) % 998244353);
	cout << "OK" << endl;
}
