#include "../utilities/template.h"
#include "../../content/data-structures/PersistentSegTree.h"
mt19937 rng(21);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
int main() {
	rep(it, 0, 6000) {
		int n = rnd(1, 20); PST t(n); vi root{0}; vector<vector<ll>> br{vector<ll>(n)};
		rep(q, 0, 40) {
			int k = rnd(0, sz(root) - 1), p = rnd(0, n - 1); ll v = rnd(-5, 5);
			root.push_back(t.upd(root[k], p, v)); br.push_back(br[k]); br.back()[p] += v;
			rep(j, 0, sz(root)) { int l = rnd(0, n - 1), r = rnd(0, n - 1); ll s = 0; rep(i, l, r + 1) s += br[j][i]; assert(t.query(root[j], l, r) == s); }
		}
		// kth smallest in subarray
		vi a(n); for (int& x : a) x = rnd(0, n - 1);
		if (rnd(0, 3) == 0) fill(all(a), a[0]);
		PST k2(n); vi R{0}; rep(i, 0, n) R.push_back(k2.upd(R.back(), a[i], 1));
		rep(q, 0, 30) { int l = rnd(0, n - 1), r = rnd(l, n - 1); vi s(a.begin() + l, a.begin() + r + 1); sort(all(s)); int kk = rnd(0, r - l); assert(k2.kth(R[l], R[r + 1], kk) == s[kk]); }
	}
	{
		auto t0 = chrono::steady_clock::now(); int n = 200000; vi a(n); for (int& x : a) x = rnd(0, n - 1);
		PST t(n); t.t.reserve(n * 20); vi R{0}; rep(i, 0, n) R.push_back(t.upd(R.back(), a[i], 1)); ll chk = 0;
		rep(q, 0, n) { int l = rnd(0, n - 1), r = rnd(l, n - 1); chk += t.kth(R[l], R[r + 1], rnd(0, r - l)) + t.query(R[r+1], l, r); }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s nodes " << sz(t.t) << " chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
