#include "../utilities/template.h"

#include "../../content/numerical/MinPlusConvex.h"

mt19937_64 rng(9);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

vl brute(const vl& a, const vl& b) {
	vl c(sz(a) + sz(b) - 1, LLONG_MAX);
	rep(i,0,sz(a)) rep(j,0,sz(b)) c[i+j] = min(c[i+j], a[i] + b[j]);
	return c;
}
// random convex sequence of size n, slopes in [-R, R]
vl convex(int n, ll R, int type) {
	vl d(max(n - 1, 0));
	for (ll& x : d) x = rnd(-R, R);
	if (type == 1) for (ll& x : d) x = rnd(-2, 2); // many ties
	if (type == 2) for (ll& x : d) x = 7; // linear
	if (type == 3) for (ll& x : d) x = 0; // constant
	sort(all(d));
	vl a{rnd(-R, R)};
	for (ll x : d) a.push_back(a.back() + x);
	return a;
}
bool isConvex(const vl& c) {
	rep(i,1,sz(c)-1) if (c[i+1] - c[i] < c[i] - c[i-1]) return 0;
	return 1;
}

int main() {
	rep(it,0,100000) {
		int n = int(rnd(1, it < 50000 ? 8 : 60));
		int m = int(rnd(1, it < 50000 ? 8 : 60));
		ll R = it % 3 == 0 ? 5 : it % 3 == 1 ? 1000 : (ll)1e12;
		vl a = convex(n, R, it % 5), b = convex(m, R, (it / 5) % 5);
		vl c = brute(a, b);
		assert(minPlusCC(a, b) == c && minPlusCC(b, a) == c);
		assert(isConvex(c));
		// arbitrary a
		vl x(n);
		for (ll& v : x) v = rnd(-R, R);
		if (it % 7 == 0) for (ll& v : x) v = rnd(0, 2);
		if (it % 7 == 1) for (ll& v : x)
			if (rng() % 2) v = (ll)1e18 / 4; // "missing"
		assert(minPlusAC(x, b) == brute(x, b));
		assert(minPlusAC(a, b) == c); // convex is arbitrary too
	}
	puts("brute ok");
	// big values
	rep(it,0,2000) {
		int n = int(rnd(1, 40)), m = int(rnd(1, 40));
		vl a = convex(n, (ll)1e13, 0), b = convex(m, (ll)1e13, 0);
		vl x(n);
		for (ll& v : x) v = rnd(-(ll)1e15, (ll)1e15);
		assert(minPlusCC(a, b) == brute(a, b));
		assert(minPlusAC(x, b) == brute(x, b));
	}
	// independent check on large input: AC on convex a must equal CC
	{
		int n = 200000, m = 200000;
		vl a = convex(n, (ll)1e6, 0), b = convex(m, (ll)1e6, 0);
		vl x(n);
		for (ll& v : x) v = rnd(-(ll)1e9, (ll)1e9);
		auto t0 = clock();
		vl c2 = minPlusAC(x, b);
		printf("AC n=m=2e5: %.3fs\n", double(clock() - t0) / CLOCKS_PER_SEC);
		// spot-check random positions by brute
		rep(t,0,200) {
			int k = int(rnd(0, n + m - 2));
			ll best = LLONG_MAX;
			rep(i,max(0,k-m+1),min(n-1,k)+1) best = min(best, x[i]+b[k-i]);
			assert(c2[k] == best);
		}
		assert(minPlusAC(a, b) == minPlusCC(a, b));
	}
	{
		int n = 1000000, m = 1000000;
		vl a = convex(n, (ll)1e6, 0), b = convex(m, (ll)1e6, 1);
		auto t0 = clock();
		vl c = minPlusCC(a, b);
		printf("CC n=m=1e6: %.3fs\n", double(clock() - t0) / CLOCKS_PER_SEC);
		assert(isConvex(c));
		rep(t,0,50) {
			int k = int(rnd(0, n + m - 2));
			ll best = LLONG_MAX;
			rep(i,max(0,k-m+1),min(n-1,k)+1) best = min(best, a[i]+b[k-i]);
			assert(c[k] == best);
		}
	}
	puts("Tests passed!");
}
