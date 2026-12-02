#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/ParallelBinarySearch.h"
#include "../../content/data-structures/UnionFind.h"

int main() {
	rep(it,0,3000) {
		int n = (int)rnd(1, 12), m = (int)rnd(0, 25), q = (int)rnd(0, 30);
		vector<pii> es(m), qs(q);
		for (auto& e : es) e = {(int)rnd(0, n - 1), (int)rnd(0, n - 1)};
		for (auto& e : qs) e = {(int)rnd(0, n - 1), (int)rnd(0, n - 1)};
		UF uf(n);
		vi when = parallelBS(q, m, [&] { uf = UF(n); },
			[&](int t) { uf.join(es[t].first, es[t].second); },
			[&](int i) { return uf.sameSet(qs[i].first, qs[i].second); });
		rep(i,0,q) {
			UF u(n); int w = m + 1;
			rep(t,0,m+1) {
				if (u.sameSet(qs[i].first, qs[i].second)) { w = t; break; }
				if (t < m) u.join(es[t].first, es[t].second);
			}
			assert(when[i] == w);
		}
	}
	// k-th smallest of prefix sums: query i = first t with sum(a[0..t)) >= x_i
	int n = 200000, q = 200000;
	vector<ll> a(n), x(q);
	for (auto& v : a) v = rnd(0, 100);
	for (auto& v : x) v = rnd(0, 100LL * n / 2 + 1000);
	ll cur = 0;
	vi r = parallelBS(q, n, [&] { cur = 0; }, [&](int t) { cur += a[t]; },
		[&](int i) { return cur >= x[i]; });
	vector<ll> pre(n + 1);
	rep(i,0,n) pre[i + 1] = pre[i] + a[i];
	rep(i,0,q) assert(r[i] == lower_bound(all(pre), x[i]) - pre.begin());
	cout << "OK" << endl;
}
