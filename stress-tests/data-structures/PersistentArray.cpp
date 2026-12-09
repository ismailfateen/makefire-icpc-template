#include "../utilities/template.h"
#include "../../content/data-structures/PersistentArray.h"
mt19937 rng(12);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
int main() {
	rep(it, 0, 6000) {
		int n = rnd(1, 20); vi v(n); for (int& x : v) x = rnd(-5, 5);
		PArr<int> p(v); vi ver{p.root0}; vector<vi> br{v};
		rep(q, 0, 60) {
			int k = rnd(0, sz(ver) - 1);
			if (rnd(0, 1)) { int i = rnd(0, n - 1), x = rnd(-5, 5); ver.push_back(p.set(ver[k], i, x)); br.push_back(br[k]); br.back()[i] = x; }
			rep(j, 0, sz(ver)) rep(i, 0, n) assert(p.get(ver[j], i) == br[j][i]);
		}
	}
	{
		auto t0 = chrono::steady_clock::now();
		int n = 1000000; vi v(n); PArr<int> p(v); vi ver{p.root0}; ll chk = 0;
		rep(q, 0, n) { int k = ver[rnd(0, sz(ver) - 1)]; if (q & 1) ver.push_back(p.set(k, rnd(0, n - 1), q)); else chk += p.get(k, rnd(0, n - 1)); }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
