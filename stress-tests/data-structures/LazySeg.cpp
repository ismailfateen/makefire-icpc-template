#include "../utilities/template.h"
#include "../../content/data-structures/LazySeg.h"
mt19937 rng(28);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
int main() {
	rep(it, 0, 10000) {
		int n = rnd(1, 30); vector<ll> a(n); for (ll& x : a) x = rnd(-20, 20); LazySeg st(n); st.build(a);
		rep(q, 0, 60) {
			int l = rnd(0, n - 1), r = rnd(l, n - 1), ty = rnd(0, 2); ll v = rnd(-20, 20);
			if (ty == 0) { st.add(l, r, v); rep(i, l, r + 1) a[i] += v; }
			else if (ty == 1) { st.set(l, r, v); rep(i, l, r + 1) a[i] = v; }
			else { auto [s, mn, mx] = st.query(l, r); ll S = 0, MN = LLONG_MAX, MX = LLONG_MIN; rep(i, l, r + 1) S += a[i], MN = min(MN, a[i]), MX = max(MX, a[i]); assert(s == S && mn == MN && mx == MX); }
		}
	}
	{
		auto t0 = chrono::steady_clock::now(); int n = 500000; vector<ll> a(n); LazySeg st(n); st.build(a); ll chk = 0;
		rep(q, 0, 500000) { int l = rnd(0, n - 1), r = rnd(l, n - 1); int ty = q % 3; if (ty == 0) st.add(l, r, rnd(-1e3, 1e3)); else if (ty == 1) st.set(l, r, rnd(-1e3, 1e3)); else chk += st.query(l, r)[0]; }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
