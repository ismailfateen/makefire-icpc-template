/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Edmonds; augmenting paths in the exchange graph (Schrijver)
 * Description: Largest set that is independent in two matroids on the
 *  ground set $0 \dots n-1$. A matroid provides build(in), called with the
 *  current set I (in[x] = x is in I), and ok(y, x) = is $I - y + x$
 *  independent, for $y \in I, x \notin I$ (y = -1: is $I + x$ independent).
 *  Returns the membership vector. Graphic (edge sets that are forests on
 *  nodes $0 \dots V-1$) and Colorful (at most cap[c] elements of color c;
 *  colors 0-indexed) are given; two Colorfuls = bipartite matching.
 * Usage: Graphic a(V, edges); Colorful b{col, cap};
 *  auto in = matroidInter(sz(edges), a, b);
 * Time: O(r n^2) oracle calls + r builds, r = answer size.
 * Status: stress-tested against brute force
 */
#pragma once

template<class M1, class M2>
vector<bool> matroidInter(int n, M1& a, M2& b) {
	vector<bool> in(n);
	while (1) {
		a.build(in), b.build(in);
		vi p(n, -2), q; int e = -1;
		rep(x,0,n) if (!in[x] && a.ok(-1, x))
			p[x] = -1, q.push_back(x);
		rep(i,0,sz(q)) {
			int x = q[i];
			if (!in[x] && b.ok(-1, x)) { e = x; break; }
			rep(y,0,n) if (p[y] == -2 && in[y] != in[x] &&
					(in[x] ? a.ok(x, y) : b.ok(y, x)))
				p[y] = x, q.push_back(y);
		}
		if (e < 0) return in;
		for (; e >= 0; e = p[e]) in[e] = !in[e];
	}
}

struct Graphic {
	int V; vector<pii> e; vi tin, tout, comp, ch;
	Graphic(int V, vector<pii> e) : V(V), e(e) {}
	void build(vector<bool>& in) {
		vector<vector<pii>> g(V);
		rep(i,0,sz(e)) if (in[i]) {
			g[e[i].first].push_back({e[i].second, i});
			g[e[i].second].push_back({e[i].first, i});
		}
		tin = tout = comp = vi(V, -1), ch = vi(sz(e));
		int T = 0;
		auto dfs = [&](int u, int c, auto& f) -> void {
			tin[u] = T++, comp[u] = c;
			for (auto [v, i] : g[u]) if (tin[v] < 0)
				ch[i] = v, f(v, c, f);
			tout[u] = T;
		};
		rep(u,0,V) if (tin[u] < 0) dfs(u, u, dfs);
	}
	bool anc(int a, int b) {
		return tin[a] <= tin[b] && tout[b] <= tout[a];
	}
	bool ok(int y, int x) {
		auto [u, v] = e[x];
		if (comp[u] != comp[v]) return 1;
		return y >= 0 && anc(ch[y], u) != anc(ch[y], v);
	}
};

struct Colorful {
	vi col, cap, cnt;
	void build(vector<bool>& in) {
		cnt.assign(sz(cap), 0);
		rep(i,0,sz(col)) cnt[col[i]] += in[i];
	}
	bool ok(int y, int x) {
		int c = col[x];
		return cnt[c] - (y >= 0 && col[y] == c) < cap[c];
	}
};
