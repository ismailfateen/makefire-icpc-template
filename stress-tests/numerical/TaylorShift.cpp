#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
namespace ignore {
#include "../../content/number-theory/ModPow.h"
}
ll modpow(ll b, ll e);
#include "../../content/numerical/TaylorShift.h"
#include "../../content/numerical/ChirpZ.h"
ll modpow(ll b, ll e) {
	ll r = 1; b %= mod;
	for (; e; e >>= 1, b = b * b % mod) if (e & 1) r = r * b % mod;
	return r;
}
ll ev(const vl& f, ll x) { ll y = 0; for (int i = sz(f); i--;) y = (y * x + f[i]) % mod; return y; }
int main() {
	rep(it,0,3000) {
		int n = (int)rnd(0, 50);
		vl f(n); for (ll& v : f) v = rnd(0, mod - 1);
		ll c = it % 5 == 0 ? rnd(-(ll)1e18, (ll)1e18) : rnd(-3, 3);
		vl g = taylorShift(f, c);
		assert(sz(g) == n);
		// brute: Horner with (x + c)
		ll cc = (c % mod + mod) % mod;
		vl h;
		for (int i = n; i--;) {
			vl nh(sz(h) + 1);
			rep(j,0,sz(h)) nh[j + 1] = (nh[j + 1] + h[j]) % mod, nh[j] = (nh[j] + h[j] * cc) % mod;
			nh[0] = (nh[0] + f[i]) % mod;
			h = nh;
		}
		h.resize(n);
		assert(g == h);
		// chirp z
		int m = (int)rnd(0, 50);
		ll a = rnd(0, 3) ? rnd(0, mod - 1) : 0, r = rnd(0, 3) ? rnd(1, mod - 1) : rnd(1, 2);
		if (rnd(0, 5) == 0) r = mod - 1;
		vl y = chirpZ(f, a, r, m);
		assert(sz(y) == m);
		ll pt = a;
		rep(k,0,m) assert(y[k] == ev(f, pt)), pt = pt * r % mod;
	}
	assert(taylorShift({0, 0, 1}, 3) == vl({9, 6, 1}));
	assert(chirpZ({1, 1}, 2, 3, 3) == vl({3, 7, 19}));
	int N = 1 << 19; vl f(N); for (ll& v : f) v = rnd(0, mod - 1);
	auto t0 = clock();
	vl g = taylorShift(f, 12345), y = chirpZ(f, 7, 3, N);
	assert(y[5] == ev(f, 7 * modpow(3, 5) % mod));
	cerr << "big: " << double(clock() - t0) / CLOCKS_PER_SEC << "s\n";
	cout << "OK" << endl;
}
