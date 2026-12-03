#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/Dijkstra.h"

typedef vector<vector<pair<int,ll>>> G;

vector<ll> bellman(G& g, int s) {
	int n = sz(g); vector<ll> d(n, INF); d[s] = 0;
	rep(it, 0, n) rep(u, 0, n) if (d[u] < INF)
		for (auto [v, w] : g[u]) d[v] = min(d[v], d[u] + w);
	return d;
}

void checkPar(G& g, int s, vector<ll>& d, vi& par) {
	int n = sz(g);
	assert(par[s] == -1);
	rep(v, 0, n) {
		if (d[v] == INF) { assert(par[v] == -1); continue; }
		// walk to s, summing min matching edge weights
		int x = v, steps = 0; ll tot = 0;
		while (x != s) {
			int p = par[x];
			assert(p >= 0 && ++steps <= n);
			ll best = INF;
			for (auto [y, w] : g[p]) if (y == x) best = min(best, w);
			assert(best < INF && d[p] + best == d[x]);
			tot += best; x = p;
		}
		assert(tot == d[v]);
	}
}

int main() {
	srand(99);
	rep(it, 0, 40000) {
		int n = randIncl(1, 9), m = randIncl(0, 25);
		bool directed = randBool();
		int W = randIncl(0, 4);
		G g(n), g01(n);
		rep(i, 0, m) {
			int a = randRange(n), b = randRange(n); // self-loops, multi-edges
			ll w = randIncl(0, W), w01 = randIncl(0, 1);
			g[a].push_back({b, w}), g01[a].push_back({b, w01});
			if (!directed) g[b].push_back({a, w}), g01[b].push_back({a, w01});
		}
		int s = randRange(n);
		vi par;
		auto d = dijkstra(g, s, par);
		assert(d == bellman(g, s));
		checkPar(g, s, d, par);
		assert(bfs01(g01, s) == bellman(g01, s));
		vi par01; // dijkstra on 0/1 graph too
		auto d2 = dijkstra(g01, s, par01);
		assert(d2 == bellman(g01, s));
		checkPar(g01, s, d2, par01);
	}
	cout << "brute ok" << endl;
	{
		int n = 200000, m = 200000;
		G g(n);
		rep(i, 0, m) {
			int a = randRange(n), b = randRange(n);
			ll w = randIncl(0, 1000000000);
			g[a].push_back({b, w}), g[b].push_back({a, w});
		}
		vi par; auto t0 = clock();
		auto d = dijkstra(g, 0, par);
		cout << "dijkstra n=m=2e5 undirected " << (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
		// grid-like dense: n=2e5, m=1e6 (undirected 2e6 arcs)
		G h(n);
		rep(i, 0, 1000000) {
			int a = randRange(n), b = randRange(n);
			ll w = randIncl(0, 1000000000);
			h[a].push_back({b, w}), h[b].push_back({a, w});
		}
		t0 = clock(); d = dijkstra(h, 0, par);
		cout << "dijkstra n=2e5 m=1e6 " << (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
	}
	{
		int n = 1000000, m = 1000000;
		G g(n);
		rep(i, 1, n) { // connected + random extra
			int a = i, b = randRange(i); ll w = randIncl(0, 1);
			g[a].push_back({b, w}), g[b].push_back({a, w});
		}
		rep(i, n - 1, m) {
			int a = randRange(n), b = randRange(n); ll w = randIncl(0, 1);
			g[a].push_back({b, w}), g[b].push_back({a, w});
		}
		auto t0 = clock();
		auto d = bfs01(g, 0);
		cout << "bfs01 n=m=1e6 " << (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
		vi par; auto d2 = dijkstra(g, 0, par);
		assert(d == d2);
	}
	cout << "Tests passed!" << endl;
}
