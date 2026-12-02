#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/geometry/Voronoi.h"
#include "../../content/geometry/PolygonArea.h"

int main() {
	rep(it,0,5000) {
		int n = rnd(1, 12), C = rnd(1, 50);
		double B = rnd(0, 1) ? 1e3 : 1e5;
		bool line = rnd(0, 4) == 0;
		set<pair<ll, ll>> seen; vector<P> p;
		rep(i,0,n) {
			ll x = rnd(-C, C), y = line ? 2 * x + 1 : rnd(-C, C);
			if (seen.insert({x, y}).second) p.push_back(P(x, y));
		}
		n = sz(p);
		auto cells = voronoi(p, B);
		assert(sz(cells) == n);
		double tot = 0;
		rep(i,0,n) {
			auto& c = cells[i];
			assert(sz(c) >= 3);
			double a = polygonArea2(c) / 2;
			assert(a > 0); tot += a;
			for (P v : c) {
				double di = (v - p[i]).dist();
				rep(j,0,n) assert(di <= (v - p[j]).dist() + 1e-6 * B);
				assert(abs(v.x) <= B + 1e-6 && abs(v.y) <= B + 1e-6);
			}
		}
		assert(abs(tot - 4 * B * B) < 1e-9 * 4 * B * B);
		rep(q,0,20) {
			P x(rnd(-2 * C, 2 * C) + rnd(0, 999) / 1000.0, rnd(-2 * C, 2 * C) + rnd(0, 999) / 1000.0);
			int best = 0;
			rep(j,0,n) if ((x - p[j]).dist() < (x - p[best]).dist()) best = j;
			auto& c = cells[best];
			rep(k,0,sz(c)) assert(c[k].cross(c[(k + 1) % sz(c)], x) >= -1e-6 * B);
		}
	}
	{
		int n = 1000; vector<P> p; set<pair<ll, ll>> seen;
		while (sz(p) < n) { ll x = rnd(-1e4, 1e4), y = rnd(-1e4, 1e4); if (seen.insert({x, y}).second) p.push_back(P(x, y)); }
		auto t0 = clock(); auto cells = voronoi(p, 1e6);
		double tot = 0; for (auto& c : cells) tot += polygonArea2(c) / 2;
		assert(abs(tot - 4e12) < 1e-6 * 4e12);
		fprintf(stderr, "large n=%d: %.3fs\n", n, double(clock() - t0) / CLOCKS_PER_SEC);
	}
	cout << "OK" << endl;
}
