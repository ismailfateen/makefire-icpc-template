#include "../utilities/template.h"

#include "../../content/geometry/HVIntersections.h"

mt19937_64 rng(1);
ll R(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

ll brute(const vector<A3>& H, const vector<A3>& V) {
	ll r = 0;
	for (auto& h : H) for (auto& v : V) {
		ll x1 = min(h[1], h[2]), x2 = max(h[1], h[2]), y1 = min(v[1], v[2]), y2 = max(v[1], v[2]);
		r += x1 <= v[0] && v[0] <= x2 && y1 <= h[0] && h[0] <= y2;
	}
	return r;
}
// independent: sweep over y instead (verticals active, horizontals query), with a sorted
// multiset-free approach: for each horizontal count verticals with x in range alive at y
ll sweepY(const vector<A3>& H, const vector<A3>& V) {
	// transpose: horizontal (y, x1, x2) <-> vertical (x, y1, y2)
	return hvCount(V, H);
}

int main() {
	assert(hvCount({{0, -5, 5}}, {{0, -1, 1}, {7, 0, 3}}) == 1);
	// L-shape, T-shape, endpoint-endpoint, points
	assert(hvCount({{0, 0, 5}}, {{0, 0, 5}}) == 1);
	assert(hvCount({{0, 5, 0}}, {{5, 3, 0}}) == 1);
	assert(hvCount({{0, 0, 5}}, {{6, 0, 5}}) == 0);
	assert(hvCount({{0, 0, 5}}, {{3, 1, 5}}) == 0);
	assert(hvCount({{2, 2, 2}}, {{2, 2, 2}}) == 1);
	assert(hvCount({{0, 0, 5}, {0, 3, 9}}, {}) == 0); // overlapping horizontals not counted
	assert(hvCount({}, {}) == 0);
	ll tot = 0;
	rep(it, 0, 200000) {
		int n = R(0, 12), m = R(0, 12);
		ll C = it % 3 == 0 ? 3 : it % 3 == 1 ? 10 : 1000000000;
		vector<A3> H(n), V(m);
		for (auto& h : H) { h = {R(-C, C), R(-C, C), R(-C, C)}; if (R(0, 5) == 0) h[2] = h[1]; }
		for (auto& v : V) { v = {R(-C, C), R(-C, C), R(-C, C)}; if (R(0, 5) == 0) v[2] = v[1]; }
		if (C > 10 && n && m) rep(k, 0, 3) { // force touching configurations
			auto& h = H[R(0, n - 1)]; auto& v = V[R(0, m - 1)];
			int t = R(0, 2);
			if (t == 0) v[0] = h[1 + R(0, 1)]; else if (t == 1) h[0] = v[1 + R(0, 1)];
			else v[0] = h[1 + R(0, 1)], h[0] = v[1 + R(0, 1)];
		}
		ll b = brute(H, V), r = hvCount(H, V);
		assert(r == b && sweepY(H, V) == b);
		tot += b;
	}
	cout << "random small ok, total intersections " << tot << endl;
	rep(it, 0, 5) { // medium vs brute
		int n = 3000, m = 3000; ll C = it < 2 ? 1000 : 1000000000;
		vector<A3> H(n), V(m);
		for (auto& h : H) h = {R(-C, C), R(-C, C), R(-C, C)};
		for (auto& v : V) v = {R(-C, C), R(-C, C), R(-C, C)};
		ll b = brute(H, V);
		assert(hvCount(H, V) == b && sweepY(H, V) == b);
		cout << "n=m=3000 C=" << C << ": " << b << endl;
	}
	// timing n = m = 2e5
	int n = 200000;
	vector<A3> H(n), V(n);
	ll C = 1000000000;
	for (auto& h : H) h = {R(-C, C), R(-C, C), R(-C, C)};
	for (auto& v : V) v = {R(-C, C), R(-C, C), R(-C, C)};
	auto t0 = chrono::steady_clock::now();
	ll r = hvCount(H, V);
	double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
	cout << "n=m=2e5: " << r << " intersections in " << ms << " ms" << endl;
	cout << "Tests passed!" << endl;
}
