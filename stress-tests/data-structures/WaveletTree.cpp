#include "../utilities/template.h"
#include "../../content/data-structures/WaveletTree.h"
mt19937 rng(25);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
int main() {
	rep(it, 0, 5000) {
		int n = rnd(1, 30); vi a(n); int R0 = it % 3 == 0 ? INT_MAX : 6; for (int& x : a) x = rnd(-R0, R0); if (it % 6 == 0) fill(all(a), a[0]);
		Wavelet w(a);
		rep(q, 0, 40) {
			int L = rnd(0, n - 1), R = rnd(L + 1, n); vi s(a.begin() + L, a.begin() + R); sort(all(s));
			int k = rnd(1, R - L); assert(w.kth(L, R, k) == s[k - 1]);
			int x = rnd(0, 1) ? s[rnd(0, R - L - 1)] : rnd(-R0, R0); int c = 0; rep(i, L, R) c += a[i] <= x; assert(w.leq(L, R, x) == c);
			assert(w.leq(L, L, x) == 0);
		}
	}
	{
		auto t0 = chrono::steady_clock::now(); int n = 200000; vi a(n); for (int& x : a) x = rnd(-1e9, 1e9); Wavelet w(a); ll chk = 0;
		rep(q, 0, 200000) { int L = rnd(0, n - 1), R = rnd(L + 1, n); chk += w.kth(L, R, rnd(1, R - L)) % 7 + w.leq(L, R, rnd(-1e9, 1e9)); }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
