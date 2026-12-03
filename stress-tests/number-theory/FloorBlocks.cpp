#include "../utilities/template.h"

#include "../../content/number-theory/FloorBlocks.h"

mt19937_64 rng(5);
ll isq(ll n) { ll s = sqrtl(n); while (s * s > n) s--; while ((s + 1) * (s + 1) <= n) s++; return s; }
ll cdiv(ll a, ll b) { return (a + b - 1) / b; }

// checks blocks of g(i) = floor or ceil of n/i: contiguous cover of [1,n],
// g(l) == g(r) == q (monotone => constant inside), maximal at both ends.
template<class B, class G> int check(ll n, B blocks, G g) {
	ll nxt = 1, prevq = -1; int cnt = 0;
	blocks(n, [&](ll l, ll r, ll q) {
		assert(l == nxt && l <= r && r <= n);
		assert(g(l) == q && g(r) == q && q != prevq);
		if (r < n) assert(g(r + 1) != q);
		nxt = r + 1, prevq = q, cnt++;
	});
	assert(nxt == n + 1);
	assert(cnt <= 2 * isq(n) + 1);
	return cnt;
}

int main(int argc, char**) {
	// exhaustive vs brute arrays, n <= 2000
	rep(n, 0, 2001) {
		vector<array<ll, 3>> exp, got, expc, gotc;
		for (ll i = 1; i <= n; i++) {
			if (exp.empty() || exp.back()[2] != n / i) exp.push_back({i, i, n / i});
			else exp.back()[1] = i;
			if (expc.empty() || expc.back()[2] != cdiv(n, i)) expc.push_back({i, i, cdiv(n, i)});
			else expc.back()[1] = i;
		}
		floorBlocks(n, [&](ll l, ll r, ll q) { got.push_back({l, r, q}); });
		ceilBlocks(n, [&](ll l, ll r, ll q) { gotc.push_back({l, r, q}); });
		assert(exp == got && expc == gotc);
	}
	// random big n
	rep(it, 0, 3000) {
		ll n = uniform_int_distribution<ll>(1, it < 2900 ? (ll)1e7 : it < 2995 ? (ll)1e12 : (ll)1e15)(rng);
		if (it % 7 == 0) { ll s = isq(n); n = s * s + (ll)(rng() % 3) - 1; n = max(n, 1LL); }
		check(n, floorBlocks<function<void(ll, ll, ll)>>, [&](ll i) { return n / i; });
		check(n, ceilBlocks<function<void(ll, ll, ll)>>, [&](ll i) { return cdiv(n, i); });
	}
	for (ll n : {(ll)1e16 + 7, argc > 1 ? (ll)4e18 : 1}) { // arg: also 4e18 (~2 min)
		ll c = 0; floorBlocks(n, [&](ll, ll, ll) { c++; });
		ll d = 0; ceilBlocks(n, [&](ll l, ll r, ll q) {
			if (d++ < 50 || r == n) assert(cdiv(n, l) == q && cdiv(n, r) == q);
		});
		assert(c <= 2 * isq(n) + 1 && d <= 2 * isq(n) + 1);
	}
	// sum floor(n/i): blocks vs O(n) loop vs Dirichlet hyperbola formula
	auto D = [](ll n) { __int128 s = 0; floorBlocks(n, [&](ll l, ll r, ll q) { s += (__int128)(r - l + 1) * q; }); return s; };
	auto H = [](ll n) { ll s = isq(n); __int128 t = 0; for (ll i = 1; i <= s; i++) t += n / i; return 2 * t - (__int128)s * s; };
	ll pw = 1;
	rep(k, 0, 10) {
		ll n = pw; pw *= 10;
		__int128 t = 0, c = 0;
		if (n <= 100000000) for (ll i = 1; i <= n; i++) t += n / i, c += cdiv(n, i);
		__int128 cs = 0; ceilBlocks(n, [&](ll l, ll r, ll q) { cs += (__int128)(r - l + 1) * q; });
		assert(D(n) == H(n) && (n > 100000000 || (D(n) == t && cs == c)));
		cout << "D(10^" << k << ") = " << (ll)D(n) << endl;
	}
	rep(it, 0, 200) {
		ll n = uniform_int_distribution<ll>(1, (ll)1e13)(rng);
		assert(D(n) == H(n));
	}
	auto t0 = chrono::steady_clock::now();
	ll n = 1e14; __int128 s = D(n);
	double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
	assert(s == H(n));
	cout << "n=1e14: " << ms << " ms, D = " << (ll)s << endl;
	cout << "Tests passed!" << endl;
}
