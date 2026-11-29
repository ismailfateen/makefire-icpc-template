/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Persistent segment tree over positions $[0, n)$: point add, range sum.
 *  Every update returns a new root, old roots stay valid. Node 0 is the empty tree.
 *  Classic use: k-th smallest in a subarray. Compress values to $[0, n)$,
 *  root[i+1] = upd(root[i], a[i], 1), then kth(root[l], root[r+1], k) on $a[l..r]$.
 * Usage: PST t(n); vi root{0}; root.push_back(t.upd(root.back(), pos, v));
 *  t.query(root[i], l, r) // sum on [l, r] in version i
 * Time: O(\log N) per operation
 * Memory: O(N + Q \log N) nodes
 * Status: stress-tested against brute force
 */
#pragma once

struct PST {
	struct Nd { int l = 0, r = 0; ll s = 0; };
	vector<Nd> t; int n;
	PST(int n) : t(1), n(n) {}
	int upd(int p, int pos, ll v) { return upd(p, 0, n-1, pos, v); }
	int upd(int p, int lo, int hi, int pos, ll v) {
		int q = sz(t); t.push_back(t[p]); t[q].s += v;
		if (lo == hi) return q;
		int m = (lo + hi) / 2;
		if (pos <= m) { int c = upd(t[p].l, lo, m, pos, v); t[q].l = c; }
		else { int c = upd(t[p].r, m+1, hi, pos, v); t[q].r = c; }
		return q;
	}
	ll query(int p, int l, int r) { return query(p, 0, n-1, l, r); }
	ll query(int p, int lo, int hi, int l, int r) {
		if (!p || r < lo || hi < l) return 0;
		if (l <= lo && hi <= r) return t[p].s;
		int m = (lo + hi) / 2;
		return query(t[p].l, lo, m, l, r) + query(t[p].r, m+1, hi, l, r);
	}
	// k-th smallest (0-indexed k) among values counted in version b minus version a
	int kth(int a, int b, int k) {
		int lo = 0, hi = n - 1;
		while (lo < hi) {
			int m = (lo + hi) / 2; ll c = t[t[b].l].s - t[t[a].l].s;
			if (k < c) a = t[a].l, b = t[b].l, hi = m;
			else k -= c, a = t[a].r, b = t[b].r, lo = m + 1;
		}
		return lo;
	}
};
