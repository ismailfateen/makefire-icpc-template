#include "../utilities/template.h"
#include "../../content/data-structures/MergeSortTree.h"
mt19937 rng(24);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
int main() {
	rep(it, 0, 5000) {
		int n = rnd(1, 30); vi a(n); for (int& x : a) x = rnd(-5, 5); if (it % 6 == 0) fill(all(a), a[0]);
		MergeTree mt(a);
		rep(q, 0, 40) {
			int l = rnd(0, n - 1), r = rnd(l, n - 1), x = rnd(-7, 7), c = 0; rep(i, l, r + 1) c += a[i] <= x;
			assert(mt.count(l, r, x) == c);
			vi s(a.begin() + l, a.begin() + r + 1); sort(all(s)); int k = rnd(0, r - l); assert(mt.kth(l, r, k) == s[k]);
		}
	}
	{
		auto t0 = chrono::steady_clock::now(); int n = 200000; vi a(n); for (int& x : a) x = rnd(-1e9, 1e9); MergeTree mt(a); ll chk = 0;
		rep(q, 0, 100000) { int l = rnd(0, n - 1), r = rnd(l, n - 1); chk += mt.count(l, r, rnd(-1e9, 1e9)) + mt.kth(l, r, rnd(0, r - l)) % 7; }
		cerr << "timing " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "s (1e5 count + 1e5 kth) chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
