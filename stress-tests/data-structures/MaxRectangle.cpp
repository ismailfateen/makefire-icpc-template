#include "../utilities/template.h"
mt19937_64 rng(5);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/MaxRectangle.h"

// brute: all rectangles via 2D prefix sums of good cells
pair<ll, ll> brute(const vector<vi>& g, int one) {
	int n = sz(g), m = n ? sz(g[0]) : 0;
	vector<vi> P(n + 1, vi(m + 1));
	rep(i,0,n) rep(j,0,m) P[i+1][j+1] = P[i][j+1] + P[i+1][j] - P[i][j] + (g[i][j] == one);
	ll best = 0, cnt = 0;
	rep(r1,0,n) rep(r2,r1+1,n+1) rep(c1,0,m) rep(c2,c1+1,m+1) {
		ll a = (ll)(r2 - r1) * (c2 - c1);
		if (P[r2][c2] - P[r1][c2] - P[r2][c1] + P[r1][c1] == a)
			best = max(best, a), cnt++;
	}
	return {best, cnt};
}

int main() {
	rep(it,0,30000) {
		int n = (int)rnd(0, 9), m = (int)rnd(0, 9);
		if (it % 10 == 1) n = 1;
		if (it % 10 == 2) m = 1;
		if (n == 0) m = 0;
		int p = (int)rnd(0, 10), one = it % 4 == 0 ? 0 : 1;
		vector<vi> g(n, vi(m));
		for (auto& r : g) for (int& x : r) x = (int)rnd(0, 9) < p;
		if (it % 13 == 0) for (auto& r : g) for (int& x : r) x = one;
		auto [b, c] = brute(g, one);
		assert(maxRect(g, one) == b);
		assert(countRect(g, one) == c);
		vector<string> s(n, string(m, '.')); // string version
		rep(i,0,n) rep(j,0,m) if (g[i][j] == one) s[i][j] = '#';
		assert(maxRect(s, '#') == b && countRect(s, '#') == c);
	}
	{ vector<vi> e; vector<vi> e2(3); // empty grid, 3x0 grid
		assert(maxRect(e) == 0 && countRect(e) == 0);
		assert(maxRect(e2) == 0 && countRect(e2) == 0); }
	vector<vi> f(3, vi(4, 1)); // all ones: n(n+1)/2 * m(m+1)/2
	assert(maxRect(f) == 12 && countRect(f) == 6 * 10);
#ifndef SAN
	int n = 2000, m = 2000;
	vector<vi> g(n, vi(m, 1));
	auto t0 = clock();
	ll a = maxRect(g), c = countRect(g);
	assert(a == (ll)n * m && c == (ll)n * (n + 1) / 2 * m * (m + 1) / 2);
	for (auto& r : g) for (int& x : r) x = (int)rnd(0, 19) > 0;
	a += maxRect(g) + countRect(g);
	fprintf(stderr, "2x 2000x2000 (all-ones + random): %.3fs (%lld)\n", (double)(clock() - t0) / CLOCKS_PER_SEC, a);
#endif
	cout << "Tests passed!" << endl;
}
