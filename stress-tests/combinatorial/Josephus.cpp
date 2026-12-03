#include "../utilities/template.h"

#include "../../content/combinatorial/Josephus.h"

ll sim(int n, ll k) {
	vi v(n); iota(all(v), 0);
	ll p = 0;
	while (sz(v) > 1) { p = (p + k - 1) % sz(v); v.erase(v.begin() + p); }
	return v[0];
}

int main() {
	mt19937_64 rng(4);
	auto R = [&](ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); };
	assert(josephus(7, 3) == 3 && josephusBig(7, 3) == 3);
	assert(josephus(1, 1) == 0 && josephusBig(1, 5) == 0 && josephus2(1) == 0);
	// exhaustive small vs simulation
	rep(n, 1, 151) rep(k, 1, 151) {
		ll s = sim(n, k);
		assert(josephus(n, k) == s && josephusBig(n, k) == s);
		if (k == 2) assert(josephus2(n) == s);
	}
	rep(it, 0, 30000) {
		int n = R(1, 500); ll k = it % 10 ? R(1, 500) : R(1, (ll)1e18);
		ll s = sim(n, k);
		assert(josephus(n, k) == s && josephusBig(n, k) == s);
	}
	// two methods against each other, larger n
	rep(it, 0, 3000) {
		ll n = R(1, it < 2900 ? 100000 : 10000000);
		ll k = it % 3 == 0 ? R(1, 10) : it % 3 == 1 ? R(1, 3000) : R(1, 2 * n);
		assert(josephus(n, k) == josephusBig(n, k));
		if (k == 2) assert(josephus2(n) == josephus(n, 2));
	}
	rep(n, 1, 1000000) assert(josephus2(n) == josephusBig(n, 2));
	// k = 2 closed form vs big method for huge n
	rep(it, 0, 100000) {
		ll n = it < 100 ? (1LL << (it % 60 + 1)) + it / 60 - 1 : R(1, (ll)1e18);
		assert(josephus2(n) == josephusBig(n, 2));
	}
	assert(josephusBig((ll)1e18, 1) == (ll)1e18 - 1);
	// timing
	for (ll k : {1000LL, 100000LL, 1000000LL}) {
		auto t0 = chrono::steady_clock::now();
		ll r = josephusBig((ll)1e18, k);
		double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
		assert(0 <= r && r < (ll)1e18);
		cout << "n=1e18 k=" << k << ": " << ms << " ms (" << r << ")" << endl;
	}
	auto t0 = chrono::steady_clock::now();
	ll r = josephus(100000000, 12345);
	cout << "O(n) n=1e8: " << chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count() << " ms" << endl;
	assert(r == josephusBig(100000000, 12345));
	cout << "Tests passed!" << endl;
}
