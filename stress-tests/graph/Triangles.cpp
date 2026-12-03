#include "../utilities/template.h"
#include "../utilities/genGraph.h"

#include "../../content/graph/Triangles.h"

void timeIt(const char* name, int n, vector<pii> ed) {
	auto t0 = clock(); ll x = 0;
	ll r = triangles(n, ed, [&](int a, int b, int c) { x += a ^ b ^ c; });
	cout << name << " m=" << sz(ed) << " tri=" << r << " time "
		<< (double)(clock() - t0) / CLOCKS_PER_SEC << "s " << x % 2 << endl;
}

int main() {
	srand(4242);
	rep(it, 0, 30000) {
		int n = randIncl(1, 12);
		int m = randIncl(0, n * (n - 1) / 2);
		auto ed = randomSimpleGraphAsEdgeList(n, m);
		m = sz(ed);
		vector<vector<bool>> adj(n, vector<bool>(n));
		for (auto [a, b] : ed) adj[a][b] = adj[b][a] = 1;
		ll br = 0;
		rep(a, 0, n) rep(b, a + 1, n) rep(c, b + 1, n)
			br += adj[a][b] && adj[b][c] && adj[a][c];
		set<array<int,3>> seen;
		ll r = triangles(n, ed, [&](int a, int b, int c) {
			assert(adj[a][b] && adj[b][c] && adj[a][c]);
			array<int,3> t{a, b, c}; sort(all(t));
			assert(t[0] != t[1] && t[1] != t[2]);
			assert(seen.insert(t).second);
		});
		assert(r == br && sz(seen) == br);
	}
	cout << "brute ok" << endl;
	int n = 200000;
	timeIt("random", n, randomSimpleGraphAsEdgeList(n, 200000));
	{ // star + clique on hubs: worst for naive
		vector<pii> ed; int h = 400;
		rep(i, 0, h) rep(j, 0, i) ed.push_back({i, j});
		for (int i = h; sz(ed) < 200000; i++) ed.push_back({i % h, i});
		timeIt("hub-clique+leaves", n, ed);
	}
	{
		vector<pii> ed; int w = 100001; // wheel: w-2 triangles
		rep(i, 1, w) ed.push_back({0, i});
		rep(i, 1, w - 1) ed.push_back({i, i + 1});
		timeIt("star+path(wheel)", w, ed);
	}
	{
		int k = 632; vector<pii> ed;
		rep(i, 0, k) rep(j, 0, i) ed.push_back({j, i});
		timeIt("complete632", k, ed);
	}
	cout << "Tests passed!" << endl;
}
