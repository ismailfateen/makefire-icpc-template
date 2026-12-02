#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/geometry/MinAreaRectangle.h"
#include "../../content/geometry/ConvexHull.h"

typedef Point<double> D;
array<double, 2> brute(vector<P>& h) {
	int n = sz(h); array<double, 2> r{1e300, 1e300};
	rep(i,0,n) {
		P d = h[(i + 1) % n] - h[i];
		if (d == P()) continue;
		double L = d.dist(), lo = 1e300, hi = -1e300, H = 0;
		for (P p : h) {
			double t = d.dot(p - h[i]) / L;
			lo = min(lo, t), hi = max(hi, t), H = max(H, d.cross(p - h[i]) / L);
		}
		r[0] = min(r[0], H * (hi - lo)), r[1] = min(r[1], 2 * (H + hi - lo));
	}
	return r;
}

int main() {
	int cnt = 0;
	rep(it,0,200000) {
		int C = it < 100000 ? rnd(1, 10) : rnd(1, 1000000), m = rnd(2, 30);
		vector<P> pts(m);
		for (auto& p : pts) p = P(rnd(-C, C), rnd(-C, C));
		auto h = convexHull(pts);
		if (sz(h) < 2) continue;
		rotate(h.begin(), h.begin() + rnd(0, sz(h) - 1), h.end());
		auto want = brute(h);
		double sc = max(1.0, (double)C * C);
		rep(per,0,2) {
			auto r = minRect(h, per);
			D e1 = r[1] - r[0], e2 = r[3] - r[0];
			assert(abs((r[2] - r[1]).x - e2.x) < 1e-6 * C && abs((r[2] - r[1]).y - e2.y) < 1e-6 * C);
			assert(abs(e1.dot(e2)) < 1e-6 * sc);
			double w = e1.dist(), hh = e2.dist();
			double val = per ? 2 * (w + hh) : w * hh;
			assert(abs(val - want[per]) < 1e-6 * (per ? C : sc));
			assert(e1.cross(e2) >= -1e-6 * sc);
			for (P p : h) {
				D q(p.x, p.y);
				rep(k,0,4) if ((r[(k + 1) % 4] - r[k]).dist() > 1e-9)
					assert(r[k].cross(r[(k + 1) % 4], q) / (r[(k + 1) % 4] - r[k]).dist() > -1e-6 * C);
			}
		}
		cnt++;
	}
	{
		vector<P> pts;
		rep(i,0,1000000) { double t = 2 * M_PI * i / 1e6; pts.push_back(P(llround(1e9 * cos(t)), llround(5e8 * sin(t)))); }
		auto h = convexHull(pts);
		auto t0 = clock(); auto r = minRect(h);
		double a = (r[1] - r[0]).dist() * (r[3] - r[0]).dist();
		assert(abs(a - 2e18) < 1e-6 * 2e18);
		fprintf(stderr, "large hull %d: %.3fs\n", sz(h), double(clock() - t0) / CLOCKS_PER_SEC);
	}
	fprintf(stderr, "%d cases\n", cnt);
	cout << "OK" << endl;
}
