#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/CompressTree.h"

int main() {
	srand(555);
	rep(it, 0, 30000) {
		int n = randIncl(1, 14);
		vector<vi> g(n);
		vi par(n, -1), dep(n), order{0};
		// random tree with random labels; root 0
		rep(i, 1, n) {
			int p = randRange(i);
			g[p].push_back(i), g[i].push_back(p);
		}
		rep(i, 0, n) shuffle_vec(g[i]);
		rep(i, 0, sz(order)) for (int y : g[order[i]]) if (y != par[order[i]])
			par[y] = order[i], dep[y] = dep[order[i]] + 1, order.push_back(y);
		auto isAnc = [&](int a, int b) { // a ancestor-or-self of b
			while (b != -1 && b != a) b = par[b];
			return b == a;
		};
		auto blca = [&](int a, int b) {
			while (!isAnc(a, b)) a = par[a];
			return a;
		};
		LCA lca(g);
		rep(q, 0, 5) {
			int k = randIncl(0, n + 2);
			vi S;
			rep(i, 0, k) S.push_back(randRange(n)); // duplicates possible
			if (randRange(4) == 0 && k) S[0] = 0;   // contains root
			auto res = compressTree(lca, S, dep);
			// brute
			set<int> V(all(S));
			for (int a : S) for (int b : S) V.insert(blca(a, b));
			set<array<int,3>> want;
			int top = -1;
			for (int v : V) {
				int p = par[v];
				while (p != -1 && !V.count(p)) p = par[p];
				if (p == -1) { assert(top == -1); top = v; }
				else want.insert({p, v, dep[v] - dep[p]});
			}
			if (sz(set<int>(all(S))) <= 1) assert(res.empty());
			set<array<int,3>> got(all(res));
			assert(sz(got) == sz(res));
			assert(got == want);
			// parents come first
			set<int> seen;
			if (!res.empty()) seen.insert(top);
			for (auto [p, v, len] : res) {
				assert(seen.count(p));
				seen.insert(v);
			}
		}
	}
	cout << "brute ok" << endl;
	{
		int n = 200000;
		vector<vi> g(n); vi dep(n);
		rep(i, 1, n) {
			int p = max(0, i - randIncl(1, 3));
			g[p].push_back(i), g[i].push_back(p);
			dep[i] = dep[p] + 1;
		}
		auto t0 = clock();
		LCA lca(g);
		ll tot = 0;
		rep(q, 0, 2000) {
			vi S;
			rep(i, 0, 100) S.push_back(randRange(n));
			tot += sz(compressTree(lca, S, dep));
		}
		cout << "n=2e5 (deep), 2000 queries |S|=100: " << tot << " "
			<< (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
	}
	cout << "Tests passed!" << endl;
}
