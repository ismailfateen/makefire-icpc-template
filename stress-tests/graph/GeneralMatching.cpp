#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/GeneralMatching.h"

// brute: max matching via bitmask DP over set of still-free vertices
int brute(int n, vector<pii>& ed) {
	vector<vector<bool>> adj(n, vector<bool>(n));
	for (auto [a, b] : ed) adj[a][b] = adj[b][a] = 1;
	vi dp(1 << n, 0); // dp[mask] = max matching using only vertices in mask
	rep(mask, 1, 1 << n) {
		int v = __builtin_ctz(mask), rest = mask & (mask - 1);
		int best = dp[rest];
		rep(u, v + 1, n) if ((rest >> u & 1) && adj[v][u])
			best = max(best, 1 + dp[rest ^ (1 << u)]);
		dp[mask] = best;
	}
	return dp[(1 << n) - 1];
}

void check(int n, vector<pii> ed, int expect) {
	set<pii> es;
	for (auto [a, b] : ed) es.insert({a, b}), es.insert({b, a});
	auto res = generalMatching(n, ed);
	vi used(n);
	for (auto [a, b] : res) {
		assert(a >= 0 && a < n && b >= 0 && b < n);
		assert(es.count({a, b}));
		assert(!used[a]++ && !used[b]++);
	}
	if (sz(res) != expect) {
		cout << "FAIL n=" << n << " m=" << sz(ed) << " got " << sz(res)
			<< " want " << expect << endl;
		exit(1);
	}
}

int main() {
	srand(2026);
	rep(n, 1, 15) {
		check(n, {}, 0);
		vector<pii> K;
		rep(i, 0, n) rep(j, 0, i) K.push_back({i, j});
		check(n, K, n / 2);
	}
	int fails = 0;
	rep(it, 0, 30000) {
		int n = randIncl(1, 14);
		int mx = n * (n - 1) / 2;
		int m = randIncl(0, min(mx + 5, 3 * n));
		if (randRange(3) == 0) m = randIncl(0, n); // sparse
		vector<pii> ed;
		rep(i, 0, m) {
			int a = randRange(n), b = randRange(n);
			if (a == b) continue; // self-loops not allowed
			ed.push_back({a, b}); // multi-edges and both orientations allowed
		}
		int expect = brute(n, ed);
		check(n, ed, expect);
	}
	cout << "brute ok (" << fails << ")" << endl;
	// timing: n=500 dense, and n=500 with a perfect matching missing
	for (int dens : {100, 50, 2}) {
		int n = 500; vector<pii> ed;
		rep(i, 0, n) rep(j, 0, i) if (randRange(100) < dens) ed.push_back({i, j});
		auto t0 = clock();
		auto r = generalMatching(n, ed);
		cout << "n=500 density " << dens << "%: " << sz(r) << " pairs, "
			<< (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
	}
	{ // n=500: odd components: 3 stars, each center with many leaves
		int n = 500; vector<pii> ed;
		rep(i, 3, n) ed.push_back({i % 3, i});
		auto t0 = clock();
		auto r = generalMatching(n, ed);
		assert(sz(r) == 3);
		cout << "n=500 3 stars: " << sz(r) << " pairs, "
			<< (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
	}
	cout << "Tests passed!" << endl;
}
