#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/numerical/LagrangeEval.h"

int main() {
	rep(it, 0, 3000) {
		int n = rnd(1, it < 2000 ? 8 : 300);
		int deg = rnd(0, n - 1);
		vector<ll> c(deg + 1); for (auto& x : c) x = rnd(0, mod - 1);
		auto ev = [&](ll x) { x %= mod; ll r = 0; for (int i = deg; i >= 0; i--) r = (r * x + c[i]) % mod; return r; };
		vector<ll> y(n); rep(i, 0, n) y[i] = ev(i);
		rep(k, 0, 5) {
			ll x = k == 0 ? rnd(0, n - 1) : k == 1 ? rnd(0, 2 * n) : k == 2 ? (ll)rnd(0, (ll)4e18) : k == 3 ? mod + rnd(0, n) : rnd(0, mod - 1);
			assert(lagrange(y, x) == ev(x));
		}
	}
	// sum of k-th powers
	rep(k, 0, 6) {
		vector<ll> y(k + 2); rep(i, 1, k + 2) y[i] = (y[i - 1] + modpow(i, k)) % mod;
		ll x = 1000; ll s = 0; rep(i, 1, x + 1) s = (s + modpow(i, k)) % mod;
		assert(lagrange(y, x) == s);
	}
	vector<ll> y(1000000); rep(i, 0, sz(y)) y[i] = rnd(0, mod - 1);
	auto t = clock(); lagrange(y, (ll)1e18);
	printf("n=1e6: %.3fs\n", (double)(clock() - t) / CLOCKS_PER_SEC);
	puts("Lagrange OK");
}
