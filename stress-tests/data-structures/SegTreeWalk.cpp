#include "../utilities/template.h"
#include "../../content/data-structures/SegTreeWalk.h"
mt19937 rng(27);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
int main() {
	rep(it, 0, 5000) {
		int n = rnd(1, 30); SegWalk st(n); vector<ll> a(n, LLONG_MIN);
		rep(q, 0, 60) {
			if (rnd(0, 1)) { int i = rnd(0, n - 1); ll v = rnd(-10, 10); st.update(i, v); a[i] = v; }
			int A = rnd(0, n - 1); ll v = rnd(-12, 12); int br = -1; rep(i, A, n) if (a[i] >= v) { br = i; break; }
			assert(st.first(A, v) == br);
		}
	}
	{
		auto t0 = chrono::steady_clock::now(); int n = 1000000; SegWalk st(n); ll chk = 0;
		rep(q, 0, 1000000) { st.update(rnd(0, n - 1), rnd(0, 1e9)); chk += st.first(rnd(0, n - 1), rnd(0, 1e9)); }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
