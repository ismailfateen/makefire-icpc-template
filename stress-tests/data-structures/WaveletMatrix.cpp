#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/WaveletMatrix.h"

int main() {
	int cases = 0;
	rep(it,0,3000) {
		int n = (int)rnd(0, 70);
		ll R = it % 3 == 0 ? 2 : it % 3 == 1 ? 50 : (ll)4e18;
		vector<ll> a(n);
		for (auto& x : a) x = rnd(-R, R);
		WaveletMatrix w(a);
		rep(q,0,100) {
			int l = (int)rnd(0, n), r = (int)rnd(0, n);
			if (l > r) swap(l, r);
			ll x = rnd(0, 3) ? (n ? a[rnd(0, n - 1)] + rnd(-1, 1) : 0) : rnd(-R, R);
			if (rnd(0, 20) == 0) x = rnd(0, 1) ? LLONG_MAX : LLONG_MIN;
			int c = 0; rep(i,l,r) c += a[i] < x;
			assert(w.less(l, r, x) == c);
			if (l < r) {
				vector<ll> b(a.begin() + l, a.begin() + r);
				sort(all(b));
				int k = (int)rnd(0, r - l - 1);
				assert(w.kth(l, r, k) == b[k]);
			}
		}
		cases++;
	}
	int n = 500000; vector<ll> a(n);
	for (auto& x : a) x = rnd(-1e18, 1e18);
	WaveletMatrix w(a); ll h = 0;
	rep(q,0,500000) {
		int l = (int)rnd(0, n - 1), r = (int)rnd(l + 1, n);
		h += w.kth(l, r, (r - l) / 2) % 7 + w.less(l, r, a[l]);
	}
	cout << cases << " cases OK " << h % 2 << endl;
}
