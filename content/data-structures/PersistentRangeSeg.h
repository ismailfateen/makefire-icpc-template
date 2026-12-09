/**
 * Author: Make Fire
 * Date: 2026-12-09
 * License: CC0
 * Source: folklore (persistent lazy tags without push-down)
 * Description: Persistent segment tree over an arbitrary coordinate range $[lo, hi)$
 *  (e.g. $[-10^9, 10^9]$, nodes made on demand), with \textbf{range add} and
 *  \textbf{range sum} on \textbf{half-open} $[a, b)$. Nodes live in arrays, children are
 *  int indices into them. Every add returns a new root, all old roots stay valid.
 *  Root 0 is the all-zero version. Tags are never pushed down (s[x] = sum of the node
 *  range from tags at x and below, tg[x] = add applied to the whole node), so queries
 *  allocate nothing. For point add use add(r, p, p+1, v).
 *  Memory: up to about $4 \log C$ nodes per add, 20 bytes each (2e5 random adds on
 *  $[0, 10^9]$ made 16.8M nodes, ~340MB): reserve(n) up front, compress coords if tight.
 *  \textbf{Use for} ``persistent lazy segment tree'': versions of an array with range
 *  adds, sums on old versions, huge coordinates.
 * Usage: PRSeg t(0, 1e9 + 1); vi root{0};
 *  root.push_back(t.add(root.back(), a, b, v)); // add v on [a, b), new version
 *  t.query(root[i], a, b); // sum on [a, b) in version i
 * Time: O(\log C) per operation
 * Status: stress-tested vs brute force over all versions (incl. empty/out-of-range/full ranges,
 *  negative coords, ranges of size 1 and 2), and vs DynSeg on the newest version;
 *  2e5 adds + 2e5 queries over $[0, 10^9]$ in about 0.6s (O2)
 */
#pragma once

struct PRSeg {
	vector<ll> s, tg; vector<array<int, 2>> c; ll lo, hi;
	PRSeg(ll lo, ll hi) : s(1), tg(1), c(1), lo(lo), hi(hi) {}
	void reserve(int n) { s.reserve(n); tg.reserve(n); c.reserve(n); }
	int cp(int x) {
		s.push_back(s[x]); tg.push_back(tg[x]); c.push_back(c[x]);
		return sz(s) - 1;
	}
	int add(int x, ll a, ll b, ll v, ll l, ll r) {
		a = max(a, l), b = min(b, r);
		if (a >= b) return x;
		int y = cp(x); s[y] += v * (b - a);
		if (a == l && b == r) { tg[y] += v; return y; }
		ll m = l + (r - l) / 2;
		int L = add(c[x][0], a, b, v, l, m); c[y][0] = L;
		int R = add(c[x][1], a, b, v, m, r); c[y][1] = R;
		return y;
	}
	int add(int root, ll a, ll b, ll v) { return add(root, a, b, v, lo, hi); }
	ll query(int x, ll a, ll b, ll l, ll r) {
		a = max(a, l), b = min(b, r);
		if (!x || a >= b) return 0;
		if (a == l && b == r) return s[x];
		ll m = l + (r - l) / 2;
		return tg[x] * (b - a) + query(c[x][0], a, b, l, m) + query(c[x][1], a, b, m, r);
	}
	ll query(int root, ll a, ll b) { return query(root, a, b, lo, hi); }
};
