#include "../utilities/template.h"

#include "../../content/data-structures/DistinctQueries.h"

mt19937 rng(9);

int main() {
	rep(it,0,30000) {
		int n = rng() % 30 + 1, V = it % 3 == 0 ? 1 : rng() % 10 + 1;
		vi a(n);
		for (int& x : a) x = it % 5 == 0 ? (int)rng() : (int)(rng() % V) - 3;
		int q = rng() % 40;
		vector<pii> Q(q);
		for (auto& [l, r] : Q) {
			l = rng() % n, r = rng() % n;
			if (l > r) swap(l, r);
			if (rng() % 6 == 0) r = l;
		}
		vi res = distinctQueries(a, Q);
		rep(i,0,q) {
			set<int> s(a.begin() + Q[i].first, a.begin() + Q[i].second + 1);
			assert(res[i] == sz(s));
		}
	}
	puts("random ok");
	for (int n : {200000, 1000000}) {
		vi a(n);
		for (int& x : a) x = rng() % (n / 2);
		vector<pii> Q(n);
		for (auto& [l, r] : Q) {
			l = rng() % n, r = rng() % n;
			if (l > r) swap(l, r);
		}
		auto t = clock();
		vi res = distinctQueries(a, Q);
		printf("n=q=%d: %.3fs (%d)\n", n, double(clock() - t) / CLOCKS_PER_SEC, res[0]);
	}
	puts("Tests passed");
}
