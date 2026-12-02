#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/TreeHash.h"

vector<vi> randTree(int n) {
	vector<vi> g(n);
	int mode = rnd(0, 2);
	rep(i, 1, n) { int p = mode == 0 ? rnd(0, i - 1) : mode == 1 ? rnd(max(0, i - 2), i - 1) : rnd(0, min(i - 1, 2));
		g[i].push_back(p), g[p].push_back(i); }
	return g;
}
vector<vi> relabel(vector<vi>& g, vi& perm) {
	vector<vi> h(sz(g));
	rep(u, 0, sz(g)) for (int v : g[u]) h[perm[u]].push_back(perm[v]);
	for (auto& x : h) shuffle(all(x), rng);
	return h;
}
bool isoBrute(vector<vi>& a, vector<vi>& b, int ra = -1, int rb = -1) {
	int n = sz(a); if (n != sz(b)) return 0;
	set<pii> eb; rep(u, 0, n) for (int v : b[u]) eb.insert({u, v});
	vi p(n); iota(all(p), 0);
	do {
		if (ra >= 0 && p[ra] != rb) continue;
		bool ok = 1;
		rep(u, 0, n) for (int v : a[u]) if (!eb.count({p[u], p[v]})) { ok = 0; break; }
		if (ok) return 1;
	} while (next_permutation(all(p)));
	return 0;
}
int main() {
	int same = 0, rs = 0;
	rep(it, 0, 1500) {
		int n = rnd(1, 7);
		auto a = randTree(n), b = randTree(n);
		bool br = isoBrute(a, b);
		same += br;
		assert((unrootedHash(a) == unrootedHash(b)) == br);
		int ra = rnd(0, n - 1), rb = rnd(0, n - 1);
		bool brr = isoBrute(a, b, ra, rb); rs += brr;
		assert((treeHash(a, ra) == treeHash(b, rb)) == brr);
	}
	rep(it, 0, 300) {
		int n = rnd(1, 3000);
		auto a = randTree(n); vi p(n); iota(all(p), 0); shuffle(all(p), rng);
		auto b = relabel(a, p);
		assert(unrootedHash(a) == unrootedHash(b));
		int r = rnd(0, n - 1);
		assert(treeHash(a, r) == treeHash(b, p[r]));
		if (n > 3) { // move one leaf: usually non-isomorphic; check only consistency w/ degree multiset
			auto c = randTree(n);
			vi da, dc; rep(i, 0, n) da.push_back(sz(a[i])), dc.push_back(sz(c[i]));
			sort(all(da)), sort(all(dc));
			if (da != dc) assert(unrootedHash(a) != unrootedHash(c));
		}
	}
	mp.clear();
	{ int n = 200000; auto a = randTree(n); auto t = clock(); unrootedHash(a);
	  printf("n=2e5: %.3fs\n", (double)(clock() - t) / CLOCKS_PER_SEC); }
	printf("TreeHash OK (iso pairs %d, rooted iso %d)\n", same, rs);
}
