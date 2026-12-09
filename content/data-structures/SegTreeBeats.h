/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Ji Ruyi, segment tree beats (2016 China team report)
 * Description: Array of ll, 0-indexed, all ranges half-open [l, r).
 *  chmin(l, r, v) sets a[i] = min(a[i], v), chmax likewise, add(l, r, v)
 *  adds v. query(l, r) returns array (sum, max, min) of a[l..r).
 *  Values (plus all adds) must stay well inside $\pm 10^{18}$.
 *  \textbf{Use for} ``segment tree beats'': range chmin/chmax (a[i] = min(a[i], x))
 *  mixed with range add and sum/max/min queries.
 * Usage: Beats b(a); b.chmin(0, n, 5); b.add(2, 4, -1);
 *  ll s = b.query(0, n)[0];
 * Time: $O(\log^2 N)$ amortized per update, $O(\log N)$ per query
 * Status: stress-tested against brute force
 */
#pragma once

struct Beats {
	static constexpr ll INF = LLONG_MAX / 4;
	struct Nd { ll mx, m2, mn, n2, s, lz; ll cx, cn, len; };
	int n; vector<Nd> t;
	Beats(const vector<ll>& a) : n(sz(a)), t(4 * n + 4) {
		if (n) build(a, 1, 0, n);
	}
	void build(const vector<ll>& a, int x, int lo, int hi) {
		if (hi - lo == 1) {
			ll v = a[lo];
			t[x] = {v, -INF, v, INF, v, 0, 1, 1, 1}; return;
		}
		int m = (lo + hi) / 2;
		build(a, 2*x, lo, m), build(a, 2*x+1, m, hi), pull(x);
	}
	void pull(int x) {
		Nd &a = t[2*x], &b = t[2*x+1], &c = t[x];
		c.s = a.s + b.s, c.len = a.len + b.len, c.lz = 0;
		c.mx = max(a.mx, b.mx), c.mn = min(a.mn, b.mn);
		c.cx = (a.mx == c.mx) * a.cx + (b.mx == c.mx) * b.cx;
		c.cn = (a.mn == c.mn) * a.cn + (b.mn == c.mn) * b.cn;
		c.m2 = max(a.mx == c.mx ? a.m2 : a.mx,
		           b.mx == c.mx ? b.m2 : b.mx);
		c.n2 = min(a.mn == c.mn ? a.n2 : a.mn,
		           b.mn == c.mn ? b.n2 : b.mn);
	}
	void ad(Nd& c, ll v) {
		c.mx += v, c.m2 += v, c.mn += v, c.n2 += v;
		c.s += v * c.len, c.lz += v;
	}
	void cmin(Nd& c, ll v) {
		if (v >= c.mx) return;
		c.s += (v - c.mx) * c.cx;
		if (c.mn == c.mx) c.mn = v;
		else if (c.n2 == c.mx) c.n2 = v;
		c.mx = v;
	}
	void cmax(Nd& c, ll v) {
		if (v <= c.mn) return;
		c.s += (v - c.mn) * c.cn;
		if (c.mx == c.mn) c.mx = v;
		else if (c.m2 == c.mn) c.m2 = v;
		c.mn = v;
	}
	void push(int x) {
		for (int y : {2*x, 2*x+1}) {
			if (t[x].lz) ad(t[y], t[x].lz);
			cmin(t[y], t[x].mx), cmax(t[y], t[x].mn);
		}
		t[x].lz = 0;
	}
	void upd(int op, int l, int r, ll v, int x, int lo, int hi) {
		Nd& c = t[x];
		if (r <= lo || hi <= l || (op == 0 && c.mx <= v) ||
		    (op == 1 && c.mn >= v)) return;
		if (l <= lo && hi <= r && (op == 2 ||
		    (op == 0 && c.m2 < v) || (op == 1 && c.n2 > v))) {
			op == 2 ? ad(c, v) : op ? cmax(c, v) : cmin(c, v);
			return;
		}
		push(x); int m = (lo + hi) / 2;
		upd(op, l, r, v, 2*x, lo, m);
		upd(op, l, r, v, 2*x+1, m, hi); pull(x);
	}
	void chmin(int l, int r, ll v) { upd(0, l, r, v, 1, 0, n); }
	void chmax(int l, int r, ll v) { upd(1, l, r, v, 1, 0, n); }
	void add(int l, int r, ll v) { upd(2, l, r, v, 1, 0, n); }
	array<ll, 3> query(int l, int r, int x = 1, int lo = 0,
	                   int hi = -1) {
		if (hi < 0) hi = n;
		if (r <= lo || hi <= l) return {0, -INF, INF};
		if (l <= lo && hi <= r) return {t[x].s, t[x].mx, t[x].mn};
		push(x); int m = (lo + hi) / 2;
		auto a = query(l, r, 2*x, lo, m);
		auto b = query(l, r, 2*x+1, m, hi);
		return {a[0] + b[0], max(a[1], b[1]), min(a[2], b[2])};
	}
};
