#include "../utilities/template.h"

#include "../../content/geometry/CircleLens.h"
#include "../../content/geometry/CircleUnion.h"

mt19937_64 rng(7);
double U(double a, double b) { return uniform_real_distribution<double>(a, b)(rng); }
ll R(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

// numeric integration over x of the length of the common vertical chord,
// split at critical x, cos-substitution removes sqrt endpoint singularities
double numLens(P a, double r1, P b, double r2) {
	vector<double> xs = {a.x - r1, a.x + r1, b.x - r2, b.x + r2};
	double d = (b - a).dist();
	if (d > 0 && d < r1 + r2 && d > abs(r1 - r2)) {
		double x = (d*d + r1*r1 - r2*r2) / (2*d), h = sqrt(max(0., r1*r1 - x*x));
		P m = a + (b - a) * (x / d), per = (b - a).perp() * (h / d);
		xs.push_back((m + per).x), xs.push_back((m - per).x);
	}
	sort(all(xs));
	auto f = [&](double x) {
		double h1 = r1*r1 - (x - a.x)*(x - a.x), h2 = r2*r2 - (x - b.x)*(x - b.x);
		if (h1 <= 0 || h2 <= 0) return 0.;
		h1 = sqrt(h1), h2 = sqrt(h2);
		return max(0., min(a.y + h1, b.y + h2) - max(a.y - h1, b.y - h2));
	};
	double res = 0;
	rep(s, 0, sz(xs) - 1) {
		double x0 = xs[s], x1 = xs[s + 1];
		if (x1 - x0 < 1e-15) continue;
		// composite 5-point Gauss-Legendre in theta
		static const double gx[5] = {0, -0.5384693101056831, 0.5384693101056831, -0.9061798459386640, 0.9061798459386640};
		static const double gw[5] = {0.5688888888888889, 0.4786286704993665, 0.4786286704993665, 0.2369268850561891, 0.2369268850561891};
		int N = 300;
		double acc = 0, hp = M_PI / N;
		rep(k, 0, N) rep(g, 0, 5) {
			double th = hp * (k + 0.5 + gx[g] / 2);
			double x = x0 + (x1 - x0) * (1 - cos(th)) / 2;
			acc += gw[g] / 2 * hp * f(x) * (x1 - x0) / 2 * sin(th);
		}
		res += acc;
	}
	return res;
}

int main() {
	// helper identities
	rep(it, 0, 100000) {
		double r = U(0.01, 100), t = U(0, 2 * M_PI);
		double sg = segArea(r, t), cp = capArea(r, r * cos(t / 2));
		assert(abs(sg - cp) < 1e-9 * r * r);
		// segment = sector - triangle (signed)
		assert(abs(sg - (sectorArea(r, t) - r * r * sin(t) / 2)) < 1e-9 * r * r);
		double h = U(-r, r);
		assert(abs(capArea(r, h) + capArea(r, -h) - M_PI * r * r) < 1e-9 * r * r);
	}
	assert(capArea(2, 5) == 0 && abs(capArea(2, -5) - 4 * M_PI) < 1e-12);
	assert(capArea(0, 0) == 0);
	// exact special cases
	assert(lensArea(P(0, 0), 1, P(2, 0), 1) == 0); // ext tangent
	assert(lensArea(P(0, 0), 1, P(5, 0), 1) == 0);
	assert(abs(lensArea(P(0, 0), 3, P(1, 0), 2) - 4 * M_PI) < 1e-12); // int tangent
	assert(abs(lensArea(P(1, 1), 3, P(1, 1), 3) - 9 * M_PI) < 1e-12); // identical
	assert(abs(lensArea(P(1, 1), 3, P(1, 1), 1) - M_PI) < 1e-12); // concentric
	assert(lensArea(P(0, 0), 0, P(0, 0), 3) == 0);
	// two unit circles at distance 1: 2pi/3 - sqrt(3)/2
	assert(abs(lensArea(P(0, 0), 1, P(1, 0), 1) - (2 * M_PI / 3 - sqrt(3) / 2)) < 1e-12);

	double worstCov = 0, worstNum = 0;
	int cnt[4] = {};
	rep(it, 0, 1200000) {
		P a, b; double r1, r2;
		int ty = it % 6;
		if (ty < 3) { // small integer -> many tangent/nested/identical
			a = P(R(-4, 4), R(-4, 4)), b = P(R(-4, 4), R(-4, 4));
			r1 = R(0, 5), r2 = R(0, 5);
			if (ty == 2) b = a, r2 = R(0, 1) ? r1 : r2;
		} else {
			double S = ty == 3 ? 1 : ty == 4 ? 1e3 : 1e-2;
			a = P(U(-S, S), U(-S, S)), b = P(U(-S, S), U(-S, S));
			r1 = U(0, S), r2 = U(0, S);
		}
		double L = lensArea(a, r1, b, r2), sc = max({1., r1 * r1, r2 * r2});
		double d = (b - a).dist();
		cnt[d >= r1 + r2 ? 0 : d <= abs(r1 - r2) ? (a == b && r1 == r2 ? 3 : 1) : 2]++;
		assert(L >= 0 && L <= M_PI * min(r1, r2) * min(r1, r2) + 1e-9 * sc);
		if (r1 > 0 && r2 > 0) {
			vector<P> c = {a, b}; vector<double> r = {r1, r2};
			auto cov = circleCover(c, r);
			double e1 = abs(cov[2] - L), e2 = abs(M_PI * (r1*r1 + r2*r2) - cov[1] - L);
			worstCov = max(worstCov, max(e1, e2) / sc);
			assert(max(e1, e2) < 1e-9 * sc);
		}
		if (it % 61 == 0) {
			double n = numLens(a, r1, b, r2);
			worstNum = max(worstNum, abs(n - L) / sc);
			if (abs(n - L) >= 1e-9 * sc) { cout << setprecision(17) << a << r1 << " " << b << r2 << " " << n << " " << L << " " << circleCover(*new vector<P>{a, b}, *new vector<double>{r1, r2})[2] << endl; return 1; }
		}
	}
	cout << "disjoint " << cnt[0] << " nested " << cnt[1] << " proper " << cnt[2]
		<< " identical " << cnt[3] << endl;
	cout << "worst vs circleCover " << worstCov << ", vs numeric " << worstNum << endl;
	// Monte Carlo
	rep(t, 0, 5) {
		P a(U(-1, 1), U(-1, 1)), b = a + P(U(-1, 1), U(-1, 1));
		double r1 = U(0.5, 1.5), r2 = U(0.5, 1.5), L = lensArea(a, r1, b, r2);
		ll in = 0, N = 20000000;
		rep(k, 0, N) {
			P q(a.x + U(-r1, r1), a.y + U(-r1, r1));
			in += (q - a).dist2() <= r1 * r1 && (q - b).dist2() <= r2 * r2;
		}
		double mc = 4 * r1 * r1 * in / N, sd = 4 * r1 * r1 * sqrt(0.25 / N);
		cout << "MC " << mc << " exact " << L << " (" << abs(mc - L) / sd << " sd)" << endl;
		assert(abs(mc - L) < 5 * sd);
	}
	cout << "Tests passed!" << endl;
}
