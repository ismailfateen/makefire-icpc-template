#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/HavelHakimi.h"

mt19937 rng(5);

void verify(const vi& d, const vector<pii>& ed) {
	int n = sz(d); vi deg(n);
	set<pii> seen;
	for (auto [a, b] : ed) {
		assert(0 <= a && a < n && 0 <= b && b < n && a != b);
		assert(seen.insert(minmax(a, b)).second);
		deg[a]++, deg[b]++;
	}
	assert(deg == d);
}

bool erdosGallai(vi d) {
	ll s = 0;
	for (int x : d) { if (x < 0) return 0; s += x; }
	if (s % 2) return 0;
	sort(d.rbegin(), d.rend());
	int n = sz(d); ll pre = 0;
	rep(k, 1, n + 1) {
		pre += d[k - 1];
		ll r = (ll)k * (k - 1);
		rep(i, k, n) r += min(d[i], k);
		if (pre > r) return 0;
	}
	return 1;
}

bool run(const vi& d) {
	vector<pii> ed{{7, 7}}; // must be cleared
	bool ok = havelHakimi(d, ed);
	if (ok) verify(d, ed);
	return ok;
}

void timeIt(const char* name, const vi& d) {
	auto t0 = clock(); vector<pii> ed;
	bool ok = havelHakimi(d, ed);
	double t = (double)(clock() - t0) / CLOCKS_PER_SEC;
	assert(ok); verify(d, ed);
	cout << name << " n=" << sz(d) << " m=" << sz(ed) << " " << t
		<< "s" << endl;
}

int main(int argc, char** argv) {
	bool san = argc > 1;
	// exhaustive: every degree sequence for n<=6 vs all graphs
	ll cases = 0;
	rep(n, 0, 7) {
		vector<pii> pr;
		rep(i, 0, n) rep(j, 0, i) pr.push_back({i, j});
		set<vi> real;
		rep(mask, 0, 1 << sz(pr)) {
			vi d(n);
			rep(e, 0, sz(pr)) if (mask >> e & 1)
				d[pr[e].first]++, d[pr[e].second]++;
			real.insert(d);
		}
		int base = n + 2; // values -1..n
		ll tot = 1; rep(i, 0, n) tot *= base;
		rep(code, 0, tot) {
			vi d(n); ll c = code;
			rep(i, 0, n) d[i] = int(c % base) - 1, c /= base;
			bool r = run(d);
			assert(r == (real.count(d) > 0));
			assert(r == erdosGallai(d));
			cases++;
		}
	}
	cout << "exhaustive n<=6 ok (" << cases << " sequences)" << endl;
	// random graphic (from random graphs) and random sequences
	rep(it, 0, 200000) {
		int n = randIncl(1, 14);
		vi d(n);
		if (it % 2) {
			int m = randIncl(0, n * (n - 1) / 2);
			set<pii> s;
			rep(i, 0, m) {
				int a = randRange(n), b = randRange(n);
				if (a != b && s.insert(minmax(a, b)).second) d[a]++, d[b]++;
			}
			shuffle(all(d), rng);
			assert(run(d));
		} else {
			int hi = randIncl(0, n);
			for (int& x : d) x = randIncl(0, hi);
			assert(run(d) == erdosGallai(d));
		}
	}
	cout << "random vs erdos-gallai ok" << endl;
	if (san) { cout << "Tests passed!" << endl; return 0; }
	{
		int n = 200000; vi d(n);
		set<pii> s;
		while (sz(s) < 1000000) {
			int a = randRange(n), b = randRange(n);
			if (a != b && s.insert(minmax(a, b)).second) d[a]++, d[b]++;
		}
		timeIt("random", d);
		vi e(n, 0);
		rep(i, 0, 1000) e[i] = 999;
		timeIt("K1000+isolated", e);
		timeIt("K2000", vi(2000, 1999));
		vi f(n, 9); timeIt("9-regular", f);
	}
	cout << "Tests passed!" << endl;
}
