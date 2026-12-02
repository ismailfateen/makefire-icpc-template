#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/geometry/CircleUnion.h"

// numeric: integrate over x of length covered by >= k, strips between critical x
vector<double> brute(vector<P>& c, vector<double>& r) {
	int n = sz(c);
	vector<double> xs, res(n + 1);
	rep(i,0,n) xs.push_back(c[i].x - r[i]), xs.push_back(c[i].x + r[i]);
	rep(i,0,n) rep(j,0,n) if (i != j) {
		double d = (c[j] - c[i]).dist();
		if (d == 0 || d > r[i] + r[j] || d < abs(r[i] - r[j])) continue;
		double m = (c[j] - c[i]).angle(), w = acos(clamp((r[i]*r[i] + d*d - r[j]*r[j]) / (2*r[i]*d), -1., 1.));
		xs.push_back(c[i].x + r[i] * cos(m + w)), xs.push_back(c[i].x + r[i] * cos(m - w));
	}
	sort(all(xs));
	auto f = [&](double x) {
		vector<pair<double, int>> ev;
		rep(i,0,n) {
			double h = r[i] * r[i] - (x - c[i].x) * (x - c[i].x);
			if (h <= 0) continue;
			h = sqrt(h);
			ev.push_back({c[i].y - h, 1}), ev.push_back({c[i].y + h, -1});
		}
		sort(all(ev));
		vector<double> l(n + 1);
		int cur = 0;
		rep(k,0,sz(ev)) {
			if (k) rep(t,1,cur+1) l[t] += ev[k].first - ev[k-1].first;
			cur += ev[k].second;
		}
		return l;
	};
	static const double gx[5] = {0, -0.5384693101056831, 0.5384693101056831, -0.9061798459386640, 0.9061798459386640};
	static const double gw[5] = {0.5688888888888889, 0.4786286704993665, 0.4786286704993665, 0.2369268850561891, 0.2369268850561891};
	rep(s,0,sz(xs)-1) {
		double x0 = xs[s], x1 = xs[s+1];
		if (x1 - x0 < 1e-12) continue;
		int K = 16;
		rep(q,0,K) {
			double t0 = M_PI * q / K, t1 = M_PI * (q + 1) / K;
			rep(g,0,5) {
				double t = (t0 + t1) / 2 + gx[g] * (t1 - t0) / 2;
				double x = x0 + (x1 - x0) * (1 - cos(t)) / 2, dx = (x1 - x0) * sin(t) / 2;
				auto l = f(x);
				rep(k,1,n+1) res[k] += l[k] * dx * gw[g] * (t1 - t0) / 2;
			}
		}
	}
	return res;
}

int main() {
	double worst = 0;
	rep(it,0,25000) {
		int n = it < 20000 ? rnd(0, 6) : rnd(7, 14), C = rnd(1, 6);
		vector<P> c(n); vector<double> r(n);
		rep(i,0,n) {
			if (i && rnd(0, 4) == 0) { int j = rnd(0, i - 1); c[i] = c[j]; r[i] = rnd(0, 1) ? r[j] : rnd(0, 2 * C); }
			else c[i] = P(rnd(-C, C), rnd(-C, C)), r[i] = rnd(0, 2 * C);
			if (rnd(0, 3) == 0) r[i] += rnd(0, 1000) / 997.0;
			if (rnd(0, 5) == 0) c[i] = c[i] + P(rnd(0, 1000) / 991.0, rnd(0, 1000) / 983.0);
		}
		auto a = circleCover(c, r), b = brute(c, r);
		assert(sz(a) == n + 1);
		rep(k,1,n+1) {
			double e = abs(a[k] - b[k]);
			worst = max(worst, e / max(1.0, b[k]));
			if (e > 1e-5 * max(1.0, b[k])) {
				printf("n=%d k=%d got %.9f want %.9f\n", n, k, a[k], b[k]);
				rep(i,0,n) printf("%f %f %f\n", c[i].x, c[i].y, r[i]);
				assert(0);
			}
		}
	}
	// single, two disjoint, known values
	{ vector<P> c = {P(1, 2)}; vector<double> r = {3}; assert(abs(circleCover(c, r)[1] - 9 * M_PI) < 1e-9); }
	{
		int n = 2000; vector<P> c(n); vector<double> r(n);
		rep(i,0,n) c[i] = P(rnd(-1000, 1000) / 10.0, rnd(-1000, 1000) / 10.0), r[i] = rnd(1, 300) / 10.0;
		auto t0 = clock(); auto a = circleCover(c, r);
		fprintf(stderr, "large n=%d: %.3fs union=%.3f\n", n, double(clock() - t0) / CLOCKS_PER_SEC, a[1]);
		rep(k,1,n) assert(a[k] >= a[k+1] - 1e-6);
	}
	fprintf(stderr, "worst rel err %.3g\n", worst);
	cout << "OK" << endl;
}
