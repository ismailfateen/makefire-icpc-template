#include "../utilities/template.h"

#include "../../content/geometry/OnSegment.h"
#include "../../content/geometry/SegmentDistance.h"

typedef Point<ll> Pl;
typedef __int128 L;

// brute: lattice points of segment s..e are s + i*(d/g), i = 0..g
bool bruteOn(Pl s, Pl e, Pl p) {
	ll dx = e.x - s.x, dy = e.y - s.y, g = __gcd(llabs(dx), llabs(dy));
	if (g == 0) return p == s;
	rep(i, 0, g + 1) if (Pl(s.x + i * (dx / g), s.y + i * (dy / g)) == p) return true;
	return false;
}
// exact check with int128: p = s + t(e-s), t in [0,1]
bool exactOn(Pl s, Pl e, Pl p) {
	L ax = e.x - s.x, ay = e.y - s.y, bx = p.x - s.x, by = p.y - s.y;
	if (ax * by - ay * bx != 0) return false;
	if (ax == 0 && ay == 0) return bx == 0 && by == 0;
	L t = ax * bx + ay * by, d = ax * ax + ay * ay;
	return 0 <= t && t <= d;
}

// independent distance: min over endpoints and projection if interior
double bruteDist(P s, P e, P p) {
	double r = min((p - s).dist(), (p - e).dist());
	P d = e - s; double l = d.dist();
	if (l > 0) {
		double t = (p - s).dot(d) / (l * l);
		if (0 <= t && t <= 1) r = min(r, abs(d.cross(p - s)) / l);
	}
	return r;
}
double ternary(P s, P e, P p) {
	double lo = 0, hi = 1;
	rep(it, 0, 200) {
		double a = lo + (hi - lo) / 3, b = hi - (hi - lo) / 3;
		if ((s + (e - s) * a - p).dist() < (s + (e - s) * b - p).dist()) hi = b; else lo = a;
	}
	return (s + (e - s) * lo - p).dist();
}

int main() {
	mt19937_64 rng(9);
	auto R = [&](ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); };
	// OnSegment exhaustive on [-3,3]^2 (incl. s == e)
	ll cnt = 0, yes = 0;
	rep(a, -3, 4) rep(b, -3, 4) rep(c, -3, 4) rep(d, -3, 4) rep(x, -3, 4) rep(y, -3, 4) {
		Pl s(a, b), e(c, d), p(x, y);
		bool r = onSegment(s, e, p);
		assert(r == bruteOn(s, e, p));
		cnt++, yes += r;
	}
	// big coordinates |c| <= 1e9: points on segment and +-1 perturbations
	const ll B = 1e9;
	rep(it, 0, 2000000) {
		Pl s(R(-B, B), R(-B, B)), e, p;
		if (it % 5 == 0) e = s; // degenerate
		else {
			ll g = R(1, 1000), dx = R(-2 * B, 2 * B) / g, dy = R(-2 * B, 2 * B) / g;
			e = Pl(s.x + dx * g, s.y + dy * g);
			if (llabs(e.x) > B || llabs(e.y) > B) { e = Pl(R(-B, B), R(-B, B)); }
		}
		ll dx = e.x - s.x, dy = e.y - s.y, g = __gcd(llabs(dx), llabs(dy));
		if (g) { ll i = R(-2, g + 2); p = Pl(s.x + i * (dx / g), s.y + i * (dy / g)); }
		else p = s;
		if (it % 3 == 0) p.x += R(-1, 1), p.y += R(-1, 1);
		if (it % 7 == 0) p = Pl(R(-B, B), R(-B, B));
		if (llabs(p.x) > B || llabs(p.y) > B) continue;
		bool r = onSegment(s, e, p);
		assert(r == exactOn(s, e, p));
		cnt++, yes += r;
	}
	cout << "onSegment: " << cnt << " cases (" << yes << " true)" << endl;
	// segDist vs independent formula and ternary search
	double worst = 0;
	rep(it, 0, 1000000) {
		double S = it % 3 == 0 ? 1 : it % 3 == 1 ? 1e3 : 1e6;
		auto rd = [&] { return uniform_real_distribution<double>(-S, S)(rng); };
		P s(rd(), rd()), e(rd(), rd()), p(rd(), rd());
		if (it % 10 == 0) e = s;
		if (it % 10 == 1) p = s + (e - s) * uniform_real_distribution<double>(0, 1)(rng);
		if (it % 10 == 2) e = P(s.x, rd()); // vertical
		if (it % 10 == 3) { int k = rng() % 4; P sm[] = {s, e, s, e}; p = sm[k]; } // endpoint
		double r = segDist(s, e, p), b = bruteDist(s, e, p), t = ternary(s, e, p);
		double err = max(abs(r - b), abs(r - t)) / max(1.0, S);
		worst = max(worst, err);
		assert(err < 1e-9);
	}
	// integer grid exhaustive vs exact squared distance with rationals
	rep(a, -3, 4) rep(b, -3, 4) rep(c, -3, 4) rep(d, -3, 4) rep(x, -3, 4) rep(y, -3, 4) {
		P s(a, b), e(c, d), p(x, y);
		double r = segDist(s, e, p);
		assert(abs(r - bruteDist(s, e, p)) < 1e-12);
		if (onSegment(Pl(a, b), Pl(c, d), Pl(x, y))) assert(r < 1e-12);
		else assert(r > 0.1);
	}
	cout << "segDist worst rel err " << worst << endl;
	vector<P> pts(3000000);
	for (auto& q : pts) q = P(uniform_real_distribution<double>(-1e9, 1e9)(rng), uniform_real_distribution<double>(-1e9, 1e9)(rng));
	auto t0 = chrono::steady_clock::now();
	double sum = 0;
	for (int i = 0; i + 2 < sz(pts); i++) sum += segDist(pts[i], pts[i + 1], pts[i + 2]);
	cout << "3e6 segDist: " << chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count() << " ms (" << sum << ")" << endl;
	cout << "Tests passed!" << endl;
}
