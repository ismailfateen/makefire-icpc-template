#include "../utilities/template.h"

#include "../../content/geometry/Geometry3D.h"

mt19937_64 rng(5);
double U(double a, double b) { return uniform_real_distribution<double>(a, b)(rng); }
ll R(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

template<class F> double tern(double lo, double hi, F f, int it) {
	rep(k, 0, it) {
		double a = lo + (hi - lo) / 3, b = hi - (hi - lo) / 3;
		if (f(a) < f(b)) hi = b; else lo = a;
	}
	return f((lo + hi) / 2);
}
// independent point-segment (ternary) and seg-seg (nested ternary)
double ptSegT(P3 s, P3 e, P3 p, int it = 100) {
	return tern(0, 1, [&](double t) { return (s + (e - s) * t - p).dist(); }, it);
}
double segSegT(P3 a, P3 b, P3 c, P3 d) {
	return tern(0, 1, [&](double s) { return ptSegT(c, d, a + (b - a) * s, 60); }, 60);
}
// outer ternary + exact inner
double segSegT2(P3 a, P3 b, P3 c, P3 d) {
	return tern(0, 1, [&](double s) { return segDist3(c, d, a + (b - a) * s); }, 100);
}
double dense(P3 a, P3 b, P3 c, P3 d) {
	int N = 300; double r = 1e18;
	rep(i, 0, N + 1) rep(j, 0, N + 1)
		r = min(r, (a + (b - a) * (i * 1. / N) - c - (d - c) * (j * 1. / N)).dist());
	return r;
}
P3 rp(double S) { return P3(U(-S, S), U(-S, S), U(-S, S)); }
P3 ip(int S) { return P3(R(-S, S), R(-S, S), R(-S, S)); }

int main() {
	double w[8] = {};
	auto upd = [&](int k, double e) { w[k] = max(w[k], e); };
	int cnt[3] = {};
	rep(it, 0, 1000000) {
		double S = it % 3 == 0 ? 1 : it % 3 == 1 ? 1e3 : 1e-3;
		P3 a = rp(S), b = rp(S), c = rp(S), x = rp(S);
		if (it % 4 == 0) a = ip(3) * S, b = ip(3) * S, c = ip(3) * S, x = ip(3) * S;
		Plane pl = plane(a, b, c);
		double n = pl.n.dist();
		if (n < 1e-6 * S * S) { // collinear -> zero normal when exact
			if (it % 4 == 0 && (b - a).cross(c - a).dist2() == 0) assert(pl.n.dist2() == 0);
			continue;
		}
		// plane contains a, b, c; normal orientation: a, b, c ccw seen from +n
		rep(k, 0, 3) { P3 q = k == 0 ? a : k == 1 ? b : c; upd(0, abs(planeDist(pl, q)) / S); assert(abs(planeDist(pl, q)) < 1e-9 * S); }
		P3 top = (a + b + c) / 3 + pl.n / n * S;
		assert(planeDist(pl, top) > 0);
		assert((b - a).cross(c - a).dot(top - a) > 0);
		// signed distance vs projection and vs brute (min over plane via 2D ternary not needed: projection check)
		double h = planeDist(pl, x);
		P3 pr = planeProj(pl, x);
		upd(1, abs(planeDist(pl, pr)) / S); assert(abs(planeDist(pl, pr)) < 1e-9 * S);
		upd(1, abs((x - pr).dist() - abs(h)) / S); assert(abs((x - pr).dist() - abs(h)) < 1e-9 * S);
		upd(1, (x - pr).cross(pl.n).dist() / n / S); assert((x - pr).cross(pl.n).dist() / n < 1e-9 * S);
		// independent: distance = |det(b-a, c-a, x-a)| / |n|, sign = sign of det
		double det = (b - a).cross(c - a).dot(x - a);
		upd(1, abs(det / n - h) / S); assert(abs(det / n - h) < 1e-9 * S);
		// line-plane
		P3 s = rp(S), e = rp(S);
		int ty = it % 5;
		if (ty == 1) e = s + (b - a) * U(-2, 2) + (c - a) * U(-2, 2); // parallel
		if (ty == 2) s = a + (b - a) * U(-2, 2) + (c - a) * U(-2, 2), e = s + (b - a) * U(-2, 2) + (c - a) * U(-2, 2); // in plane
		if (ty == 3) s = x, e = x + pl.n; // perpendicular
		if (s == e) continue;
		auto [t, q] = linePlane(pl, s, e);
		cnt[t + 1]++;
		if (ty == 1 && abs(planeDist(pl, s)) > 1e-6 * S) assert(t == 0);
		if (ty == 2) assert(t == -1);
		if (ty == 0 || ty == 3 || ty == 4) {
			// skip near-parallel random
			double sn = abs(pl.n.dot(e - s)) / n / (e - s).dist();
			if (sn > 1e-3) {
				assert(t == 1);
				double sc = S / sn;
				upd(2, abs(planeDist(pl, q)) / sc); assert(abs(planeDist(pl, q)) < 1e-9 * sc);
				upd(2, lineDist3(s, e, q) / sc); assert(lineDist3(s, e, q) < 1e-9 * sc);
				if (ty == 3) { upd(2, (q - pr).dist() / S); assert((q - pr).dist() < 1e-9 * S); }
			}
		}
	}
	cout << "linePlane in-plane/parallel/hit " << cnt[0] << " " << cnt[1] << " " << cnt[2] << endl;
	// distances
	int segCases = 0;
	rep(it, 0, 1000000) {
		double S = it % 3 == 0 ? 1 : it % 3 == 1 ? 1e3 : 1e-3;
		P3 a = rp(S), b = rp(S), c = rp(S), d = rp(S), p = rp(S);
		int ty = it % 8;
		if (ty == 0) a = ip(2) * S, b = ip(2) * S, c = ip(2) * S, d = ip(2) * S, p = ip(2) * S;
		if (ty == 1) b = a; // zero-length
		if (ty == 2) d = c + (b - a) * U(-2, 2); // parallel
		if (ty == 3) c = a + (b - a) * U(-1, 0.5), d = a + (b - a) * U(0.5, 2); // collinear overlap
		if (ty == 7) c = a + (b - a) * U(-1, 2), d = a + (b - a) * U(-1, 2); // collinear
		if (ty == 4) { P3 X = a + (b - a) * U(0, 1); if (it % 16 == 12) c = X - (b - a) * U(0.1, 1) + rp(S) * pow(10., -(double)R(3, 12)); d = X + (X - c) * U(0.1, 2); } // intersect, also tiny angle
		if (ty == 5) c = b; // touching endpoints
		if (ty == 6) d = c, p = a + (b - a) * U(-1, 2);
		// point-line / point-segment
		double ld = lineDist3(a, b, p), sd = segDist3(a, b, p);
		double lb = a == b ? (p - a).dist() : tern(-1e7, 1e7, [&](double t) { return (a + (b - a) * t - p).dist(); }, 300);
		double sb = ptSegT(a, b, p);
		upd(3, abs(ld - lb) / S), upd(3, abs(sd - sb) / S);
		assert(abs(ld - lb) < 1e-9 * S && abs(sd - sb) < 1e-9 * S && ld <= sd + 1e-12 * S);
		// segment-segment
		double r = segSegDist3(a, b, c, d), b2 = segSegT2(a, b, c, d);
		if (!(abs(r - b2) < 1e-9 * S)) { cout << setprecision(17) << it << " ty " << ty << " r " << r << " b2 " << b2 << " nested " << segSegT(a, b, c, d) << " dense " << dense(a, b, c, d) << " S " << S << endl; for (P3 q : {a, b, c, d}) cout << q.x << " " << q.y << " " << q.z << endl; return 1; }
		upd(7, max(abs(r - segSegDist3(c, d, a, b)), abs(r - segSegDist3(b, a, d, c))) / S); assert(abs(r - segSegDist3(c, d, a, b)) < 1e-9 * S && abs(r - segSegDist3(b, a, d, c)) < 1e-9 * S);
		if (ty == 3 || ty == 4 || ty == 5) { upd(4, r / S); assert(r < 1e-9 * S); }
		if (it % 10 == 0) { double b1 = segSegT(a, b, c, d); upd(5, abs(r - b1) / S); assert(abs(r - b1) < 1e-8 * S); segCases++; }
		if (it % 2000 == 0) { double dn = dense(a, b, c, d); assert(r <= dn + 1e-12 * S && dn - r < 0.02 * S); }
		// line-line
		if (a == b || c == d) continue;
		double ll_ = lineLineDist(a, b, c, d);
		P3 ua = (b - a) / (b - a).dist(); double lbb, RG = (ty == 2 || ty == 3) ? 10 * S : 1e5 * S; lbb = tern(-RG, RG, [&](double t) { return lineDist3(c, d, a + ua * t); }, 300);
		double sinang = (b - a).cross(d - c).dist() / (b - a).dist() / (d - c).dist();
		if (ty == 2 || ty == 3 || sinang > 1e-3) {
			upd(6, abs(ll_ - lbb) / S); if (!(abs(ll_ - lbb) < 1e-8 * S)) { cout << setprecision(17) << it << " ty " << ty << " " << ll_ << " " << lbb << " sin " << sinang << " S " << S << endl; return 1; }
		}
		if (!(ll_ <= r + 1e-8 * S)) { cout << setprecision(17) << "LL " << ll_ << " r " << r << " sin " << sinang << " S " << S << " ty " << ty << endl; return 1; }
		if (ty == 3 || ty == 4) assert(ll_ < 1e-8 * S);
	}
	cout << "nested ternary cases " << segCases << endl;
	cout << "worst rel err: plane " << w[0] << " proj " << w[1] << " linePlane " << w[2] << " ptline/seg " << w[3]
		<< " segseg " << w[4] << " segseg nested " << w[5] << " lineline " << w[6] << " symm " << w[7] << endl;
	// exact small examples
	assert(abs(lineLineDist(P3(0, 0, 0), P3(1, 0, 0), P3(0, 0, 3), P3(0, 1, 3)) - 3) < 1e-12);
	assert(abs(lineLineDist(P3(0, 0, 0), P3(1, 0, 0), P3(5, 2, 0), P3(7, 2, 0)) - 2) < 1e-12);
	assert(abs(segSegDist3(P3(0, 0, 0), P3(1, 0, 0), P3(3, 0, 0), P3(4, 0, 0)) - 2) < 1e-12);
	assert(abs(segSegDist3(P3(0, 0, 0), P3(0, 0, 0), P3(0, 0, 0), P3(0, 0, 0))) < 1e-12);
	auto [t, q] = linePlane(plane(P3(0, 0, 1), P3(1, 0, 1), P3(0, 1, 1)), P3(2, 3, 0), P3(2, 3, 5));
	assert(t == 1 && (q - P3(2, 3, 1)).dist() < 1e-12);
	assert(linePlane(plane(P3(0, 0, 1), P3(1, 0, 1), P3(0, 1, 1)), P3(2, 3, 0), P3(5, 3, 0)).first == 0);
	assert(linePlane(plane(P3(0, 0, 1), P3(1, 0, 1), P3(0, 1, 1)), P3(2, 3, 1), P3(5, 3, 1)).first == -1);
	cout << "Tests passed!" << endl;
}
