#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/KthOnPath.h"

int main(int argc, char** argv) {
	srand(2024);
	int iters = argc > 1 ? atoi(argv[1]) : 3000;
	rep(it,0,iters) {
		int n = randIncl(1, 40), root = randRange(n);
		vi perm(n); iota(all(perm), 0);
		shuffle(all(perm), mt19937(it));
		swap(perm[0], perm[find(all(perm), root) - perm.begin()]);
		vi P(n), dep(n);
		P[root] = root;
		int shape = rand() % 3; // 0 random, 1 path, 2 star
		rep(i,1,n) {
			int j = shape == 1 ? i - 1 : shape == 2 ? 0 : randRange(i);
			P[perm[i]] = perm[j], dep[perm[i]] = dep[perm[j]] + 1;
		}
		auto t = treeJump(P);
		rep(u,0,n) rep(v,0,n) {
			// explicit path: climb both to lca
			vi pu{u}, pv{v};
			while (pu.back() != pv.back()) {
				if (dep[pu.back()] >= dep[pv.back()])
					pu.push_back(P[pu.back()]);
				else pv.push_back(P[pv.back()]);
			}
			pv.pop_back();
			reverse(all(pv));
			for (int x : pv) pu.push_back(x);
			rep(k,0,sz(pu) + 3)
				assert(kthOnPath(t, dep, u, v, k) ==
					(k < sz(pu) ? pu[k] : -1));
		}
	}
	cout << "brute ok" << endl;
	if (argc > 1) { cout << "Tests passed!" << endl; return 0; }
	int n = 200000; vi P(n), dep(n);
	rep(i,1,n) P[i] = randRange(max(0, i - 3), i), dep[i] = dep[P[i]] + 1;
	auto t0 = clock();
	auto t = treeJump(P); ll x = 0;
	rep(q,0,n) {
		int u = randRange(n), v = randRange(n);
		x += kthOnPath(t, dep, u, v, randIncl(0, n));
	}
	cout << "n=q=2e5 (deep tree) " << (double)(clock() - t0) /
		CLOCKS_PER_SEC << "s " << x % 2 << endl;
	cout << "Tests passed!" << endl;
	return 0;
}
