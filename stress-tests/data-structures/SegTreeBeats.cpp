#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/SegTreeBeats.h"

int main() {
	rep(it,0,3000) {
		int n = (int)rnd(0, 20);
		ll R = it % 3 == 0 ? 5 : it % 3 == 1 ? 100 : (ll)1e15;
		vector<ll> a(n);
		for (auto& x : a) x = rnd(-R, R);
		Beats b(a);
		rep(q,0,200) {
			if (!n) break;
			int l = (int)rnd(0, n - 1), r = (int)rnd(l + 1, n);
			int t = (int)rnd(0, 3);
			ll v = rnd(-R, R);
			if (t == 0) { b.chmin(l, r, v); rep(i,l,r) a[i] = min(a[i], v); }
			if (t == 1) { b.chmax(l, r, v); rep(i,l,r) a[i] = max(a[i], v); }
			if (t == 2) {
				v /= 4; b.add(l, r, v); rep(i,l,r) a[i] += v;
				for (auto& x : a) if (abs(x) > (ll)4e15) goto skip;
			}
			{
				auto res = b.query(l, r);
				ll s = 0, mx = LLONG_MIN, mn = LLONG_MAX;
				rep(i,l,r) s += a[i], mx = max(mx, a[i]), mn = min(mn, a[i]);
				assert(res[0] == s && res[1] == mx && res[2] == mn);
			}
		}
		skip:;
	}
	int n = 200000; vector<ll> a(n);
	for (auto& x : a) x = rnd(-1e9, 1e9);
	Beats b(a); ll h = 0;
	rep(q,0,200000) {
		int l = (int)rnd(0, n - 1), r = (int)rnd(l + 1, n);
		int t = (int)rnd(0, 3); ll v = rnd(-1e9, 1e9);
		if (t == 0) b.chmin(l, r, v);
		else if (t == 1) b.chmax(l, r, v);
		else if (t == 2) b.add(l, r, v / 1000);
		else h ^= b.query(l, r)[0];
	}
	cout << h % 2 << " OK" << endl;
}
