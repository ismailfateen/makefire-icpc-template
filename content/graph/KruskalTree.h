/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (Kruskal reconstruction tree)
 * Description: Kruskal reconstruction tree of an undirected graph on n
 *  nodes (0-indexed), edges \{w, a, b\}; forests are fine. Leaves are
 *  0..n-1, every successful union in Kruskal order creates node
 *  N++ with val = w (parent of the two components). val is
 *  nondecreasing towards the root; leaves have val = LLONG\_MIN.
 *  top(v, x): highest ancestor of v with val $\le x$; the leaves
 *  below u are ord[L[u] .. L[u]+cnt[u]-1], so the nodes reachable
 *  from v using edges of weight $\le x$ are that range for u = top(v, x).
 *  lca(a, b) = LCA node or -1 if a, b are disconnected.
 *  bottleneck(a, b) = min over a-b paths of the max edge weight,
 *  LLONG\_MAX if disconnected, LLONG\_MIN if a = b.
 *  A node u is a root iff jmp[0][u] = u.
 * Usage: KruskalTree kt(n, ed); // vector<tuple<ll,int,int>> ed
 *  int u = kt.top(v, x); // reachable: kt.cnt[u] nodes
 *  rep(i, kt.L[u], kt.L[u] + kt.cnt[u]) use(kt.ord[i]);
 * Time: $O(E \log E + N \log N)$ build, $O(\log N)$ per query
 * Status: stress-tested vs BFS/minimax brute (n<=12, forests, multi-edges,
 *  self-loops, ties); n=m=2e5 (random / path) + 2e5 queries 0.25s
 */
#pragma once

struct KruskalTree {
	int n, N; vi f, L, cnt, ord; vector<ll> val; vector<vi> jmp;
	int find(int x) {
		while (f[x] != x) x = f[x] = f[f[x]];
		return x;
	}
	KruskalTree(int n, vector<tuple<ll, int, int>> ed) : n(n), N(n),
		f(2*n), L(2*n), cnt(2*n, 1), ord(n), val(2*n, LLONG_MIN),
		jmp(1, vi(2*n)) {
		iota(all(f), 0), iota(all(jmp[0]), 0);
		vector<pii> ch(2*n); sort(all(ed));
		for (auto [w, a, b] : ed) if ((a = find(a)) != (b = find(b))) {
			val[N] = w, ch[N] = {a, b}, cnt[N] = cnt[a] + cnt[b];
			f[a] = f[b] = jmp[0][a] = jmp[0][b] = N++;
		}
		for (int u = N, t = 0; u--;) {
			if (jmp[0][u] == u) L[u] = t, t += cnt[u];
			if (u < n) ord[L[u]] = u;
			else L[ch[u].first] = L[u],
				L[ch[u].second] = L[u] + cnt[ch[u].first];
		}
		for (int k = 1; (1 << k) < N; k++) {
			jmp.push_back(jmp[k-1]);
			for (int& x : jmp[k]) x = jmp[k-1][x];
		}
	}
	int top(int v, ll x) {
		for (int k = sz(jmp); k--;)
			if (val[jmp[k][v]] <= x) v = jmp[k][v];
		return v;
	}
	bool in(int u, int v) { return L[u] <= L[v] && L[v] < L[u]+cnt[u]; }
	int lca(int a, int b) {
		if (in(a, b)) return a;
		for (int k = sz(jmp); k--;)
			if (!in(jmp[k][a], b)) a = jmp[k][a];
		a = jmp[0][a];
		return in(a, b) ? a : -1;
	}
	ll bottleneck(int a, int b) {
		int u = lca(a, b);
		return u < 0 ? LLONG_MAX : val[u];
	}
};
