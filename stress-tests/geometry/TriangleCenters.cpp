#include "../utilities/template.h"

#include "../../content/geometry/TriangleCenters.h"

typedef Point<ll> Pl;
typedef __int128 L;
mt19937_64 rng(11);
double U(double a, double b) { return uniform_real_distribution<double>(a, b)(rng); }
ll R(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

L cr(Pl a, Pl b, Pl c) { return (L)(b.x - a.x) * (c.y - a.y) - (L)(b.y - a.y) * (c.x - a.x); }
L ab(L x) { return x < 0 ? -x : x; }
// p on closed segment s-e, independent int128 check
bool onS(Pl s, Pl e, Pl p) {
	if (cr(s, e, p) != 0) return false;
	return min(s.x, e.x) <= p.x && p.x <= max(s.x, e.x) && min(s.y, e.y) <= p.y && p.y <= max(s.y, e.y);
}
// brute: area decomposition
int bruteTri(Pl a, Pl b, Pl c, Pl p) {
	bool bd = onS(a, b, p) || onS(b, c, p) || onS(c, a, p);
	if (bd) return 0;
	if (cr(a, b, c) == 0) return -1;
	return ab(cr(a, b, p)) + ab(cr(b, c, p)) + ab(cr(c, a, p)) == ab(cr(a, b, c)) ? 1 : -1;
}
double lineD(P a, P b, P p) { return abs((b - a).cross(p - a)) / (b - a).dist(); }
// orthocenter independently: intersect altitude from A and from B
P orthoBrute(P A, P B, P C) {
	// H = A + t*perp(C-B), (H - B).(C - A) = 0
	P d1 = (C - B).perp(), d2 = C - A;
	double t = (B - A).dot(d2) / d1.dot(d2);
	return A + d1 * t;
}

int main() {
	// exhaustive small inTri
	ll cnt[3] = {};
	rep(m, 0, 1 << 16) {
		int v[8]; int mm = m;
		rep(i, 0, 8) v[i] = mm % 4 - 1, mm /= 4; // [-1,2]
		Pl a(v[0], v[1]), b(v[2], v[3]), c(v[4], v[5]), p(v[6], v[7]);
		int r = inTri(a, b, c, p);
		assert(r == bruteTri(a, b, c, p));
		cnt[r + 1]++;
	}
	rep(it, 0, 2000000) {
		ll S = it % 2 ? 1000000000 : 5;
		Pl a(R(-S, S), R(-S, S)), b(R(-S, S), R(-S, S)), c(R(-S, S), R(-S, S)), p(R(-S, S), R(-S, S));
		int k = it % 7;
		auto onLine = [&](Pl s, Pl e) { // lattice point on line s-e near segment
			ll dx = e.x - s.x, dy = e.y - s.y, g = __gcd(llabs(dx), llabs(dy));
			if (!g) return s;
			ll i = R(-1, 1) + (R(0, 1) ? R(0, g) : (R(0, 1) ? 0 : g));
			return Pl(s.x + i * (dx / g), s.y + i * (dy / g));
		};
		if (k == 1) p = onLine(a, b);
		if (k == 2) { c = onLine(a, b); p = onLine(a, c); } // degenerate tri
		if (k == 3) { b = a; c = R(0, 1) ? a : c; p = R(0, 1) ? a : onLine(a, c); }
		if (k == 4) p = R(0, 2) == 0 ? a : R(0, 1) ? b : c;
		if (llabs(p.x) > S || llabs(p.y) > S || llabs(c.x) > S || llabs(c.y) > S) continue;
		int r = inTri(a, b, c, p);
		assert(r == bruteTri(a, b, c, p));
		cnt[r + 1]++;
	}
	cout << "inTri out/bd/in: " << cnt[0] << " " << cnt[1] << " " << cnt[2] << endl;

	double worst = 0; int used = 0;
	rep(it, 0, 1000000) {
		double S = it % 3 == 0 ? 1 : it % 3 == 1 ? 1e3 : 1e-3;
		P A(U(-S, S), U(-S, S)), B(U(-S, S), U(-S, S)), C(U(-S, S), U(-S, S));
		if (it % 5 == 0) A = P(round(A.x * 4 / S), round(A.y * 4 / S)) * S, B = P(round(B.x * 4 / S), round(B.y * 4 / S)) * S, C = P(round(C.x * 4 / S), round(C.y * 4 / S)) * S; // right/isosceles
		double ar = abs(A.cross(B, C)), a = (B - C).dist(), b = (C - A).dist(), c = (A - B).dist();
		double mx = max({a, b, c});
		if (mx == 0 || ar < 1e-2 * mx * mx) continue; // skip near-degenerate
		double tol = 1e-9 * mx; used++;
		int ln = 0; auto chk0 = [&](double e) { worst = max(worst, e / mx); if (!(e < tol)) { cout << "line " << ln << " err " << e / mx << " S " << S << endl; exit(1); } };
#define chk(e) (ln = __LINE__, chk0(e))
		P G = centroid(A, B, C);
		chk(((A - G) + (B - G) + (C - G)).dist());
		// incenter: equidistant (= inRadius) to the 3 lines and strictly inside
		P I = inCenter(A, B, C); double r = inRadius(A, B, C);
		chk(abs(lineD(A, B, I) - r)), chk(abs(lineD(B, C, I) - r)), chk(abs(lineD(C, A, I) - r));
		int o = sgn(A.cross(B, C));
		assert(sgn(A.cross(B, I)) == o && sgn(B.cross(C, I)) == o && sgn(C.cross(A, I)) == o);
		chk(abs(r * (a + b + c) / 2 - ar / 2) / mx); // S = r s
		// excenters: equidistant, beyond the opposite side, inside the angle
		P Ps[3] = {A, B, C};
		rep(k, 0, 3) {
			P X = Ps[k], Y = Ps[(k + 1) % 3], Z = Ps[(k + 2) % 3];
			P E = exCenter(X, Y, Z); double re = exRadius(X, Y, Z);
			chk(abs(lineD(X, Y, E) - re)), chk(abs(lineD(Y, Z, E) - re)), chk(abs(lineD(Z, X, E) - re));
			int oo = sgn(X.cross(Y, Z));
			assert(sgn(Y.cross(Z, E)) == -oo && sgn(X.cross(Y, E)) == oo && sgn(Z.cross(X, E)) == oo);
		}
		// 1/r = 1/ra + 1/rb + 1/rc
		chk(abs(1 / r - 1 / exRadius(A, B, C) - 1 / exRadius(B, C, A) - 1 / exRadius(C, A, B)) * r * r);
		// orthocenter: altitudes, independent construction, Euler line
		P H = orthoCenter(A, B, C), O = ccCenter(A, B, C);
		chk(abs((H - A).dot(B - C)) / mx), chk(abs((H - B).dot(C - A)) / mx), chk(abs((H - C).dot(A - B)) / mx);
		chk((H - orthoBrute(A, B, C)).dist() * 1e-3);
		chk(abs((H - O).cross(G - O)) / max(mx, (H - O).dist()) * 1e-3);
		chk((H - G - (G - O) * 2).dist() * 1e-3);
	}
	cout << used << " triangles, centers worst rel err " << worst << endl;
	// equilateral: all centers coincide
	P A(0, 0), B(2, 0), C(1, sqrt(3.));
	assert((inCenter(A, B, C) - centroid(A, B, C)).dist() < 1e-12);
	assert((orthoCenter(A, B, C) - centroid(A, B, C)).dist() < 1e-12);
	assert(abs(inRadius(A, B, C) - 1 / sqrt(3.)) < 1e-12);
	// 3-4-5: r = 1, excircles 2, 3, 6
	A = P(0, 0), B = P(4, 0), C = P(0, 3);
	assert(abs(inRadius(A, B, C) - 1) < 1e-12 && (inCenter(A, B, C) - P(1, 1)).dist() < 1e-12);
	assert((orthoCenter(A, B, C) - A).dist() < 1e-12);
	vector<double> ex = {exRadius(A, B, C), exRadius(B, C, A), exRadius(C, A, B)};
	sort(all(ex));
	assert(abs(ex[0] - 2) < 1e-12 && abs(ex[1] - 3) < 1e-12 && abs(ex[2] - 6) < 1e-12);
	cout << "Tests passed!" << endl;
}
