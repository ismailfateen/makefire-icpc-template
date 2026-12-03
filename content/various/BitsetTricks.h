/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: withBitset(n, f) calls f(bitset<L>()) for the smallest
 *  power of two $L \ge n$ (L $\le$ MXB), so bitset size follows the input
 *  (f is a generic lambda; L = b.size()). reachSums(w): r[s] = 1 iff some
 *  sub-multiset of w (w[i] $\ge 0$) sums to s, $0 \le s \le \sum w <$ MXB.
 *  First makes each weight occur $\le 2$ times (3 x's $\to$ x + 2x), so
 *  only $O(\sqrt S)$ shifts. Set bits: for (size\_t i = b.\_Find\_first();
 *  i < b.size(); i = b.\_Find\_next(i)). Other uses ($n^3/64$ etc.):
 *  reach[v] |= reach[u] in reverse topo order (DAG closure, count pairs);
 *  triangles: (adj[u] \& adj[v]).count(); pattern with wildcards: ans \&=
 *  pos[c] $\gg$ i; xor-basis/Gauss mod 2 rows; LCS in $O(nm/64)$.
 * Usage: withBitset(n, [\&](auto b) { ... b.size() ... });
 *  vector<char> r = reachSums(w); // r[s] for s <= sum
 * Time: reachSums $O(S \sqrt S / 64)$; iteration $O(L/64 + \#set)$
 * Status: reachSums vs $O(nS)$ DP (3e3 cases incl. empty, zeros,
 *  all-equal), iteration vs scan, L chosen checked; n=1e5, S=1e6: 0.01s
 *  (random w or all w=10), 1413 distinct w with S=1e6: 0.02s
 */
#pragma once

const int MXB = 1 << 21;
template<int L = 1, class F> void withBitset(int n, F f) {
	if (L < n && L < MXB) withBitset<min(2 * L, MXB)>(n, f);
	else f(bitset<L>());
}
vector<char> reachSums(const vi& w) {
	int S = accumulate(all(w), 0);
	vi c(S + 1);
	for (int x : w) c[x]++;
	rep(x,1,S+1) if (c[x] > 2) {
		int k = (c[x] - 1) / 2;
		c[x] -= 2 * k, c[2 * x] += k;
	}
	vector<char> r(S + 1);
	withBitset(S + 1, [&](auto b) {
		b[0] = 1;
		rep(x,1,S+1) rep(k,0,c[x]) b |= b << x;
		rep(s,0,S+1) r[s] = b[s];
	});
	return r;
}
