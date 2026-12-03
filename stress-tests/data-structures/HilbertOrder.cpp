#include "../utilities/template.h"
mt19937_64 rng(11);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/HilbertOrder.h"

// distinct count with Mo, half-open [l, r), given processing order s
vi a, cnt; int distinct; ll moves;
void add(int i) { if (cnt[a[i]]++ == 0) distinct++; moves++; }
void del(int i) { if (--cnt[a[i]] == 0) distinct--; moves++; }
vi run(const vector<pii>& Q, const vi& s, int V) {
	cnt.assign(V, 0); distinct = 0; moves = 0;
	vi res(sz(Q));
	int L = 0, R = 0;
	for (int qi : s) {
		pii q = Q[qi];
		while (L > q.first) add(--L);
		while (R < q.second) add(R++);
		while (L < q.first) del(L++);
		while (R > q.second) del(--R);
		res[qi] = distinct;
	}
	return res;
}
vi blockOrder(const vector<pii>& Q, int blk) {
	vi s(sz(Q));
#define K(x) pii(x.first/blk, x.second ^ -(x.first/blk & 1))
	iota(all(s), 0);
	sort(all(s), [&](int s, int t){ return K(Q[s]) < K(Q[t]); });
	return s;
}

int main() {
	// the curve: bijection onto [0, 4^lg) with unit steps
	rep(lg,0,7) {
		int N = 1 << lg;
		vector<pii> at((size_t)N * N, pii(-1, -1));
		rep(x,0,N) rep(y,0,N) {
			ll d = hilbert(x, y, lg);
			assert(0 <= d && d < (ll)N * N && at[d].first == -1);
			at[d] = {x, y};
		}
		rep(d,1,N*N) assert(abs(at[d].first - at[d-1].first) + abs(at[d].second - at[d-1].second) == 1);
	}
	// default lg = 21: unit steps along a stretch of the big curve
	map<ll, pii> mp;
	rep(x,0,64) rep(y,0,64) mp[hilbert(x, y)] = {x, y};
	assert(mp.begin()->first == 0 && mp.rbegin()->first == 4095);
	rep(it,0,2000) {
		int n = (int)rnd(1, it % 10 == 0 ? 2 : 60), q = (int)rnd(0, 80);
		int V = (int)rnd(1, it % 3 ? 5 : n);
		a.assign(n, 0); for (int& x : a) x = (int)rnd(0, V - 1);
		if (it % 7 == 0) a.assign(n, 0);
		vector<pii> Q(q);
		for (auto& [l, r] : Q) {
			l = (int)rnd(0, n), r = (int)rnd(0, n);
			if (l > r) swap(l, r);
		}
		vi s = hilbertOrder(Q), ss = s;
		sort(all(ss));
		rep(i,0,q) assert(ss[i] == i);
		vi res = run(Q, s, V);
		rep(i,0,q) {
			set<int> st(a.begin() + Q[i].first, a.begin() + Q[i].second);
			assert(res[i] == sz(st));
		}
	}
	assert(hilbertOrder({}).empty());
#ifndef SAN
	int n = 200000, q = 200000;
	a.assign(n, 0); for (int& x : a) x = (int)rnd(0, n - 1);
	vector<pii> Q(q);
	for (auto& [l, r] : Q) {
		l = (int)rnd(0, n), r = (int)rnd(0, n);
		if (l > r) swap(l, r);
	}
	auto t0 = clock();
	vi r1 = run(Q, hilbertOrder(Q), n);
	double th = (double)(clock() - t0) / CLOCKS_PER_SEC; ll mh = moves;
	t0 = clock();
	vi r2 = run(Q, blockOrder(Q, max(1, (int)(n / sqrt(q)))), n);
	double tb = (double)(clock() - t0) / CLOCKS_PER_SEC; ll mb = moves;
	t0 = clock();
	vi r3 = run(Q, blockOrder(Q, 350), n); // MoQueries.h default blk
	double t3 = (double)(clock() - t0) / CLOCKS_PER_SEC;
	assert(r1 == r2 && r1 == r3);
	fprintf(stderr, "n=q=2e5 hilbert %.3fs (%lld moves), blk=n/sqrt(q) %.3fs (%lld moves), blk=350 %.3fs (%lld moves)\n", th, mh, tb, mb, t3, moves);
#endif
	cout << "Tests passed!" << endl;
}
