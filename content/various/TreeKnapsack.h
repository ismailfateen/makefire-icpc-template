/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (size-bounded subtree merging)
 * Description: Tree knapsack. g = tree on n $\ge 1$ vertices
 *  (0-indexed, undirected adjacency), rooted at 0, weights w (any sign),
 *  $K \ge 1$. Picking a vertex requires picking its parent, i.e. the
 *  chosen set is empty or a connected subtree containing the root.
 *  Returns r with r[j] = max total weight of such a set with exactly j
 *  vertices, $0 \le j \le \min(n, K)$ (r[0] = 0). best[j] = same but
 *  the connected set may be anywhere (max over its top vertex v).
 *  dp[v][j] = best set inside subtree(v) containing v (j $\ge 1$), each
 *  child merged with sizes capped at K, so total work is O(nK) for any
 *  merge order (O($n^2$) when K = n). Change the merge for other DPs
 *  (e.g. sum instead of max to count sets). Child tables are freed
 *  after merging, so live tables hold O(n) entries in total.
 * Usage: vector<ll> best, r = treeKnap(g, w, K, best);
 * Time: O(nK), memory O(n)
 * Status: stress-tested vs all $2^n$ subsets (n $\le$ 12, 3e4 trees
 *  incl. paths, stars, n = 1, K = 1, K > n, negative weights);
 *  n = K = 5000 random / path / star / caterpillar $\le$ 0.02s each,
 *  n = 2e5, K = 50 in 0.06s
 */
#pragma once

vector<ll> treeKnap(vector<vi>& g, vector<ll>& w, int K,
		vector<ll>& best) {
	int n = sz(g); const ll NEG = LLONG_MIN / 4;
	vi par(n, -1), q{0}; par[0] = 0;
	rep(i,0,sz(q)) for (int v : g[q[i]]) if (par[v] < 0)
		par[v] = q[i], q.push_back(v);
	vector<vector<ll>> dp(n);
	rep(v,0,n) dp[v] = {0, w[v]};
	best.assign(min(n, K) + 1, NEG), best[0] = 0;
	for (int i = n; i--;) {
		int v = q[i]; auto &a = dp[v];
		rep(j,1,sz(a)) best[j] = max(best[j], a[j]);
		if (!i) break;
		auto &b = dp[par[v]];
		vector<ll> c(min(sz(a) + sz(b) - 1, K + 1), NEG);
		rep(x,0,sz(b)) c[x] = b[x];
		rep(x,1,sz(b)) rep(y,1,min(sz(a), K + 1 - x))
			c[x+y] = max(c[x+y], b[x] + a[y]);
		b.swap(c), vector<ll>().swap(a);
	}
	return dp[0];
}
