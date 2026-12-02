#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
namespace ignore {
#include "../../content/number-theory/ModPow.h"
}
ll modpow(ll b, ll e);
#include "../../content/numerical/PolyOps.h"
ll modpow(ll b, ll e) {
	ll r = 1; b %= mod;
	for (; e; e >>= 1, b = b * b % mod) if (e & 1) r = r * b % mod;
	return r;
}

vl mulN(const vl& a, const vl& b, int n) {
	vl c(n);
	rep(i,0,min(n, sz(a))) rep(j,0,min(n - i, sz(b))) c[i+j] = (c[i+j] + a[i]*b[j]) % mod;
	return c;
}
vl invN(const vl& a, int n) {
	vl r(n); ll i0 = modpow(a[0], mod - 2);
	rep(k,0,n) {
		ll s = k == 0 ? 1 : 0;
		rep(j,1,min(k, sz(a)-1)+1) s = (s - a[j] * r[k-j]) % mod;
		r[k] = (s + mod) % mod * i0 % mod;
	}
	return r;
}
vl logN(const vl& a, int n) {
	vl d(n);
	rep(i,1,min(n+1, sz(a))) d[i-1] = a[i] * i % mod;
	vl q = mulN(d, invN(a, n), n), r(n);
	rep(i,1,n) r[i] = q[i-1] * modpow(i, mod-2) % mod;
	return r;
}
vl expN(const vl& a, int n) {
	vl b(n);
	if (!n) return b;
	b[0] = 1;
	rep(k,1,n) {
		ll s = 0;
		rep(j,1,min(k, sz(a)-1)+1) s = (s + j * a[j] % mod * b[k-j]) % mod;
		b[k] = s * modpow(k, mod-2) % mod;
	}
	return b;
}
vl powN(vl a, ll e, int n) {
	vl r(n); if (n) r[0] = 1;
	a.resize(n);
	for (; e; e >>= 1, a = mulN(a, a, n)) if (e & 1) r = mulN(r, a, n);
	return r;
}
vl randv(int n, bool zeros = false) {
	vl v(n);
	for (ll& x : v) x = zeros && rnd(0, 2) ? 0 : rnd(0, mod - 1);
	return v;
}

int main() {
	rep(it,0,3000) {
		int la = (int)rnd(1, 40), n = (int)rnd(0, 45);
		vl a = randv(la, it % 3 == 0);
		vl a1 = a; a1[0] = rnd(1, mod - 1);
		assert(polyInv(a1, n) == invN(a1, n));
		vl a2 = a; a2[0] = 1;
		assert(polyLog(a2, n) == logN(a2, n));
		vl a3 = a; a3[0] = 0;
		assert(polyExp(a3, n) == expN(a3, n));
		vl s = polySqrt(a2, n);
		assert(sz(s) == n);
		if (n) { assert(s[0] == 1); vl t = a2; t.resize(n); assert(mulN(s, s, n) == t); }
		vl ap = a;
		int k = (int)rnd(0, 5);
		ap.insert(ap.begin(), k, 0);
		if (rnd(0, 5) == 0) ap = vl(rnd(0, 5), 0);
		ll e = rnd(0, 2) ? rnd(0, 12) : rnd(0, (ll)1e18);
		if (e <= 12 || it % 50 == 0) assert(polyPow(ap, e, n) == powN(ap, e, n));
		if (e > 12) {
			// big e: compare via powN (log e steps)
		}
		// division
		int lb = (int)(it % 2 ? rnd(1, 30) : rnd(1, 200));
		vl b = randv(lb, it % 2); b.back() = rnd(1, mod - 1);
		vl A = randv((int)(it % 2 ? rnd(0, 50) : rnd(0, 400)), it % 4 == 0);
		auto [q, r] = polyDiv(A, b);
		assert(sz(q) == max(0, sz(A) - lb + 1));
		assert(sz(r) == min(sz(A), lb - 1));
		vl qb = mulN(q, b, max(sz(A), 1));
		qb.resize(sz(A));
		rep(i,0,sz(A)) assert((qb[i] + (i < sz(r) ? r[i] : 0)) % mod == A[i]);
	}
	// polyPow with big e, explicit
	rep(it,0,200) {
		int n = (int)rnd(0, 30);
		vl a = randv((int)rnd(1, 10), true);
		ll e = rnd(0, (ll)1e18);
		if (rnd(0,1)) a.insert(a.begin(), 1, 0), e = rnd(0, 40);
		assert(polyPow(a, e, n) == powN(a, e, n));
	}
	// example from usage
	vl ex = polyExp({0, 1}, 5);
	assert(ex[4] * 24 % mod == 1);
	// speed
	int N = 1 << 19;
	vl a = randv(N); a[0] = 1;
	auto t0 = clock();
	vl l = polyLog(a, N), e2 = polyExp(l, N);
	assert(e2 == a);
	vl p = polyPow(a, 123456789, N);
	vl s = polySqrt(a, N);
	auto [q, r] = polyDiv(randv(N), randv(N / 2 + 1));
	cerr << "big: " << double(clock() - t0) / CLOCKS_PER_SEC << "s\n";
	cout << "OK" << endl;
}
