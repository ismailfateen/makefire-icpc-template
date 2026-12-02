#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/MinMeanCycle.h"

int main() {
	int cyc = 0;
	rep(it,0,20000) {
		int n = (int)rnd(1, 6), m = (int)rnd(0, 10);
		vector<array<ll, 3>> E;
		rep(i,0,m) E.push_back({rnd(0, n - 1), rnd(0, n - 1), rnd(-10, 10)});
		// brute: simple cycles via DFS from min vertex
		vector<vector<pair<int, ll>>> g(n);
		for (auto [a, b, w] : E) g[a].push_back({(int)b, w});
		ll bn = 1, bd = 0;
		vector<char> vis(n);
		function<void(int, int, ll, int)> dfs = [&](int st, int u, ll s, int len) {
			for (auto [v, w] : g[u]) {
				if (v == st) {
					ll num = s + w, den = len + 1;
					if ((__int128)num * bd < (__int128)bn * den) bn = num, bd = den;
				} else if (v > st && !vis[v]) {
					vis[v] = 1; dfs(st, v, s + w, len + 1); vis[v] = 0;
				}
			}
		};
		rep(st,0,n) vis[st] = 1, dfs(st, st, 0, 0), vis[st] = 0;
		auto [p, q] = minMeanCycle(n, E);
		if (bd == 0) { assert(q == 0 && p == 1); continue; }
		cyc++;
		assert(q > 0 && (__int128)p * bd == (__int128)bn * q);
	}
	{
		int n = 2000, m = 10000;
		vector<array<ll, 3>> E;
		rep(i,0,m) E.push_back({rnd(0, n - 1), rnd(0, n - 1), rnd(-1e9, 1e9)});
		auto [p, q] = minMeanCycle(n, E);
		assert(q > 0);
	}
	cout << "OK " << cyc << endl;
}
