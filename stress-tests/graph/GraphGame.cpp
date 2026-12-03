#include "../utilities/template.h"

#include "../../content/graph/GraphGame.h"

mt19937 rng(7);

// depth-limited minimax with memo: val[d][u] = outcome within d moves
void brute(vector<vi>& g, vi& res, vi& dist) {
	int n = sz(g), D = 4 * n + 5;
	vector<vi> val(D + 1, vi(n));
	rep(d,0,D+1) rep(u,0,n) {
		if (g[u].empty()) { val[d][u] = -1; continue; }
		if (d == 0) { val[d][u] = 0; continue; }
		bool anyL = 0, allW = 1;
		for (int v : g[u]) {
			anyL |= val[d-1][v] == -1;
			allW &= val[d-1][v] == 1;
		}
		val[d][u] = anyL ? 1 : allW ? -1 : 0;
	}
	res.assign(n, 0), dist.assign(n, -1);
	rep(u,0,n) {
		res[u] = val[D][u];
		if (res[u]) rep(d,0,D+1) if (val[d][u] == res[u]) {
			dist[u] = d; break;
		}
	}
}

int main() {
	rep(it,0,300000) {
		int n = rng() % 7 + 1, m = rng() % (3 * n + 1);
		vector<vi> g(n);
		rep(i,0,m) {
			int u = rng() % n, v = rng() % n;
			if (rng() % 5 == 0) v = u; // self-loop
			g[u].push_back(v);
		}
		vi d1, d2, r2;
		vi r1 = graphGame(g, d1);
		brute(g, r2, d2);
		if (r1 != r2) { puts("FAIL res"); return 1; }
		rep(u,0,n) if (r1[u] && d1[u] != d2[u]) {
			puts("FAIL dist"); return 1;
		}
		// local consistency (independent of both)
		rep(u,0,n) {
			int L = 0, W = 0, Dr = 0;
			for (int v : g[u]) (r1[v] < 0 ? L : r1[v] > 0 ? W : Dr)++;
			if (r1[u] == 1) assert(L);
			if (r1[u] == -1) assert(!L && !Dr);
			if (r1[u] == 0) assert(!L && Dr);
		}
	}
	puts("random ok");
	// timing n = m = 1e6
	int n = 1000000;
	vector<vi> g(n);
	rep(i,0,n) g[rng() % n].push_back(rng() % n);
	auto t = clock();
	vi d, r = graphGame(g, d);
	printf("n=m=1e6: %.3fs\n", double(clock() - t) / CLOCKS_PER_SEC);
	// long chain (deep) + cycle
	rep(i,0,n) g[i] = {i + 1 < n ? i + 1 : i};
	g[n-1].clear();
	t = clock();
	r = graphGame(g, d);
	assert(r[0] == ((n - 1) % 2 ? 1 : -1) && d[0] == n - 1);
	printf("chain 1e6: %.3fs\n", double(clock() - t) / CLOCKS_PER_SEC);
	puts("Tests passed");
}
