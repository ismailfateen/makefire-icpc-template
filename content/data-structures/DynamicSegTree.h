/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Sparse segment tree over a huge range $[lo, hi)$ (e.g. $[0, 10^9]$),
 *  nodes created on demand. Range add, range sum, \textbf{half-open} $[a, b)$.
 *  Lazy tags are never pushed: s[x] = sum of the node's range from tags at x and
 *  below, tg[x] = add applied to the whole node. Queries create no nodes.
 *  Memory about $4 \log C$ nodes per add: reserve, or compress offline if tight.
 * Usage: DynSeg st(0, 1e9 + 1); st.add(a, b, v); ll s = st.query(a, b);
 * Time: O(\log C) per operation
 * Status: stress-tested against brute force
 */
#pragma once

struct DynSeg {
	vector<ll> s, tg; vector<array<int, 2>> c; ll lo, hi;
	DynSeg(ll lo, ll hi) : s(2), tg(2), c(2), lo(lo), hi(hi) {} // 0 = null, 1 = root
	int get(int x, int d) {
		if (!c[x][d]) {
			c[x][d] = sz(s); s.push_back(0); tg.push_back(0); c.push_back({0, 0});
		}
		return c[x][d];
	}
	void upd(ll a, ll b, ll v, int x, ll l, ll r) {
		a = max(a, l), b = min(b, r);
		if (a >= b) return;
		s[x] += v * (b - a);
		if (a == l && b == r) { tg[x] += v; return; }
		ll m = l + (r - l) / 2;
		if (a < m) upd(a, b, v, get(x, 0), l, m);
		if (b > m) upd(a, b, v, get(x, 1), m, r);
	}
	ll qry(ll a, ll b, int x, ll l, ll r) {
		a = max(a, l), b = min(b, r);
		if (!x || a >= b) return 0;
		if (a == l && b == r) return s[x];
		ll m = l + (r - l) / 2;
		return tg[x] * (b - a) + qry(a, b, c[x][0], l, m) + qry(a, b, c[x][1], m, r);
	}
	void add(ll a, ll b, ll v) { upd(a, b, v, 1, lo, hi); }
	ll query(ll a, ll b) { return qry(a, b, 1, lo, hi); }
};
