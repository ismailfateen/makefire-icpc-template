#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/CartesianTree.h"

vi P, Lc, Rc;
int build(const vi& a, int l, int r, int par) { // [l, r)
	if (l >= r) return -1;
	int m = l;
	rep(i,l,r) if (a[i] < a[m]) m = i;
	P[m] = par;
	Lc[m] = build(a, l, m, m);
	Rc[m] = build(a, m + 1, r, m);
	return m;
}

int main() {
	rep(it,0,20000) {
		int n = (int)rnd(0, 40);
		vi a(n);
		ll V = rnd(1, 50);
		for (int& x : a) x = (int)rnd(0, V);
		P = Lc = Rc = vi(n);
		build(a, 0, n, -1);
		auto [p, l, r] = cartesianTree(a);
		assert(p == P && l == Lc && r == Rc);
	}
	int n = 2000000; vi a(n);
	for (int& x : a) x = (int)rnd(0, 1e9);
	auto [p, l, r] = cartesianTree(a);
	cout << count(all(p), -1) << " OK" << endl;
}
