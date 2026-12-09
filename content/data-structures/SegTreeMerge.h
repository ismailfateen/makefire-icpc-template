/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (segment tree merging)
 * Description: Many sparse segment trees over positions $[0, C)$ in one
 *  node pool. A tree is its root id, 0 = empty tree; functions that
 *  change a tree return the new root. add(t, p, v): cnt[p] += v.
 *  sum(t, a, b) = total over \textbf{half-open} $[a, b)$. kth(t, k):
 *  smallest p with cnt[0..p] $> k$, i.e. the k-th (0-indexed) element in
 *  sorted order (needs cnt $\ge 0$); C if $k \ge$ total.
 *  merge(a, b): pointwise sum, \textbf{destroys} a and b (use only the
 *  result). Total time of all merges is $O(\#nodes)$. cap = max nodes,
 *  about (\#adds) $\cdot (\lceil\log_2 C\rceil + 1) + 1$; compress
 *  values to make C small.
 *  \textbf{Use for} ``merge segment trees'': each vertex's subtree as a set of values
 *  (k-th in subtree, count in a value range), merged up the tree or along DSU unions.
 * Usage: SegMerge S(C, n * 32 + 1); int t = S.add(0, x, 1);
 *  r[u] = S.merge(r[u], r[child]); int med = S.kth(r[u], k);
 * Time: $O(\log C)$ per add/sum/kth; merges $O(n \log C)$ total
 * Status: stress-tested vs brute on random trees (subtree range count,
 *  k-th, 3e3 trees, dups, C=1); n=2e5, C=1e9 in 0.4s (6.2e6 nodes)
 */
#pragma once

struct SegMerge {
	int C, n = 1; vi L, R; vector<ll> S; // node 0 = null
	SegMerge(int C, int cap) : C(C), L(cap), R(cap), S(cap) {}
	int add(int t, int p, ll v, int l = 0, int r = 0) {
		if (!r) r = C;
		if (!t) t = n++;
		S[t] += v;
		if (r - l > 1) {
			int m = (l + r) / 2;
			if (p < m) L[t] = add(L[t], p, v, l, m);
			else R[t] = add(R[t], p, v, m, r);
		}
		return t;
	}
	ll sum(int t, int a, int b, int l = 0, int r = 0) {
		if (!r) r = C;
		if (!t || b <= l || r <= a) return 0;
		if (a <= l && r <= b) return S[t];
		int m = (l + r) / 2;
		return sum(L[t], a, b, l, m) + sum(R[t], a, b, m, r);
	}
	int kth(int t, ll k) {
		if (k < 0 || k >= S[t]) return C;
		int l = 0, r = C;
		while (r - l > 1) {
			int m = (l + r) / 2;
			if (k < S[L[t]]) t = L[t], r = m;
			else k -= S[L[t]], t = R[t], l = m;
		}
		return l;
	}
	int merge(int a, int b, int l = 0, int r = 0) {
		if (!r) r = C;
		if (!a || !b) return a ^ b;
		S[a] += S[b];
		if (r - l > 1) {
			int m = (l + r) / 2;
			L[a] = merge(L[a], L[b], l, m);
			R[a] = merge(R[a], R[b], m, r);
		}
		return a;
	}
};
