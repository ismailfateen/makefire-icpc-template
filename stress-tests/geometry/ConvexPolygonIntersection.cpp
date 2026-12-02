#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/geometry/ConvexPolygonIntersection.h"
#include "../../content/geometry/PolygonCut.h"
#include "../../content/geometry/PolygonArea.h"

vector<P> hull(int C, bool col) {
	vector<pair<ll, ll>> v;
	int m = rnd(3, 12);
	rep(i,0,m) v.push_back({rnd(-C, C), rnd(-C, C)});
	sort(all(v)); v.erase(unique(all(v)), v.end());
	auto cr = [](pair<ll, ll> a, pair<ll, ll> b, pair<ll, ll> c) {
		return (b.first - a.first) * (c.second - a.second) - (b.second - a.second) * (c.first - a.first); };
	vector<pair<ll, ll>> h;
	rep(it,0,2) {
		int s = sz(h);
		for (auto p : v) {
			while (sz(h) >= s + 2 && cr(h[sz(h) - 2], h.back(), p) <= 0) h.pop_back();
			h.push_back(p);
		}
		h.pop_back(); reverse(all(v));
	}
	vector<P> r;
	for (auto [x, y] : h) r.push_back(P(x, y));
	if (col && sz(r) >= 3) {
		vector<P> q;
		rep(i,0,sz(r)) { q.push_back(r[i]); if (rnd(0, 1)) q.push_back((r[i] + r[(i + 1) % sz(r)]) / 2); }
		r = q;
	}
	return r;
}

int main() {
	int nonempty = 0, tot = 0;
	rep(it,0,100000) {
		int C = rnd(1, 15);
		auto a = hull(C, rnd(0, 3) == 0), b = hull(C, rnd(0, 3) == 0);
		if (sz(a) < 3 || sz(b) < 3) continue;
		if (rnd(0, 5) == 0) b = a;
		if (rnd(0, 1)) {
			P sh(rnd(-2 * C, 2 * C), rnd(-2 * C, 2 * C));
			for (P& p : b) p = p + sh;
		}
		tot++;
		vector<P> br = a;
		rep(i,0,sz(b)) br = polygonCut(br, b[(i + 1) % sz(b)], b[i]);
		double want = sz(br) >= 3 ? polygonArea2(br) / 2 : 0;
		auto c = convexInter(a, b, 1e3);
		double got = sz(c) >= 3 ? polygonArea2(c) / 2 : 0;
		assert(abs(got - want) < 1e-6);
		if (want > 1e-6) {
			nonempty++;
			assert(sz(c) >= 3);
			for (P p : c) for (auto* poly : {&a, &b}) rep(i,0,sz(*poly))
				assert((*poly)[i].cross((*poly)[(i + 1) % sz(*poly)], p) > -1e-6);
		}
	}
	{
		int n = 200000; vector<P> a, b;
		rep(i,0,n) {
			double t = 2 * M_PI * i / n;
			a.push_back(P(1e4 * cos(t), 1e4 * sin(t)));
			b.push_back(P(5e3 + 1e4 * cos(t), 1e4 * sin(t)));
		}
		auto t0 = clock(); auto c = convexInter(a, b);
		double ar = polygonArea2(c) / 2, r = 1e4, d = 5e3;
		double want = 2 * r * r * acos(d / 2 / r) - d / 2 * sqrt(4 * r * r - d * d);
		assert(abs(ar - want) < 1e-3 * want);
		fprintf(stderr, "large %.3fs\n", double(clock() - t0) / CLOCKS_PER_SEC);
	}
	fprintf(stderr, "%d cases, %d nonempty\n", tot, nonempty);
	cout << "OK" << endl;
}
