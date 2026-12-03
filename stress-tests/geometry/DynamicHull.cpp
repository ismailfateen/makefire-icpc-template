#include "../utilities/template.h"
#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/PointInsideHull.h"
#include "../../content/geometry/DynamicHull.h"

int main() {
	mt19937 rng(3);
	auto rnd = [&](int lo, int hi) { return lo + int(rng() % (hi-lo+1)); };
	ll checks = 0;
	rep(it,0,20000) {
		int n = rnd(1, 25), G = rnd(0, 6), mode = rnd(0, 3);
		DynamicHull H;
		vector<P> pts;
		ll a = rnd(-3, 3), b = rnd(-3, 3);
		rep(i,0,n) {
			P p(rnd(-G, G), rnd(-G, G));
			if (mode == 1) p.y = a * p.x + b; // collinear
			if (mode == 2) p.x = 1; // vertical line
			if (mode == 3 && i && rnd(0, 1)) p = pts[rnd(0, i - 1)];
			H.add(p), pts.push_back(p);
			vector<P> h = convexHull(pts);
			// vertex sets equal
			vector<P> v;
			for (auto [x, y] : H.up.h) v.push_back(P(x, y));
			for (auto [x, y] : H.lo.h) v.push_back(P(x, -y));
			sort(all(v)), v.erase(unique(all(v)), v.end());
			vector<P> hs = h; sort(all(hs));
			assert(v == hs);
			rep(q,0,10) {
				P r(rnd(-G - 1, G + 1), rnd(-G - 1, G + 1));
				if (mode == 1 && q % 2) r.y = a * r.x + b;
				if (mode == 2 && q % 2) r.x = 1;
				if (q == 0) r = pts[rnd(0, i)];
				assert(H.inside(r) == inHull(h, r, false));
				checks++;
			}
		}
	}
	DynamicHull E;
	assert(!E.inside(P(0, 0)));
	// extreme coordinates
	const ll M = 1e9;
	DynamicHull X;
	vector<P> c{P(-M,-M), P(M,-M), P(M,M), P(-M,M), P(0, M), P(M, 0)};
	for (P p : c) X.add(p);
	assert(X.inside(P(M, M)) && X.inside(P(0, 0)) && X.inside(P(-M, 5)));
	assert(!X.inside(P(M + 1, 0)) && !X.inside(P(0, -M - 1)));
	assert(sz(X.up.h) == 2 && sz(X.lo.h) == 2);
	// timing: 2e5 inserts + 2e5 queries, points on a big circle
	// (many hull vertices) mixed with random points
	auto t = clock();
	DynamicHull T; int cnt = 0;
	rep(i,0,200000) {
		double ang = (double)rng() / 4294967296.0 * 2 * M_PI;
		P p = i % 2 ? P(rnd(-M, M) / 2, rnd(-M, M) / 2)
			: P(ll(M * cos(ang)), ll(M * sin(ang)));
		T.add(p);
		cnt += T.inside(P(rnd(-M, M), rnd(-M, M)));
	}
	cout << "2e5 ins+queries: " << (double)(clock()-t)/CLOCKS_PER_SEC
		<< "s, hull size " << sz(T.up.h) + sz(T.lo.h) << ", in " << cnt
		<< ", checks " << checks << endl;
	cout << "Tests passed!" << endl;
}
