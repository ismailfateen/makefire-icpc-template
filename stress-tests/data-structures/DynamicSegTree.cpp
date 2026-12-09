#include "../utilities/template.h"
#include "../../content/data-structures/DynamicSegTree.h"
mt19937 rng(23);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
int main() {
	rep(it, 0, 5000) {
		ll lo = rnd(-20, 5), hi = lo + rnd(1, 40); DynSeg st(lo, hi); map<ll, ll> a;
		rep(q, 0, 50) {
			ll x = rnd(lo - 3, hi + 3), y = rnd(lo - 3, hi + 3); if (x > y) swap(x, y);
			if (rnd(0, 1)) { ll v = rnd(-9, 9); st.add(x, y, v); for (ll i = max(x, lo); i < min(y, hi); i++) a[i] += v; }
			else { ll s = 0; for (ll i = max(x, lo); i < min(y, hi); i++) s += a[i]; assert(st.query(x, y) == s); }
		}
	}
	{
		auto t0 = chrono::steady_clock::now(); DynSeg st(0, 1e9 + 1); ll chk = 0;
		rep(q, 0, 200000) { ll x = rnd(0, 1e9), y = rnd(0, 1e9); if (x > y) swap(x, y); if (q & 1) st.add(x, y + 1, rnd(-1e3, 1e3)); else chk ^= st.query(x, y + 1); }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s nodes " << sz(st.s) << " chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
