#include "../utilities/template.h"

#include "../../content/geometry/RectangleUnion.h"

mt19937_64 rng(7);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

// grid brute: cells [x,x+1)x[y,y+1) in [0,K)^2
pair<ll, ll> brute(vector<Rect>& v, int K) {
	vector<vector<int>> g(K + 2, vector<int>(K + 2));
	for (auto [a, b, c, d] : v)
		rep(x, a, c) rep(y, b, d) g[x + 1][y + 1] = 1;
	ll area = 0, per = 0;
	rep(x, 0, K + 2) rep(y, 0, K + 2) {
		area += g[x][y];
		if (x + 1 < K + 2) per += g[x][y] != g[x + 1][y];
		if (y + 1 < K + 2) per += g[x][y] != g[x][y + 1];
	}
	return {area, per};
}

// compressed brute for big coordinates, O(n^3)
pair<ll, ll> brute2(vector<Rect>& v) {
	vector<ll> xs, ys;
	for (auto [a, b, c, d] : v) xs.push_back(a), xs.push_back(c), ys.push_back(b), ys.push_back(d);
	sort(all(xs)); xs.erase(unique(all(xs)), xs.end());
	sort(all(ys)); ys.erase(unique(all(ys)), ys.end());
	int X = sz(xs) - 1, Y = sz(ys) - 1;
	vector<vector<int>> g(X + 2, vector<int>(Y + 2));
	rep(i, 0, X) rep(j, 0, Y) for (auto [a, b, c, d] : v)
		if (a <= xs[i] && xs[i + 1] <= c && b <= ys[j] && ys[j + 1] <= d) g[i + 1][j + 1] = 1;
	ll area = 0, per = 0;
	rep(i, 0, X) rep(j, 0, Y) area += g[i + 1][j + 1] * (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
	// vertical edges at xs[i] between cell columns i-1 and i (shifted)
	rep(i, 0, X + 1) rep(j, 0, Y) if (g[i][j + 1] != g[i + 1][j + 1]) per += ys[j + 1] - ys[j];
	rep(i, 0, X) rep(j, 0, Y + 1) if (g[i + 1][j] != g[i + 1][j + 1]) per += xs[i + 1] - xs[i];
	return {area, per};
}

Rect rr(int K) {
	ll a = rnd(0, K - 1), c = rnd(0, K - 1), b = rnd(0, K - 1), d = rnd(0, K - 1);
	if (a > c) swap(a, c);
	if (b > d) swap(b, d);
	if (a == c) c++;
	if (b == d) d++;
	return {a, b, c, d};
}

int main() {
	// hand cases
	assert(rectUnion({}) == make_pair(0LL, 0LL));
	assert(rectUnion({{0, 0, 2, 2}, {1, 1, 3, 3}}) == make_pair(7LL, 12LL));
	assert(rectUnion({{0, 0, 1, 1}, {1, 0, 2, 1}}) == make_pair(2LL, 6LL)); // touching
	assert(rectUnion({{0, 0, 1, 1}, {1, 1, 2, 2}}) == make_pair(2LL, 8LL)); // corner touch
	assert(rectUnion({{0, 0, 3, 3}, {1, 1, 2, 2}}) == make_pair(9LL, 12LL)); // nested
	assert(rectUnion({{0, 0, 3, 3}, {0, 0, 3, 3}}) == make_pair(9LL, 12LL)); // identical
	// frame with hole: 3x3 minus center
	assert(rectUnion({{0, 0, 3, 1}, {0, 2, 3, 3}, {0, 0, 1, 3}, {2, 0, 3, 3}}) == make_pair(8LL, 16LL));
	ll B = 1e9;
	assert(rectUnion({{-B, -B, B, B}}) == make_pair(4 * B * B, 8 * B));
	long long cases = 0;
	for (int K : {1, 2, 3, 4, 6, 10, 20}) rep(it, 0, 30000) {
		int n = rnd(1, it % 3 == 0 ? 2 : it % 3 == 1 ? 6 : 25);
		vector<Rect> v;
		rep(i, 0, n) {
			if (i && rnd(0, 4) == 0) v.push_back(v[rnd(0, i - 1)]); // duplicate
			else v.push_back(rr(K + 1));
		}
		auto r = rectUnion(v), b = brute(v, K + 2);
		if (r != b) {
			for (auto x : v) cerr << x[0] << ' ' << x[1] << ' ' << x[2] << ' ' << x[3] << endl;
			cerr << r.first << ' ' << r.second << " vs " << b.first << ' ' << b.second << endl;
			abort();
		}
		cases++;
	}
	// big coords vs compressed brute
	rep(it, 0, 20000) {
		int n = rnd(1, 20);
		vector<Rect> v;
		ll lim = it % 2 ? 1000000000 : 30;
		rep(i, 0, n) {
			ll a = rnd(-lim, lim), c = rnd(-lim, lim), b = rnd(-lim, lim), d = rnd(-lim, lim);
			if (a > c) swap(a, c);
			if (b > d) swap(b, d);
			if (a == c) { if (c < lim) c++; else a--; }
			if (b == d) { if (d < lim) d++; else b--; }
			v.push_back({a, b, c, d});
		}
		assert(rectUnion(v) == brute2(v));
		cases++;
	}
	// timing
	vector<Rect> v;
	rep(i, 0, 200000) {
		ll a = rnd(-B, B), c = rnd(-B, B), b = rnd(-B, B), d = rnd(-B, B);
		if (a > c) swap(a, c);
		if (b > d) swap(b, d);
		if (a == c) c++;
		if (b == d) d++;
		v.push_back({a, b, c, d});
	}
	auto t0 = chrono::steady_clock::now();
	auto r = rectUnion(v);
	double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
	cout << "n=2e5: " << ms << " ms, area " << r.first << " per " << r.second << endl;
	cout << cases << " cases. Tests passed!" << endl;
}
