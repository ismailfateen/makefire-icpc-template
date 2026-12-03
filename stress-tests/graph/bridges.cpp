#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/bridges.h"

int comps(int n, vector<pii>& ed, int skipE, int skipV) {
	vi p(n); iota(all(p), 0);
	function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
	rep(i, 0, sz(ed)) if (i != skipE) {
		auto [a, b] = ed[i];
		if (a == skipV || b == skipV) continue;
		p[f(a)] = f(b);
	}
	int c = 0;
	rep(v, 0, n) if (v != skipV && f(v) == v) c++;
	return c;
}

int main() {
	srand(31337);
	rep(it, 0, 50000) {
		int n = randIncl(1, 10), m = randIncl(0, 2 * n);
		if (randRange(4) == 0) m = randIncl(0, n);
		vector<pii> ed;
		Bridges br(n);
		rep(i, 0, m) {
			int a = randRange(n), b = randRange(n);
			if (randRange(5) == 0 && i) tie(a, b) = ed[randRange(i)]; // multi-edge
			ed.push_back({a, b});
			br.addEdge(a, b);
		}
		br.run();
		int c0 = comps(n, ed, -1, -1);
		assert(sz(br.bridge) == m);
		rep(i, 0, m) assert(br.bridge[i] == (comps(n, ed, i, -1) > c0));
		rep(u, 0, n) assert(br.cut[u] == (comps(n, ed, -1, u) > c0));
	}
	cout << "brute ok" << endl;
	{
		int n = 200000;
		vector<pii> ed;
		rep(i, 1, n) ed.push_back({i - 1, i}); // path: depth n
		rep(i, 0, 100000) ed.push_back({randRange(n), randRange(n)});
		auto t0 = clock();
		Bridges br(n);
		for (auto [a, b] : ed) br.addEdge(a, b);
		br.run();
		int c = 0;
		rep(i, 0, sz(ed)) c += br.bridge[i];
		cout << "n=2e5 path+1e5 random: " << c << " bridges, "
			<< (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
	}
	cout << "Tests passed!" << endl;
}
