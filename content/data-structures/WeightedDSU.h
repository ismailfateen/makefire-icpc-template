/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: DSU with potentials. join(a, b, w) records $val[b] - val[a] = w$;
 *  returns false iff that contradicts earlier facts (nothing changes then).
 *  diff(a, b) = $val[b] - val[a]$, only valid if sameSet(a, b).
 *  d[x] = $val[x] - val[parent]$. For parity / online
 *  bipartiteness, replace + and - by xor (d[x] \^{}= d[e[x]], d[rb] = w \^{} d[a] \^{} d[b],
 *  check/diff d[a] \^{} d[b], and delete ``w = -w''); then join(u, v, 1) per edge,
 *  false = odd cycle. Any abelian group works the same way.
 *  \textbf{Use for} equations x\_b - x\_a = w (check consistency, answer differences),
 *  online parity / bipartiteness.
 * Usage: WUF uf(n); if (!uf.join(a, b, w)) contradiction;
 *  if (uf.sameSet(a, b)) ll x = uf.diff(a, b);
 * Time: $O(\log N)$
 * Status: stress-tested against brute force
 */
#pragma once

struct WUF {
	vi e; vector<ll> d;
	WUF(int n) : e(n, -1), d(n) {}
	int find(int x) {
		if (e[x] < 0) return x;
		int r = find(e[x]);
		d[x] += d[e[x]];
		return e[x] = r;
	}
	bool sameSet(int a, int b) { return find(a) == find(b); }
	ll diff(int a, int b) { find(a), find(b); return d[b] - d[a]; }
	bool join(int a, int b, ll w) {
		int ra = find(a), rb = find(b);
		if (ra == rb) return d[b] - d[a] == w;
		if (e[ra] > e[rb]) swap(ra, rb), swap(a, b), w = -w;
		e[ra] += e[rb]; e[rb] = ra; d[rb] = w + d[a] - d[b];
		return true;
	}
};
