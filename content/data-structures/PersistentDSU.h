/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (persistent array + union by rank)
 * Description: Fully persistent union-find on 0..n-1 ($n \ge 1$).
 *  Version 0 = all singletons. join(v, a, b) unites a, b in version v
 *  and returns the id of the new version (always created, even if a, b
 *  were already together); old versions stay valid and can be branched.
 *  find(v, x) = representative of x in version v. Uses a persistent
 *  array (path copying) of \{parent, rank\}; no path compression.
 *  \textbf{Use for} union-find with old versions queried or branched online. Offline
 *  it's simpler to DFS the version tree with UnionFindRollback.h.
 * Usage: PDSU d(n); int v1 = d.join(0, a, b);
 *  bool same = d.find(v1, a) == d.find(v1, c);
 * Time: find, join $O(\log^2 N)$. Memory: $2N$ nodes (16 B each) plus
 *  $\le 2(\lceil \log_2 N \rceil + 1)$ per join
 * Status: stress-tested vs brute label array per version (3e3 runs,
 *  random branching, every version checked, n=1..10); n=2e5: (2e5 random
 *  joins + finds) + (path of 2e5 joins + 2e5 finds) 0.56s, 12M nodes
 */
#pragma once

struct PDSU {
	int n; vector<array<int, 2>> ch; vector<pii> val; vi ver;
	int mk(array<int, 2> c, pii v) {
		ch.push_back(c), val.push_back(v);
		return sz(ch) - 1;
	}
	int build(int l, int r) {
		if (r - l == 1) return mk({}, {l, 0});
		int m = (l + r) / 2;
		return mk({build(l, m), build(m, r)}, {});
	}
	pii get(int x, int i) {
		for (int l = 0, r = n; r - l > 1;) {
			int m = (l + r) / 2, c = i >= m;
			x = ch[x][c], (c ? l : r) = m;
		}
		return val[x];
	}
	int upd(int x, int i, pii v, int l, int r) {
		if (r - l == 1) return mk({}, v);
		int m = (l + r) / 2, c = i >= m;
		auto a = ch[x];
		a[c] = c ? upd(a[1], i, v, m, r) : upd(a[0], i, v, l, m);
		return mk(a, {});
	}
	PDSU(int n) : n(n) { ver.push_back(build(0, n)); }
	int find(int v, int x) {
		for (int p; (p = get(ver[v], x).first) != x;) x = p;
		return x;
	}
	int join(int v, int a, int b) {
		int r = ver[v];
		a = find(v, a), b = find(v, b);
		if (a != b) {
			pii A = get(r, a), B = get(r, b);
			if (A.second < B.second) swap(a, b), swap(A, B);
			r = upd(r, b, {a, 0}, 0, n);
			if (A.second == B.second)
				r = upd(r, a, {a, A.second + 1}, 0, n);
		}
		ver.push_back(r);
		return sz(ver) - 1;
	}
};
