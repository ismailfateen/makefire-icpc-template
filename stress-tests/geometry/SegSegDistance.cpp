#include "../utilities/template.h"

#include "../../content/geometry/SegSegDistance.h"
#include "../../content/geometry/SegmentIntersection.h"
#include "../../content/geometry/SegmentDistance.h"

typedef Point<ll> Pl;
typedef __int128 L;
typedef long double LD;
mt19937_64 rng(3);
double U(double a, double b) { return uniform_real_distribution<double>(a, b)(rng); }
ll R(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

template<class F> double tern(F f, int it) {
	double lo = 0, hi = 1;
	rep(k, 0, it) {
		double a = lo + (hi - lo) / 3, b = hi - (hi - lo) / 3;
		if (f(a) < f(b)) hi = b; else lo = a;
	}
	return f((lo + hi) / 2);
}
// fully independent nested ternary
double nested(P a, P b, P c, P d) {
	return tern([&](double s) { P p = a + (b - a) * s;
		return tern([&](double t) { return (c + (d - c) * t - p).dist(); }, 80); }, 80);
}
double dense(P a, P b, P c, P d) {
	int N = 400; double r = 1e18;
	rep(i, 0, N + 1) rep(j, 0, N + 1)
		r = min(r, (a + (b - a) * (i * 1. / N) - c - (d - c) * (j * 1. / N)).dist());
	return r;
}
// exact int128 intersection test (independent of OnSegment / sgn)
L cr(Pl a, Pl b, Pl c) { return (L)(b.x - a.x) * (c.y - a.y) - (L)(b.y - a.y) * (c.x - a.x); }
int sg(L x) { return (x > 0) - (x < 0); }
bool box(Pl a, Pl b, Pl p) { return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y); }
bool interEx(Pl a, Pl b, Pl c, Pl d) {
	int d1 = sg(cr(a, b, c)), d2 = sg(cr(a, b, d)), d3 = sg(cr(c, d, a)), d4 = sg(cr(c, d, b));
	if (d1 * d2 < 0 && d3 * d4 < 0) return true;
	return (!d1 && box(a, b, c)) || (!d2 && box(a, b, d)) || (!d3 && box(c, d, a)) || (!d4 && box(c, d, b));
}
// exact-ish point-segment distance via int128 predicates, long double value
LD ptSegEx(Pl s, Pl e, Pl p) {
	auto D = [](Pl u, Pl v) { return sqrtl((LD)(L)(u.x - v.x) * (L)(u.x - v.x) + (LD)(L)(u.y - v.y) * (L)(u.y - v.y)); };
	L dx = e.x - s.x, dy = e.y - s.y, t = dx * (p.x - s.x) + dy * (p.y - s.y), l2 = dx * dx + dy * dy;
	if (l2 == 0 || t <= 0) return D(p, s);
	if (t >= l2) return D(p, e);
	L c = cr(s, e, p); if (c < 0) c = -c;
	return (LD)c / sqrtl((LD)l2);
}

int main() {
	// exhaustive [-2,2]^8 vs segInter and nested ternary
	ll zero = 0, tot = 0;
	rep(m, 0, 390625) {
		int v[8], mm = m;
		rep(i, 0, 8) v[i] = mm % 5 - 2, mm /= 5;
		Pl a(v[0], v[1]), b(v[2], v[3]), c(v[4], v[5]), d(v[6], v[7]);
		double r = segSegDist(a, b, c, d);
		P A(v[0], v[1]), B(v[2], v[3]), C(v[4], v[5]), D(v[6], v[7]);
		bool in = sz(segInter(a, b, c, d)) > 0;
		assert(in == (r == 0) && in == interEx(a, b, c, d));
		assert(abs(segSegDist(A, B, C, D) - r) < 1e-12);
		if (m % 7 == 0) assert(abs(nested(A, B, C, D) - r) < 1e-9);
		zero += in, tot++;
	}
	cout << "exhaustive " << tot << " (" << zero << " intersecting)" << endl;
	// big coordinates, Point<ll>, exact predicate + accurate distance
	double worstBig = 0; ll bigZero = 0, bigTot = 0;
	const ll B = 1000000000;
	rep(it, 0, 2000000) {
		auto rp = [&]() { return Pl(R(-B, B), R(-B, B)); };
		Pl a = rp(), b = rp(), c = rp(), d = rp();
		auto onLine = [&](Pl s, Pl e, ll lo, ll hi) {
			ll dx = e.x - s.x, dy = e.y - s.y, g = __gcd(llabs(dx), llabs(dy));
			if (!g) return s;
			ll i = R(lo, hi);
			if (R(0, 1)) i = R(0, 1) ? lo : hi;
			return Pl(s.x + i * (dx / g), s.y + i * (dy / g));
		};
		auto gg = [&](Pl s, Pl e) { return __gcd(llabs(e.x - s.x), llabs(e.y - s.y)); };
		int k = it % 8;
		if (k == 1) c = onLine(a, b, -1, gg(a, b) + 1); // c on line ab
		if (k == 2) { c = onLine(a, b, -2, gg(a, b) + 2); d = onLine(a, b, -2, gg(a, b) + 2); } // collinear
		if (k == 3) b = a;
		if (k == 4) { b = a; d = c; }
		if (k == 5) c = b; // shared endpoint
		if (k == 6) { c = onLine(a, b, 0, gg(a, b)); c.x += R(-1, 1), c.y += R(-1, 1); } // near touch
		if (k == 7) { a = Pl(R(-B, B), R(-3, 3)); b = Pl(R(-B, B), R(-3, 3)); c = Pl(R(-B, B), R(-3, 3)); d = Pl(R(-B, B), R(-3, 3)); } // nearly collinear
		bool okc = true;
		for (Pl q : {a, b, c, d}) okc &= llabs(q.x) <= B && llabs(q.y) <= B;
		if (!okc) continue;
		double r = segSegDist(a, b, c, d);
		bool in = interEx(a, b, c, d);
		assert(in == (r == 0));
		if (!in) {
			LD ex = min({ptSegEx(a, b, c), ptSegEx(a, b, d), ptSegEx(c, d, a), ptSegEx(c, d, b)});
			double e = (double)(fabsl(ex - r) / ex);
			worstBig = max(worstBig, e);
			assert(e < 1e-12);
		}
		bigZero += in, bigTot++;
	}
	cout << "Point<ll> 1e9: " << bigTot << " (" << bigZero << " intersecting), worst rel err " << worstBig << endl;
	// doubles, incl. degenerate
	double worst = 0;
	rep(it, 0, 1000000) {
		double S = it % 3 == 0 ? 1 : it % 3 == 1 ? 1e4 : 1e-3;
		auto rp = [&]() { return P(U(-S, S), U(-S, S)); };
		P a = rp(), b = rp(), c = rp(), d = rp();
		int k = it % 6;
		if (k == 1) b = a;
		if (k == 2) d = c + (b - a) * U(-2, 2); // parallel
		if (k == 3) c = a + (b - a) * U(-1, 2), d = a + (b - a) * U(-1, 2); // collinear
		if (k == 4) { P X = a + (b - a) * U(0, 1); d = X + (X - c) * U(0, 2); } // crossing
		double r = segSegDist(a, b, c, d);
		if (!(abs(r - segSegDist(c, d, a, b)) < 1e-12 * S && abs(r - segSegDist(b, a, d, c)) < 1e-12 * S)) { cout << setprecision(17) << it << " k " << k << " " << r << " " << segSegDist(c, d, a, b) << " " << segSegDist(b, a, d, c) << " " << nested(a, b, c, d) << " " << a << b << c << d << endl; return 1; }
		double ref = min({segDist(a, b, c), segDist(a, b, d), segDist(c, d, a), segDist(c, d, b)});
		if (sz(segInter(a, b, c, d))) ref = 0;
		if (k == 3) ref = r; // segInter on doubles can report a false crossing for nearly collinear disjoint segments
		double n = it % 4 == 0 || k == 3 || k == 4 ? nested(a, b, c, d) : r;
		double e = max(abs(r - n), abs(r - ref)) / S;
		worst = max(worst, e);
		assert(e < 1e-9);
		if (k == 4) assert(r < 1e-9 * S);
		if (it % 1000 == 0) { double dn = dense(a, b, c, d); assert(r <= dn + 1e-12 * S && dn - r < 0.01 * S); }
	}
	cout << "double worst rel err " << worst << endl;
	// decimal collinear disjoint (cross products are rounding noise)
	rep(i, 0, 10) rep(j, 0, 10) {
		P u(0.1 * (i + 1), 0.3 * (j + 1));
		double r = segSegDist(P(0, 0), u, u * 2, u * 3);
		assert(abs(r - u.dist()) < 1e-12);
	}
	cout << "Tests passed!" << endl;
}
