#include "../utilities/template.h"
mt19937_64 rng(7);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/LazyAffine.h"

int main(int argc, char** argv) {
	bool quick = argc > 1;
	ll Ms[] = {2, 3, 7, 998244353, 2147483647};
	rep(it,0,20000) {
		ll M = Ms[it % 5];
		int n = (int)rnd(1, 40);
		vector<ll> v(n);
		for (ll& x : v) x = rnd(0, M - 1);
		LazyAffine st(v, M);
		rep(op,0,60) {
			int l = (int)rnd(0, n - 1), r = (int)rnd(0, n - 1);
			if (l > r) swap(l, r);
			if (rnd(0, 1)) {
				ll a = rnd(0, M - 1), b = rnd(0, M - 1);
				int t = (int)rnd(0, 5);
				if (t == 0) a = 0; // assign
				if (t == 1) a = 1; // add
				if (t == 2) b = 0; // multiply
				if (t == 3) a = b = M - 1;
				st.upd(l, r, a, b);
				rep(i,l,r+1) v[i] = (a * v[i] + b) % M;
			} else {
				ll s = 0;
				rep(i,l,r+1) s = (s + v[i]) % M;
				assert(st.query(l, r) == s);
			}
		}
		rep(i,0,n) assert(st.query(i, i) == v[i]);
		assert(st.query(1, 0) == 0); // empty range
	}
	if (!quick) {
		int n = 500000; ll M = 998244353;
		vector<ll> v(n);
		for (ll& x : v) x = rnd(0, M - 1);
		auto t0 = chrono::steady_clock::now();
		LazyAffine st(v, M);
		ll chk = 0;
		rep(q,0,n) {
			int l = (int)rnd(0, n - 1), r = (int)rnd(0, n - 1);
			if (l > r) swap(l, r);
			if (q & 1) st.upd(l, r, rnd(0, M - 1), rnd(0, M - 1));
			else chk ^= st.query(l, r);
		}
		double t = chrono::duration<double>(
			chrono::steady_clock::now() - t0).count();
		printf("n=q=5e5: %.3fs (chk %lld)\n", t, chk);
	}
	cout << "Tests passed!" << endl;
	return 0;
}
