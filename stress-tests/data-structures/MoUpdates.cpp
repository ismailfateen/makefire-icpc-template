#include "../utilities/template.h"
mt19937_64 rng(7);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/MoUpdates.h"

// distinct values in window; values in [0, V)
vi cnt; int distinct = 0, winSize = 0;
void add(int i) { winSize++; if (cnt[a[i]]++ == 0) distinct++; }
void del(int i) { winSize--; assert(cnt[a[i]] > 0); if (--cnt[a[i]] == 0) distinct--; }
int calc() { return distinct; }

vi brute(vi b, vector<array<int, 3>>& Q, vector<pii>& U) {
	vi res;
	for (auto [l, r, t] : Q) {
		vi c = b;
		rep(j,0,t) c[U[j].first] = U[j].second;
		set<int> s(c.begin() + l, c.begin() + r);
		res.push_back(sz(s));
	}
	return res;
}

int main() {
	rep(it,0,20000) {
		int n = (int)rnd(1, it % 10 == 0 ? 1 : 30), V = (int)rnd(1, it % 3 ? 4 : 40);
		int q = (int)rnd(0, 30), u = (int)rnd(0, it % 7 == 0 ? 0 : 30);
		vi b(n); for (int& x : b) x = (int)rnd(0, V - 1);
		vector<pii> U(u);
		for (auto& [p, v] : U) p = (int)rnd(0, n - 1), v = (int)rnd(0, V - 1);
		vector<array<int, 3>> Q(q);
		for (auto& [l, r, t] : Q) {
			l = (int)rnd(0, n), r = (int)rnd(0, n);
			if (l > r) swap(l, r);
			if (rnd(0, 5) == 0) r = l; // empty
			int m = (int)rnd(0, 3);
			t = m == 0 ? 0 : m == 1 ? u : (int)rnd(0, u);
		}
		a = b; cnt.assign(V, 0); distinct = winSize = 0;
		vi got = moUpd(Q, U), exp = brute(b, Q, U);
		assert(got == exp);
	}
	// timing: n = 1e5, q queries and q updates
	for (int V : {100000, 10}) for (int q : {50000, 100000}) {
		int n = 100000, u = q;
		a.assign(n, 0); for (int& x : a) x = (int)rnd(0, V - 1);
		vector<pii> U(u);
		for (auto& [p, v] : U) p = (int)rnd(0, n - 1), v = (int)rnd(0, V - 1);
		vector<array<int, 3>> Q(q);
		for (auto& [l, r, t] : Q) {
			l = (int)rnd(0, n), r = (int)rnd(0, n);
			if (l > r) swap(l, r);
			t = (int)rnd(0, u);
		}
		cnt.assign(V, 0); distinct = 0;
		auto t0 = clock();
		vi res = moUpd(Q, U);
		unsigned long long h = 0; for (int x : res) h = h * 31 + x;
		fprintf(stderr, "n=1e5 q=u=%d V=%d: %.2fs (%llu)\n", q, V,
			(double)(clock() - t0) / CLOCKS_PER_SEC, h);
	}
	cout << "Tests passed!" << endl;
}
