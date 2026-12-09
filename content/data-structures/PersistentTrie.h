/**
 * Author: Make Fire
 * Date: 2026-12-09
 * License: CC0
 * Source: folklore (persistent binary trie, path copying)
 * Description: Persistent binary trie over B-bit numbers $[0, 2^B)$, nodes in arrays,
 *  children are int indices, node 0 = empty trie. ins(p, x) returns a new root = p plus
 *  one copy of x; old roots stay valid. Each node keeps how many numbers pass through
 *  it, so two versions can be subtracted.
 *  \textbf{Use for} ``max (or min) of $x \oplus a_j$ over $j \in [l, r]$'': root[0] = 0,
 *  root[i+1] = ins(root[i], a[i]); then best(root[l], root[r+1], x, 1) looks only at
 *  a[l..r] (0-indexed, inclusive, needs $l \le r$). Same trick on prefix xors gives
 *  ``max xor subarray with an endpoint in a range''. Also works on trees: root[v] =
 *  ins(root[parent], a[v]) gives root-to-v paths (subtract root[parent of lca]).
 *  best(a, b, x, 1) = max, best(a, b, x, 0) = min of $x \oplus y$ over the y that are in
 *  version b but not in its ancestor version a (must be non-empty).
 *  To adapt: count of y with $x \oplus y < k$: walk down and add the counts of the
 *  ``smaller'' branches. For 64-bit values use ll and B = 60.
 * Usage: PTrie t; vi root{0}; for (int v : a) root.push_back(t.ins(root.back(), v));
 *  int mx = t.best(root[l], root[r + 1], x, 1); // max x^a[j], l <= j <= r
 * Time: O(B) per operation
 * Memory: B + 1 nodes (12 bytes) per insert: 2e5 inserts with B = 30 is 75MB
 * Status: stress-tested vs brute over all ranges (6e3 runs, n=1..25, incl. n=1,
 *  all-equal, tiny and full 30-bit values, max and min); n=q=5e5 in 0.96s
 */
#pragma once

struct PTrie {
	static const int B = 30;
	vector<array<int, 2>> nx{{0, 0}}; vi cnt{0};
	int cp(int p) { nx.push_back(nx[p]); cnt.push_back(cnt[p] + 1); return sz(nx) - 1; }
	int ins(int p, int x) {
		int r = cp(p), u = r;
		for (int b = B - 1; b >= 0; b--) {
			int c = x >> b & 1, q = nx[p][c], v = cp(q);
			nx[u][c] = v; u = v; p = q;
		}
		return r;
	}
	int best(int a, int b, int x, bool mx) {
		int r = 0;
		for (int i = B - 1; i >= 0; i--) {
			int c = (x >> i & 1) ^ mx;
			if (cnt[nx[b][c]] - cnt[nx[a][c]] > 0) r |= mx << i;
			else c ^= 1, r |= !mx << i;
			a = nx[a][c], b = nx[b][c];
		}
		return r;
	}
};
