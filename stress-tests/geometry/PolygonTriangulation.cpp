#include "../utilities/template.h"
#include "../../content/geometry/PolygonTriangulation.h"

mt19937 rng(9);
int rnd(int lo, int hi) { return lo + int(rng() % (hi - lo + 1)); }
bool onSeg(P a, P b, P c) { // c on closed segment ab
	return a.cross(b, c) == 0 && (a - c).dot(b - c) <= 0;
}
bool inter(P a, P b, P c, P d) { // closed segments intersect
	ll o1 = sgn(a.cross(b, c)), o2 = sgn(a.cross(b, d));
	ll o3 = sgn(c.cross(d, a)), o4 = sgn(c.cross(d, b));
	if (o1 * o2 < 0 && o3 * o4 < 0) return 1;
	return onSeg(a, b, c) || onSeg(a, b, d) || onSeg(c, d, a) ||
		onSeg(c, d, b);
}
// first bad pair of edges (i, j), or {-1, -1} if simple
pii bad(vector<P>& p) {
	int n = sz(p);
	rep(i,0,n) rep(j,i+1,n) {
		P a = p[i], b = p[(i+1)%n], c = p[j], d = p[(j+1)%n];
		if (j == i + 1 || (i == 0 && j == n - 1)) {
			P x = j == i + 1 ? a : c, m = b, y = j == i + 1 ? d : b;
			if (j != i + 1) m = a;
			if (onSeg(m, x, y) || onSeg(m, y, x)) return {i, j};
		} else if (inter(a, b, c, d)) return {i, j};
	}
	return {-1, -1};
}
ll area2(vector<P>& p) {
	ll A = 0;
	rep(i,0,sz(p)) A += p[i].cross(p[(i+1) % sz(p)]);
	return A;
}
bool inPoly(vector<P>& p, double x, double y) {
	bool in = 0;
	rep(i,0,sz(p)) {
		P a = p[i], b = p[(i+1) % sz(p)];
		if (((double)a.y > y) != ((double)b.y > y) && x < (double)a.x + (double)(b.x
			- a.x) * (y - (double)a.y) / (double)(b.y - a.y)) in = !in;
	}
	return in;
}
double crd(P a, P b, double x, double y) {
	return double(b.x - a.x) * (y - (double)a.y) -
		double(b.y - a.y) * (x - (double)a.x);
}
int typeCnt[2];
vector<P> gen(int N) {
	int n = rnd(3, N), G = rnd(1, N / 2), type = rnd(0, 1);
	vector<P> p;
	if (type == 0) { // star-shaped around origin, rays may repeat
		rep(i,0,n) p.push_back(P(rnd(-G, G), rnd(-G, G)));
		sort(all(p)); p.erase(unique(all(p)), p.end());
		p.erase(remove(all(p), P(0, 0)), p.end());
		auto half = [](P a) { return a.y < 0 || (a.y == 0 && a.x < 0); };
		sort(all(p), [&](P a, P b) {
			if (half(a) != half(b)) return half(a) < half(b);
			ll c = a.cross(b);
			return c ? c > 0 : a.dist2() < b.dist2(); });
	} else { // untangle a random permutation with 2-opt
		rep(i,0,n) p.push_back(P(rnd(-G, G), rnd(-G, G)));
		sort(all(p)); p.erase(unique(all(p)), p.end());
		shuffle(all(p), rng);
		rep(it,0,500) {
			pii e = bad(p);
			if (e.first < 0) break;
			reverse(p.begin() + e.first + 1, p.begin() + e.second + 1);
		}
	}
	if (sz(p) < 3 || bad(p).first >= 0 || area2(p) == 0) return {};
	// add collinear points on edges
	for (P& q : p) q = q * 4;
	vector<P> r;
	rep(i,0,sz(p)) {
		P a = p[i], b = p[(i+1) % sz(p)];
		r.push_back(a);
		int k = rnd(0, 2) ? 0 : rnd(1, 3);
		rep(t,1,k+1) r.push_back(a + (b - a) * t / 4);
	}
	if (rnd(0, 1)) reverse(all(r));
	rotate(r.begin(), r.begin() + rnd(0, sz(r) - 1), r.end());
	assert(bad(r).first < 0);
	typeCnt[type]++;
	return r;
}

int main() {
	int cnt = 0; ll tv = 0;
	vector<P> sq{P(0,0), P(2,0), P(2,2), P(0,2)};
	assert(sz(triangulate(sq)) == 2);
	vector<P> tri{P(0,0), P(1,0), P(2,0), P(0,1)}; // collinear
	assert(sz(triangulate(tri)) == 2);
	while (cnt < 22000) {
		vector<P> p = gen(cnt < 20000 ? 14 : 40);
		if (p.empty()) continue;
		cnt++, tv += sz(p);
		auto T = triangulate(p);
		ll S = 0;
		assert(sz(T) <= sz(p) - 2 && sz(T) >= 1);
		for (auto [a, b, c] : T) {
			ll A = p[a].cross(p[b], p[c]);
			assert(A > 0);
			S += A;
		}
		assert(S == abs(area2(p)));
		// sample points: covered by exactly [inside] triangles
		ll mx = 0; for (P q : p) mx = max({mx, abs(q.x), abs(q.y)});
		rep(k,0,200) {
			double x = (double)rnd(-(int)mx - 1, (int)mx) + 0.318309886,
				y = (double)rnd(-(int)mx - 1, (int)mx) + 0.577215665;
			int c = 0;
			for (auto [a, b, d] : T) c += crd(p[a], p[b], x, y) > 0 &&
				crd(p[b], p[d], x, y) > 0 && crd(p[d], p[a], x, y) > 0;
			assert(c == inPoly(p, x, y));
		}
	}
	// timing: comb, bottom edge full of collinear points, n = 4K+1
	for (int K : {500, 2500}) {
		vector<P> big;
		rep(i,0,2*K+1) big.push_back(P(i, 0));
		big.push_back(P(2*K, 1000));
		for (int i = K - 1; i >= 0; i--)
			big.push_back(P(2*i+1, 1)), big.push_back(P(2*i, 1000));
		assert(bad(big).first < 0);
		auto t = clock();
		auto T = triangulate(big);
		double tm = (double)(clock() - t) / CLOCKS_PER_SEC;
		ll S = 0;
		for (auto [a, b, c] : T) {
			ll A = big[a].cross(big[b], big[c]);
			assert(A > 0); S += A;
		}
		assert(S == abs(area2(big)));
		cout << "n=" << sz(big) << " comb: " << tm << "s, " << sz(T)
			<< " triangles" << endl;
	}
	cout << "random polygons " << cnt << " (star " << typeCnt[0]
		<< ", untangled " << typeCnt[1] << "), avg n " << (double)tv / cnt
		<< endl;
	cout << "Tests passed!" << endl;
}
