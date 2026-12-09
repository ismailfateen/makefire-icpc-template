#include "../utilities/template.h"
#include "../../content/data-structures/PersistentTrie.h"
mt19937 rng(11);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
int main() {
	rep(it, 0, 6000) {
		int n = rnd(1, 25), Bb = rnd(1, 30); int hiv = Bb == 30 ? (1 << 30) - 1 : (1 << Bb) - 1;
		if (it % 5 == 0) hiv = min(hiv, 3);
		PTrie t; vi root{0}, a(n);
		bool eq = rnd(0, 4) == 0; int c0 = rnd(0, hiv);
		rep(i, 0, n) { a[i] = eq ? c0 : rnd(0, hiv); root.push_back(t.ins(root.back(), a[i])); }
		rep(q, 0, 40) {
			int l = rnd(0, n - 1), r = rnd(l, n - 1), x = rnd(0, (1 << 30) - 1);
			if (rnd(0,1)) x &= hiv;
			int mx = INT_MIN, mn = INT_MAX;
			rep(j, l, r + 1) mx = max(mx, x ^ a[j]), mn = min(mn, x ^ a[j]);
			assert(t.best(root[l], root[r + 1], x, 1) == mx);
			assert(t.best(root[l], root[r + 1], x, 0) == mn);
		}
	}
	{
		auto t0 = chrono::steady_clock::now();
		int n = 500000; PTrie t; t.nx.reserve(n * 31 + 1); t.cnt.reserve(n * 31 + 1);
		vi root{0}; rep(i, 0, n) root.push_back(t.ins(root.back(), rnd(0, (1 << 30) - 1)));
		ll chk = 0;
		rep(q, 0, n) { int l = rnd(0, n - 1), r = rnd(l, n - 1); chk += t.best(root[l], root[r + 1], rnd(0, (1<<30)-1), q & 1); }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
