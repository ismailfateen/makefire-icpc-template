/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Li Chao tree for \textbf{min} of lines $kx+m$ at integer $x \in [lo, hi)$.
 *  Nodes are created on demand, so huge ranges (e.g. $\pm 10^9$) are fine.
 *  addSeg adds a line only on $x \in [a, b)$. query returns LLONG\_MAX if no
 *  line covers x. For max, insert $(-k, -m)$ and negate the answer.
 *  $k \cdot x + m$ must fit in ll for all x in range. (LineContainer is the
 *  simpler choice for max with full lines.)
 *  \textbf{Use for} ``Li Chao tree'' / convex hull trick when lines come in any order
 *  and queries are at integer x, or a line only exists on a segment of x (addSeg).
 * Usage: LiChao lc(-1e9, 1e9 + 1); lc.addLine({k, m});
 *  lc.addSeg({k, m}, a, b); ll y = lc.query(x);
 * Time: addLine and query $O(\log C)$, addSeg $O(\log^2 C)$
 * Status: stress-tested vs brute min over all x (5e3 runs, ranges of size 1..40, lines
 *  and segments incl. empty / out-of-range ones); 2e5 lines/segments + queries on $\pm
 *  10^9$ in 1.1s, 6.5M nodes
 */
#pragma once

struct LiChao {
	struct L { ll k, m; ll operator()(ll x) const { return k * x + m; } };
	vector<L> f; vector<array<int, 2>> c; ll lo, hi;
	LiChao(ll lo, ll hi) : lo(lo), hi(hi) { mk({0, LLONG_MAX}); }
	int mk(L g) { f.push_back(g); c.push_back({0, 0}); return sz(f) - 1; }
	void put(int x, ll l, ll r, L g) {
		while (1) {
			ll m = l + (r - l) / 2;
			bool a = g(l) < f[x](l), b = g(m) < f[x](m);
			if (b) swap(f[x], g);
			if (r - l == 1) return;
			int d = a == b; // 0: go left, 1: go right
			if (!c[x][d]) { int y = mk(g); c[x][d] = y; return; }
			x = c[x][d]; (d ? l : r) = m;
		}
	}
	void seg(int x, ll l, ll r, L g, ll a, ll b) {
		if (b <= l || r <= a) return;
		if (a <= l && r <= b) return put(x, l, r, g);
		ll m = l + (r - l) / 2;
		rep(d,0,2) if (!c[x][d]) { int y = mk({0, LLONG_MAX}); c[x][d] = y; }
		seg(c[x][0], l, m, g, a, b); seg(c[x][1], m, r, g, a, b);
	}
	void addLine(L g) { put(0, lo, hi, g); }
	void addSeg(L g, ll a, ll b) { seg(0, lo, hi, g, a, b); }
	ll query(ll x) {
		ll res = LLONG_MAX, l = lo, r = hi; int i = 0;
		while (1) {
			res = min(res, f[i](x));
			ll m = l + (r - l) / 2; int d = x >= m;
			if (!c[i][d]) return res;
			i = c[i][d]; (d ? l : r) = m;
		}
	}
};
