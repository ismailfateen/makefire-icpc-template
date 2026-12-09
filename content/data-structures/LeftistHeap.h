/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (leftist heap)
 * Description: Many mergeable min-heaps in one node pool. A heap is its
 *  root id, 0 = empty heap; operations return the new root.
 *  push(h, x) inserts x. top(h) = min (h $\ne 0$). pop(h) removes the
 *  min (h $\ne 0$). merge(a, b) melds, \textbf{destroys} a and b (use only
 *  the result). Duplicates allowed. Max-heap: push -x, or flip the $<$.
 *  Nodes are never freed: memory = number of pushes.
 *  \textbf{Use for} merging priority queues: heaps merged up a tree (DSU-style merges,
 *  slope trick with merges), many heaps with meld. If merges are rare, small-to-large
 *  on priority\_queue also works.
 * Usage: LHeap<ll> H; int a = 0, b = 0; a = H.push(a, 5);
 *  b = H.push(b, 3); a = H.merge(a, b); H.top(a); a = H.pop(a);
 * Time: $O(\log N)$ per operation
 * Status: stress-tested vs multiset (2e3 runs x 2e3 ops, 30 heaps, dups,
 *  empty merges); 1e6 random ops 0.05s, 1e6 sorted push+pop 0.7s
 */
#pragma once

template<class T> struct LHeap {
	struct N { T v; int l, r, d; }; // d = null path length
	vector<N> t{N{T(), 0, 0, 0}}; // node 0 = null
	int merge(int a, int b) {
		if (!a || !b) return a ^ b;
		if (t[b].v < t[a].v) swap(a, b);
		int c = merge(t[a].r, b);
		N& x = t[a]; x.r = c;
		if (t[x.l].d < t[c].d) swap(x.l, x.r);
		x.d = t[x.r].d + 1;
		return a;
	}
	int push(int h, T x) {
		t.push_back({x, 0, 0, 1});
		return merge(h, sz(t) - 1);
	}
	T top(int h) { return t[h].v; }
	int pop(int h) { return merge(t[h].l, t[h].r); }
};
