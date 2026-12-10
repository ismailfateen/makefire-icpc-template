#include "../utilities/template.h"
#include <sys/resource.h>

#include "../../content/data-structures/SparseSeg2D.h"
#include "../../content/data-structures/OfflineSeg2D.h"
#include "../../content/data-structures/SegTree2D.h"
#include "../../content/data-structures/FenwickTree2d.h"
// same code as the two headers with f = sum, unit = 0
#include "SparseSeg2DSum.h"
#include "OfflineSeg2DSum.h"

#ifndef DIV // -DDIV=20 for sanitizer builds
#define DIV 1
#endif

mt19937 rng(5);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }

void brute(int X, int Y, int ops, int k) { // k: coordinate pool size
	vi xs, ys;
	rep(i, 0, k) xs.push_back(rnd(0, X - 1)), ys.push_back(rnd(0, Y - 1));
	xs.push_back(0), xs.push_back(X - 1), ys.push_back(0), ys.push_back(Y - 1);
	SparseSeg2D a(X, Y); SparseSeg2DSum b(X, Y); map<pii, ll> mp;
	vector<pii> upd(ops);
	for (auto& [x, y] : upd) x = xs[rnd(0, sz(xs) - 1)], y = ys[rnd(0, sz(ys) - 1)];
	OfflineSeg2D c(upd); OfflineSeg2DSum d(upd);
	auto cut = [&](vi& v, int L) {
		int c = rnd(0, 9);
		return c == 0 ? 0 : c == 1 ? L : c == 2 ? rnd(0, L) : min(L, v[rnd(0, sz(v) - 1)] + rnd(0, 1));
	};
	rep(q, 0, ops) {
		auto [x, y] = upd[q]; ll v = rnd(-1000, 1000);
		a.upd(x, y, v); b.upd(x, y, v); c.upd(x, y, v); d.upd(x, y, v); mp[{x, y}] = v;
		rep(z, 0, 2) {
			int x1 = cut(xs, X), x2 = cut(xs, X), y1 = cut(ys, Y), y2 = cut(ys, Y);
			if (rnd(0, 5)) { if (x1 > x2) swap(x1, x2); if (y1 > y2) swap(y1, y2); }
			ll mn = LLONG_MAX, s = 0;
			for (auto& [p, w] : mp) if (x1 <= p.first && p.first < x2 && y1 <= p.second && p.second < y2)
				mn = min(mn, w), s += w;
			assert(a.query(x1, x2, y1, y2) == mn);
			assert(b.query(x1, x2, y1, y2) == s);
			if (x1 <= x2) assert(c.query(x1, x2, y1, y2) == mn && d.query(x1, x2, y1, y2) == s);
		}
	}
}

void timing(const char* name, int X, int Y, int mode) {
	int Q = 200000; SparseSeg2D st(X, Y); ll chk = 0;
	auto t0 = chrono::steady_clock::now();
	rep(i, 0, Q) {
		int x = mode == 1 ? i : rnd(0, X - 1), y = mode == 1 ? (int)(i * 7919LL % Q) : rnd(0, Y - 1);
		st.upd(x, y, rnd(-1e9, 1e9));
		int L = mode == 1 ? Q : X, M = mode == 1 ? Q : Y;
		int x1 = rnd(0, L), x2 = rnd(0, L), y1 = rnd(0, M), y2 = rnd(0, M);
		if (x1 > x2) swap(x1, x2);
		if (y1 > y2) swap(y1, y2);
		chk ^= st.query(x1, x2, y1, y2);
	}
	double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
	rusage r; getrusage(RUSAGE_SELF, &r);
	cerr << name << ": " << s << "s, inner " << sz(st.t) << ", outer " << sz(st.o) << ", used "
		<< (sz(st.t) * sizeof(st.t[0]) + sz(st.o) * sizeof(st.o[0])) / 1000000 << "MB, capacity "
		<< (st.t.capacity() * sizeof(st.t[0]) + st.o.capacity() * sizeof(st.o[0])) / 1000000
		<< "MB, peak rss " << r.ru_maxrss / 1000 << "MB, chk " << chk << endl;
}

void timingOff() {
	int Q = 200000, L = 1e9; vector<pii> p(Q); ll chk = 0;
	for (auto& [x, y] : p) x = rnd(0, L - 1), y = rnd(0, L - 1);
	auto t0 = chrono::steady_clock::now();
	OfflineSeg2D st(p);
	for (auto [x, y] : p) {
		st.upd(x, y, rnd(-1e9, 1e9));
		int x1 = rnd(0, L), x2 = rnd(0, L), y1 = rnd(0, L), y2 = rnd(0, L);
		if (x1 > x2) swap(x1, x2);
		if (y1 > y2) swap(y1, y2);
		chk ^= st.query(x1, x2, y1, y2);
	}
	double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
	rusage r; getrusage(RUSAGE_SELF, &r);
	cerr << "offline: " << s << "s incl. build, peak rss " << r.ru_maxrss / 1000 << "MB, chk " << chk << endl;
}

int main(int argc, char** argv) {
	if (argc > 1) { // timing only, one case per process so peak memory is its own
		int c = atoi(argv[1]);
		if (c == 0) timing("random 1e9", 1000000000, 1000000000, 0);
		if (c == 1) timing("clustered in 2^31-1", INT_MAX, INT_MAX, 1);
		if (c == 2) timing("x compressed to 2e5", 200000, 1000000000, 0);
		if (c == 3) timingOff();
		return 0;
	}
	rep(it, 0, 3000 / DIV) brute(rnd(1, 9), rnd(1, 9), 50, 5);
	rep(it, 0, 1500 / DIV) brute(INT_MAX, INT_MAX, 60, rnd(1, 8));
	rep(it, 0, 500 / DIV) brute(1, INT_MAX, 40, 6), brute(INT_MAX, 1, 40, 6);
	{ // min, against the dense SegTree2D on compressed coordinates
		int n = 500; set<int> sx, sy;
		while (sz(sx) < n) sx.insert(rnd(0, 1e9 - 1));
		while (sz(sy) < n) sy.insert(rnd(0, 1e9 - 1));
		vi xs(all(sx)), ys(all(sy)); xs.push_back(1e9), ys.push_back(1e9);
		SparseSeg2D a(1e9, 1e9); Seg2D d(n, n);
		vector<pii> all_; rep(i, 0, n) rep(j, 0, n) all_.push_back({xs[i], ys[j]});
		OfflineSeg2D c(all_);
		rep(q, 0, 200000 / DIV) {
			int x = rnd(0, n - 1), y = rnd(0, n - 1); ll v = rnd(-1e9, 1e9);
			a.upd(xs[x], ys[y], v); c.upd(xs[x], ys[y], v); d.upd(x, y, v);
			int x1 = rnd(0, n), x2 = rnd(0, n), y1 = rnd(0, n), y2 = rnd(0, n);
			if (x1 > x2) swap(x1, x2);
			if (y1 > y2) swap(y1, y2);
			ll want = d.query(x1, x2, y1, y2);
			assert(a.query(xs[x1], xs[x2], ys[y1], ys[y2]) == want);
			assert(c.query(xs[x1], xs[x2], ys[y1], ys[y2]) == want);
		}
	}
	{ // sum, against the offline FenwickTree2d
		int n = 50000, L = 1e9; vector<pii> p(n); vi xs;
		for (auto& [x, y] : p) x = rnd(0, L - 1), y = rnd(0, L - 1), xs.push_back(x);
		sort(all(xs)); xs.erase(unique(all(xs)), xs.end());
		auto id = [&](int x) { return int(lower_bound(all(xs), x) - xs.begin()); };
		FT2 ft(sz(xs)); SparseSeg2DSum b(L, L); OfflineSeg2DSum c(p); map<pii, ll> cur;
		for (auto& [x, y] : p) ft.fakeUpdate(id(x), y);
		ft.init();
		rep(q, 0, 100000 / DIV) {
			auto [x, y] = p[rnd(0, n - 1)]; ll v = rnd(-1e9, 1e9);
			ft.update(id(x), y, v - cur[{x, y}]); cur[{x, y}] = v; b.upd(x, y, v); c.upd(x, y, v);
			int x1 = rnd(0, L), x2 = rnd(x1, L), y1 = rnd(0, L), y2 = rnd(y1, L), i = id(x1), j = id(x2);
			ll want = ft.query(j, y2) - ft.query(i, y2) - ft.query(j, y1) + ft.query(i, y1);
			assert(b.query(x1, x2, y1, y2) == want && c.query(x1, x2, y1, y2) == want);
		}
	}
	cout << "Tests passed!" << endl;
}
