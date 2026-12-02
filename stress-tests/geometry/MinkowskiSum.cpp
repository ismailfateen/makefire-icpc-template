#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/MinkowskiSum.h"

vector<P> canon(vector<P> v) {
	rotate(v.begin(), min_element(all(v), [](P p, P q) { return tie(p.y, p.x) < tie(q.y, q.x); }), v.end());
	return v;
}
vector<P> randPoly(int C) {
	int k = rnd(1, 12); vector<P> pts;
	int mode = rnd(0, 3);
	rep(i, 0, k) {
		if (mode == 0) { ll x = rnd(-C, C); pts.push_back(P(x, 2 * x + 1)); } // collinear -> segment
		else pts.push_back(P(rnd(-C, C), rnd(-C, C)));
	}
	return convexHull(pts);
}
int main() {
	int big = 0;
	rep(it, 0, 20000) {
		int C = it < 10000 ? 3 : 1000;
		auto a = randPoly(C), b = randPoly(C);
		auto r = minkowski(a, b);
		vector<P> all_;
		for (P p : a) for (P q : b) all_.push_back(p + q);
		auto h = convexHull(all_);
		assert(canon(r) == canon(h));
		big = max(big, sz(r));
	}
	printf("Minkowski OK (max size %d)\n", big);
}
