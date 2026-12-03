#include "../utilities/template.h"
mt19937_64 rng(3);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/BitsetTricks.h"

vector<char> brute(const vi& w) {
	int S = accumulate(all(w), 0);
	vector<char> d(S + 1); d[0] = 1;
	for (int x : w) for (int s = S; s >= x; s--) d[s] |= d[s - x];
	return d;
}

int main() {
	// withBitset picks the smallest power of two >= n (capped at MXB)
	for (int n : {0, 1, 2, 3, 4, 5, 63, 64, 65, 1000, 1 << 20, (1 << 20) + 1, MXB, MXB + 5}) {
		size_t got = 0;
		withBitset(n, [&](auto b) { got = b.size(); });
		size_t want = 1;
		while ((int)want < n && (int)want < MXB) want *= 2;
		assert(got == want);
	}
	rep(it,0,3000) {
		int n = (int)rnd(0, it % 10 == 0 ? 1 : 30);
		int W = (int)rnd(0, it % 3 == 0 ? 3 : 200);
		vi w(n); for (int& x : w) x = (int)rnd(0, W);
		if (it % 7 == 0) for (int& x : w) x = w[0];
		assert(reachSums(w) == brute(w));
	}
	assert(reachSums({}) == vector<char>{1});
	// iterating set bits vs plain scan, several sizes
	rep(it,0,300) {
		int n = (int)rnd(1, 5000), p = (int)rnd(0, 100);
		vi want, got;
		withBitset(n, [&](auto b) {
			rep(i,0,n) if (rnd(0, 99) < p) b[i] = 1, want.push_back(i);
			for (size_t i = b._Find_first(); i < b.size(); i = b._Find_next(i))
				got.push_back((int)i);
		});
		assert(got == want);
	}
#ifndef SAN
	rep(t,0,2) {
		int n = 100000;
		vi w(n);
		for (int& x : w) x = t ? 10 : (int)rnd(1, 19); // sum ~ 1e6
		auto t0 = clock();
		vector<char> r = reachSums(w);
		double el = (double)(clock() - t0) / CLOCKS_PER_SEC;
		int S = sz(r) - 1, c = (int)count(all(r), 1);
		if (t) rep(s,0,S+1) assert(r[s] == (s % 10 == 0));
		else rep(s,0,S+1) assert(r[s] == (s >= 0)); // all 1..19 present: every sum reachable
		fprintf(stderr, "n=1e5 S=%d (%s): %.3fs (%d reachable)\n", S, t ? "all w=10" : "random 1..19", el, c);
	}
	{ // distinct weights, S ~ 1e6, no duplicate merging helps: n ~ 1400
		vi w; int S = 0;
		for (int x = 1; S + x <= 1000000; x++) w.push_back(x), S += x;
		auto t0 = clock();
		vector<char> r = reachSums(w);
		fprintf(stderr, "n=%d distinct S=%d: %.3fs\n", sz(w), S, (double)(clock() - t0) / CLOCKS_PER_SEC);
		assert(count(all(r), 1) == S + 1);
	}
#endif
	cout << "Tests passed!" << endl;
}
