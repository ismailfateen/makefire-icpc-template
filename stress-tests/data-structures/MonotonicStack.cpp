#include "../utilities/template.h"
mt19937_64 rng(13);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/MonotonicStack.h"

template<class C> void check(const vector<ll>& a, C c) {
	int n = sz(a);
	vi L = nearL(a, c), R = nearR(a, c);
	rep(i,0,n) {
		int l = -1, r = n;
		for (int j = i - 1; j >= 0; j--) if (c(a[j], a[i])) { l = j; break; }
		rep(j,i+1,n) if (c(a[j], a[i])) { r = j; break; }
		assert(L[i] == l && R[i] == r);
	}
}

int main() {
	rep(it,0,30000) {
		int n = (int)rnd(0, it % 10 == 0 ? 1 : 40);
		ll V = it % 3 == 0 ? 0 : it % 3 == 1 ? 3 : 1000000000;
		vector<ll> a(n); for (ll& x : a) x = rnd(0, V);
		if (it % 4 == 0) for (ll& x : a) x = -x;
		if (it % 17 == 0) sort(all(a));
		if (it % 19 == 0) sort(all(a)), reverse(all(a));
		check(a, less<ll>()); check(a, less_equal<ll>());
		check(a, greater<ll>()); check(a, greater_equal<ll>());
		vi L = nearL(a); // default = less
		rep(i,0,n) assert(L[i] == nearL(a, less<ll>())[i]);
		vector<ll> h(n); for (ll& x : h) x = rnd(0, V);
		ll best = 0;
		rep(i,0,n) { ll m = LLONG_MAX; rep(j,i,n) m = min(m, h[j]), best = max(best, m * (j - i + 1)); }
		assert(histogram(h) == best);
	}
	vi ai = {3, 1, 3, 1}; // int instantiation + doc example
	assert(nearL(ai) == vi({-1, -1, 1, -1}) && nearR(ai, less_equal<int>()) == vi({1, 3, 3, 4}));
	assert(histogram({2, 1, 5, 6, 2, 3}) == 10);
	assert(histogram({1000000, 1000000}) == 2000000);
	int n = 1000000; vector<ll> a(n);
	for (ll& x : a) x = rnd(0, 1000000000);
	auto t0 = clock();
	vi L = nearL(a), R = nearR(a, less_equal<ll>());
	ll h = histogram(a);
	vector<ll> eq(n, 7); h ^= histogram(eq);
	fprintf(stderr, "n=1e6: %.3fs (%lld %d %d)\n", (double)(clock() - t0) / CLOCKS_PER_SEC, h, L[n/2], R[n/2]);
	cout << "Tests passed!" << endl;
}
