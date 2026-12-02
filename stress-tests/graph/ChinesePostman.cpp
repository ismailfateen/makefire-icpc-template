#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/ChinesePostman.h"

int main() {
	int cnt = 0;
	rep(it,0,20000) {
		int n = (int)rnd(1, 6), m = (int)rnd(0, 11);
		vector<array<ll, 3>> E;
		rep(i,0,m) E.push_back({rnd(0, n - 1), rnd(0, n - 1), rnd(0, 10)});
		// connectivity of non-isolated nodes
		vi p(n); iota(all(p), 0);
		function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
		for (auto e : E) p[f((int)e[0])] = f((int)e[1]);
		set<int> roots;
		for (auto e : E) roots.insert(f((int)e[0]));
		if (sz(roots) > 1) continue;
		cnt++;
		ll best = LLONG_MAX, tot = 0;
		for (auto e : E) tot += e[2];
		rep(mask,0,1 << m) {
			vi deg(n); ll c = tot;
			for (auto e : E) deg[e[0]]++, deg[e[1]]++;
			rep(i,0,m) if (mask >> i & 1) deg[E[i][0]]++, deg[E[i][1]]++, c += E[i][2];
			bool ok = 1;
			rep(v,0,n) if (deg[v] & 1) ok = 0;
			if (ok) best = min(best, c);
		}
		assert(chinesePostman(n, E) == best);
	}
	{
		int n = 100000;
		vector<array<ll, 3>> E;
		rep(i,1,n) E.push_back({rnd(0, i - 1), i, rnd(0, 1e9)});
		rep(i,0,300000) { ll a = rnd(0, n - 1); E.push_back({a, a, rnd(0, 1e9)}); }
		// make exactly some odd vertices: tree has many; pair leaves by adding edges
		vi deg(n);
		for (auto e : E) deg[e[0]]++, deg[e[1]]++;
		vi odd;
		rep(i,0,n) if (deg[i] & 1) odd.push_back(i);
		while (sz(odd) > 20) {
			int a = odd.back(); odd.pop_back();
			int b = odd.back(); odd.pop_back();
			E.push_back({a, b, 1});
		}
		cout << chinesePostman(n, E) << endl;
	}
	cout << "OK " << cnt << endl;
}
