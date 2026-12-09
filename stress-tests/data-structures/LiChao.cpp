#include "../utilities/template.h"
#include "../../content/data-structures/LiChao.h"
mt19937 rng(22);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
int main() {
	rep(it, 0, 5000) {
		ll lo = rnd(-30, 10), hi = lo + rnd(1, 40); if (it % 7 == 0) hi = lo + 1;
		LiChao lc(lo, hi); vector<array<ll, 4>> L;
		rep(q, 0, 40) {
			ll k = rnd(-20, 20), m = rnd(-200, 200);
			if (rnd(0, 1)) { lc.addLine({k, m}); L.push_back({k, m, LLONG_MIN, LLONG_MAX}); }
			else { ll a = rnd(lo - 3, hi + 3), b = rnd(lo - 3, hi + 3); if (a > b) swap(a, b); lc.addSeg({k, m}, a, b); L.push_back({k, m, a, b}); }
			for (ll x = lo; x < hi; x++) { ll best = LLONG_MAX; for (auto& l : L) if (l[2] <= x && x < l[3]) best = min(best, l[0] * x + l[1]); assert(lc.query(x) == best); }
		}
	}
	{
		auto t0 = chrono::steady_clock::now(); LiChao lc(-1e9, 1e9 + 1); ll chk = 0;
		rep(q, 0, 200000) { ll k = rnd(-1e6, 1e6), m = rnd(-1e12, 1e12); if (q % 2) lc.addLine({k, m}); else { ll a = rnd(-1e9, 1e9), b = rnd(-1e9, 1e9); if (a > b) swap(a, b); lc.addSeg({k, m}, a, b + 1); } chk += lc.query(rnd(-1e9, 1e9)) % 1000; }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s nodes " << sz(lc.f) << " chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
