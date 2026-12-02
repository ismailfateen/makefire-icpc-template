#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/Prufer.h"

vi bruteCode(int n, vector<pii> e) {
	vector<set<int>> g(n);
	for (auto [a, b] : e) g[a].insert(b), g[b].insert(a);
	vi c;
	rep(k,0,n - 2) {
		int x = 0;
		while (sz(g[x]) != 1) x++;
		int v = *g[x].begin();
		c.push_back(v);
		g[v].erase(x), g[x].clear();
	}
	return c;
}

int main() {
	rep(it,0,20000) {
		int n = (int)rnd(2, 10);
		vi perm(n); iota(all(perm), 0); shuffle(all(perm), rng);
		vector<pii> e;
		rep(i,1,n) e.push_back({perm[i], perm[rnd(0, i - 1)]});
		vector<vi> g(n);
		for (auto [a, b] : e) g[a].push_back(b), g[b].push_back(a);
		vi c = pruferCode(g);
		assert(c == bruteCode(n, e));
		auto e2 = pruferDecode(c);
		auto norm = [](vector<pii> v) {
			for (auto& [a, b] : v) if (a > b) swap(a, b);
			sort(all(v)); return v;
		};
		assert(norm(e) == norm(e2));
		vi s(n - 2);
		for (int& x : s) x = (int)rnd(0, n - 1);
		auto e3 = pruferDecode(s);
		assert(sz(e3) == n - 1);
		assert(bruteCode(n, e3) == s);
	}
	{
		int n = 1000000;
		vi s(n - 2);
		for (int& x : s) x = (int)rnd(0, n - 1);
		auto e = pruferDecode(s);
		vector<vi> g(n);
		for (auto [a, b] : e) g[a].push_back(b), g[b].push_back(a);
		assert(pruferCode(g) == s);
	}
	cout << "OK" << endl;
}
