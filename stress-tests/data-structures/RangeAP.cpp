#include "../utilities/template.h"
mt19937_64 rng(8);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/RangeAP.h"

int main(int argc, char** argv) {
	bool quick = argc > 1;
	rep(it,0,20000) {
		int n = (int)rnd(1, 40);
		vector<ll> v(n);
		RangeAP st(n);
		rep(op,0,60) {
			int l = (int)rnd(0, n - 1), r = (int)rnd(0, n - 1);
			if (l > r) swap(l, r);
			if (it % 7 == 0) r = l;
			if (rnd(0, 1)) {
				ll a = rnd(-1e6, 1e6), d = rnd(-1e6, 1e6);
				if (rnd(0, 3) == 0) d = 0;
				st.add(l, r, a, d);
				rep(i,l,r+1) v[i] += a + (ll)(i - l) * d;
			} else {
				ll s = 0;
				rep(i,l,r+1) s += v[i];
				assert(st.query(l, r) == s);
			}
		}
		rep(i,0,n) assert(st.query(i, i) == v[i]);
		assert(st.query(1, 0) == 0);
	}
	{ // independent: add 1,2,...,n over whole array, sum = n(n+1)/2
		int n = 1000; RangeAP st(n); st.add(0, n - 1, 1, 1);
		assert(st.query(0, n - 1) == (ll)n * (n + 1) / 2);
		// "x_i += c + i d" form: pass a = c + l*d
		st.add(10, 20, 5 + 10 * 3, 3);
		ll e = 0; rep(i,10,21) e += i + 1 + 5 + 3 * i;
		assert(st.query(10, 20) == e);
	}
	if (!quick) {
		int n = 500000;
		auto t0 = chrono::steady_clock::now();
		RangeAP st(n);
		ll chk = 0;
		rep(q,0,n) {
			int l = (int)rnd(0, n - 1), r = (int)rnd(0, n - 1);
			if (l > r) swap(l, r);
			if (q & 1) st.add(l, r, rnd(-1e3, 1e3), rnd(-1e3, 1e3));
			else chk ^= st.query(l, r);
		}
		double t = chrono::duration<double>(
			chrono::steady_clock::now() - t0).count();
		printf("n=q=5e5: %.3fs (chk %lld)\n", t, chk);
	}
	cout << "Tests passed!" << endl;
	return 0;
}
