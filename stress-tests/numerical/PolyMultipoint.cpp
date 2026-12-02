#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
namespace ignore {
#include "../../content/number-theory/ModPow.h"
}
ll modpow(ll b, ll e);
#include "../../content/numerical/PolyMultipoint.h"
ll modpow(ll b, ll e) {
	ll r = 1; b %= mod;
	for (; e; e >>= 1, b = b * b % mod) if (e & 1) r = r * b % mod;
	return r;
}
ll ev(const vl& f, ll x) { ll y = 0; for (int i = sz(f); i--;) y = (y * x + f[i]) % mod; return y; }
int main() {
	rep(it,0,2000) {
		int n = (int)rnd(0, 40), m = (int)rnd(0, 60);
		ll R = it % 3 ? mod - 1 : 5;
		vl x(n), f(m);
		for (ll& v : x) v = rnd(0, R);
		for (ll& v : f) v = rnd(0, mod - 1);
		PolyTree T(x);
		vl y = T.eval(f);
		assert(sz(y) == n);
		rep(i,0,n) assert(y[i] == ev(f, x[i]));
		// interpolation with distinct x
		sort(all(x)); x.erase(unique(all(x)), x.end()); n = sz(x);
		shuffle(all(x), rng);
		vl yy(n); for (ll& v : yy) v = rnd(0, mod - 1);
		PolyTree T2(x);
		vl g = T2.interp(yy);
		assert(sz(g) == n);
		rep(i,0,n) assert(ev(g, x[i]) == yy[i]);
		// round trip for deg < n
		vl h(n); for (ll& v : h) v = rnd(0, mod - 1);
		assert(T2.interp(T2.eval(h)) == h);
	}
	int N = 1 << 17;
	vl x(N), f(N);
	rep(i,0,N) x[i] = i * 7 + 3, f[i] = rnd(0, mod - 1);
	auto t0 = clock();
	PolyTree T(x);
	vl y = T.eval(f);
	rep(i,0,100) assert(y[i * 1000] == ev(f, x[i * 1000]));
	assert(T.interp(y) == f);
	cerr << "big n=2^17 eval+interp: " << double(clock() - t0) / CLOCKS_PER_SEC << "s\n";
	cout << "OK" << endl;
}
