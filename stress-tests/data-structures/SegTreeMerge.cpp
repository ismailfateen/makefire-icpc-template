#include "../utilities/template.h"
mt19937_64 rng(17);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/SegTreeMerge.h"

// random rooted tree (parent < child), value per vertex; process children
// before parents (reverse order) and merge child tree into parent tree.
int main() {
	rep(it,0,3000) {
		int n = (int)rnd(1, it % 10 == 0 ? 1 : 60);
		int C = (int)rnd(1, it % 3 == 0 ? 1 : it % 3 == 1 ? 5 : 1000000000);
		vi par(n, -1), val(n);
		rep(i,1,n) par[i] = (int)rnd(max(0, i - (it % 2 ? 2 : i)), i - 1);
		for (int& x : val) x = (int)rnd(0, C - 1);
		SegMerge S(C, n * 32 + 1);
		vi root(n), mult(n);
		rep(i,0,n) mult[i] = (int)rnd(1, 3), root[i] = S.add(0, val[i], mult[i]);
		vector<vi> sub(n); // brute multiset of subtree
		for (int v = n - 1; v >= 0; v--) {
			rep(k,0,mult[v]) sub[v].push_back(val[v]);
			// queries on subtree v
			vi s = sub[v]; sort(all(s));
			rep(qq,0,10) {
				int a = (int)rnd(0, C), b = (int)rnd(0, C);
				if (a > b) swap(a, b);
				ll c = 0; for (int x : s) c += a <= x && x < b;
				assert(S.sum(root[v], a, b) == c);
				ll k = rnd(-1, sz(s));
				int e = k < 0 || k >= sz(s) ? C : s[k];
				assert(S.kth(root[v], k) == e);
			}
			assert(S.sum(root[v], 0, C) == sz(s));
			if (v) {
				int p = par[v];
				root[p] = rnd(0, 1) ? S.merge(root[p], root[v]) : S.merge(root[v], root[p]);
				for (int x : sub[v]) sub[p].push_back(x);
			}
		}
		assert(S.n <= n * 32 + 1);
	}
	// merging with empty trees
	{
		SegMerge S(10, 100); int a = S.add(0, 3, 2);
		assert(S.merge(0, 0) == 0 && S.merge(a, 0) == a && S.merge(0, a) == a);
		assert(S.kth(0, 0) == 10 && S.sum(0, 0, 10) == 0 && S.kth(a, 1) == 3);
		a = S.add(a, 3, -2); assert(S.sum(a, 0, 10) == 0 && S.kth(a, 0) == 10);
	}
	// timing: n = 2e5, C = 1e9, random tree (and a path), per-vertex k-th query
	for (int path : {0, 1}) {
		int n = 200000, C = 1000000000;
		vi par(n, -1); rep(i,1,n) par[i] = path ? i - 1 : (int)rnd(0, i - 1);
		auto t0 = clock();
		SegMerge S(C, n * 31 + 1);
		vi root(n), cnt(n, 1); ll h = 0;
		rep(i,0,n) root[i] = S.add(0, (int)rnd(0, C - 1), 1);
		for (int v = n - 1; v >= 0; v--) {
			h += S.kth(root[v], cnt[v] / 2) + S.sum(root[v], 0, C / 2);
			if (v) root[par[v]] = S.merge(root[par[v]], root[v]), cnt[par[v]] += cnt[v];
		}
		fprintf(stderr, "n=2e5 C=1e9 path=%d: %.2fs nodes=%d (%lld)\n", path,
			(double)(clock() - t0) / CLOCKS_PER_SEC, S.n, h);
	}
	cout << "Tests passed!" << endl;
}
