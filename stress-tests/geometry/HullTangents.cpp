#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/geometry/HullTangents.h"
#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/PointInsideHull.h"

int main() {
	long long checks = 0;
	rep(it,0,200000) {
		int C = rnd(1, 20), m = rnd(3, 30);
		vector<P> pts(m);
		for (auto& p : pts) p = P(rnd(-C, C), rnd(-C, C));
		auto h = convexHull(pts);
		if (sz(h) < 3) continue;
		rotate(h.begin(), h.begin() + rnd(0, sz(h) - 1), h.end());
		rep(q,0,10) {
			P p(rnd(-2 * C - 2, 2 * C + 2), rnd(-2 * C - 2, 2 * C + 2));
			if (inHull(h, p, false)) continue;
			auto [i, j] = hullTangents(h, p);
			assert(0 <= i && i < sz(h) && 0 <= j && j < sz(h));
			for (P x : h) {
				assert(p.cross(h[i], x) <= 0);
				assert(p.cross(h[j], x) >= 0);
			}
			checks++;
		}
	}
	{
		int n = 1000000; vector<P> pts;
		rep(i,0,n) { double t = 2 * M_PI * i / n; pts.push_back(P(llround(5e8 * cos(t)), llround(5e8 * sin(t)))); }
		auto h = convexHull(pts);
		auto t0 = clock();
		rep(q,0,100000) {
			P p(rnd(-1.5e9, 1.5e9), rnd(-1.5e9, 1.5e9));
			if (p.dist() < 5.05e8) continue;
			auto [i, j] = hullTangents(h, p);
			if (q < 30) for (P x : h) assert(p.cross(h[i], x) <= 0 && p.cross(h[j], x) >= 0);
		}
		fprintf(stderr, "large hull %d: %.3fs\n", sz(h), double(clock() - t0) / CLOCKS_PER_SEC);
	}
	fprintf(stderr, "checks %lld\n", checks);
	cout << "OK" << endl;
}
