#include "../utilities/template.h"
#include "../../content/data-structures/LazySegGen.h"
namespace aff {
#include "LazySegGenAff.h"
}
const ll md = 998244353;
mt19937 rng(13);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
int main() {
	rep(it, 0, 20000) {
		int n = rnd(1, 40); bool nonneg = it & 1;
		vector<ll> a(n), b(n); vector<LSeg::S> v(n); vector<aff::LSeg::S> w(n);
		rep(i, 0, n) a[i] = nonneg ? rnd(0, 50) : rnd(-50, 50), v[i] = {a[i], a[i], 1};
		rep(i, 0, n) b[i] = rnd(0, md - 1), w[i] = {b[i], 1};
		LSeg st(v); aff::LSeg sa(w);
		rep(q, 0, 50) {
			int l = rnd(0, n), r = rnd(0, n); if (l > r) swap(l, r);
			int ty = rnd(0, 5);
			if (ty == 0) { ll x = nonneg ? rnd(0, 50) : rnd(-50, 50); st.upd(l, r, {x}); rep(i, l, r) a[i] += x; }
			else if (ty == 1) { auto s = st.query(l, r); ll sm = 0, mn = LLONG_MAX; rep(i, l, r) sm += a[i], mn = min(mn, a[i]); assert(s.sum == sm && s.mn == mn && s.len == r - l); }
			else if (ty == 2) {
				int A = rnd(0, n); ll th = rnd(-80, 80); if (rnd(0, 9) == 0) th = LLONG_MIN; if (rnd(0, 9) == 0) th = LLONG_MAX - 1;
				int got = st.maxRight(A, [&](LSeg::S s) { return s.mn > th; });
				int br = A; while (br < n && a[br] > th) br++;
				assert(got == br);
				if (nonneg) {
					ll k = rnd(0, 600);
					int g2 = st.maxRight(A, [&](LSeg::S s) { return s.sum <= k; });
					int b2 = A; ll acc = 0; while (b2 < n && acc + a[b2] <= k) acc += a[b2++];
					assert(g2 == b2);
				}
			} else if (ty == 3) {
				ll m = rnd(0, md - 1), c = rnd(0, md - 1); if (rnd(0, 3) == 0) m = rnd(0, 1); if (rnd(0, 3) == 0) c = 0;
				sa.upd(l, r, {m, c}); rep(i, l, r) b[i] = (m * b[i] + c) % md;
			} else {
				ll sm = 0; rep(i, l, r) sm = (sm + b[i]) % md;
				auto s = sa.query(l, r); assert(s.sum == sm && s.len == r - l);
			}
		}
	}
	{
		auto t0 = chrono::steady_clock::now();
		int n = 500000; vector<LSeg::S> v(n, {0, 0, 1}); LSeg st(v); ll chk = 0;
		rep(q, 0, n) {
			int l = rnd(0, n), r = rnd(0, n); if (l > r) swap(l, r);
			if (q % 3 == 0) st.upd(l, r, {rnd(0, 1000)});
			else if (q % 3 == 1) chk += st.query(l, r).sum;
			else chk += st.maxRight(l, [&](LSeg::S s) { return s.sum <= (ll)1e9; });
		}
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
