#include "../utilities/template.h"
mt19937_64 rng(19);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/LeftistHeap.h"

int main() {
	rep(it,0,2000) {
		int k = (int)rnd(1, 30); ll V = it % 2 ? 3 : 1000000000;
		LHeap<ll> H; vi h(k); vector<multiset<ll>> m(k);
		rep(o,0,2000) {
			int t = (int)rnd(0, 3), i = (int)rnd(0, k - 1), j = (int)rnd(0, k - 1);
			if (t <= 1) {
				ll x = rnd(-V, V); h[i] = H.push(h[i], x); m[i].insert(x);
			} else if (t == 2) {
				if (!m[i].empty()) {
					assert(h[i] && H.top(h[i]) == *m[i].begin());
					h[i] = H.pop(h[i]); m[i].erase(m[i].begin());
				}
			} else if (i != j) {
				h[i] = H.merge(h[i], h[j]), h[j] = 0;
				m[i].insert(all(m[j])), m[j].clear();
			}
			rep(x,0,k) {
				assert((h[x] == 0) == m[x].empty());
				if (h[x]) assert(H.top(h[x]) == *m[x].begin());
			}
		}
		rep(x,0,k) while (h[x]) {
			assert(H.top(h[x]) == *m[x].begin());
			h[x] = H.pop(h[x]), m[x].erase(m[x].begin());
		}
	}
	{ // pairs + heap sort with ties
		LHeap<pii> H; int h = 0;
		vector<pii> v; rep(i,0,1000) v.push_back({(int)rnd(0, 5), i});
		for (auto p : v) h = H.push(h, p);
		sort(all(v));
		for (auto p : v) assert(H.top(h) == p), h = H.pop(h);
		assert(h == 0);
	}
	// timing: 1e6 ops; also sorted / reverse inserts (deep spine)
	for (int mode : {0, 1, 2}) {
		auto t0 = clock();
		LHeap<ll> H; vi h(1000); ll s = 0;
		rep(o,0,1000000) {
			int t = (int)rnd(0, 2), i = (int)rnd(0, mode ? 0 : 999), j = (int)rnd(0, 999);
			ll x = mode == 1 ? o : mode == 2 ? -o : (ll)rnd(0, 1e9);
			if (mode || t == 0) h[i] = H.push(h[i], x);
			else if (t == 1 && h[i]) s += H.top(h[i]), h[i] = H.pop(h[i]);
			else if (i != j) h[i] = H.merge(h[i], h[j]), h[j] = 0;
		}
		if (mode) while (h[0]) s += H.top(h[0]), h[0] = H.pop(h[0]);
		fprintf(stderr, "1e6 ops mode %d: %.2fs (%lld)\n", mode, (double)(clock() - t0) / CLOCKS_PER_SEC, s);
	}
	cout << "Tests passed!" << endl;
}
