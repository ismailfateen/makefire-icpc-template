#include "../utilities/template.h"
mt19937_64 rng(5);
namespace ignore {
#include "../../content/number-theory/ModPow.h"
}
ll modpow(ll b, ll e);
#include "../../content/numerical/OnlineConvolution.h"
ll modpow(ll b, ll e) {
	ll r = 1; b %= mod;
	for (; e; e >>= 1, b = b * b % mod) if (e & 1) r = r * b % mod;
	return r;
}
ll rnd() { return (ll)(rng() % mod); }

// mode 0: f, g both online; 1: g preset, f online; 2: g = f
struct Rule {
	int n, mode;
	vl A, B, C, D, G; vi idx;
	Rule(int n, int mode) : n(n), mode(mode) {
		rep(i,0,n) {
			A.push_back(rng() % 4 ? rnd() : 0);
			B.push_back(rng() % 4 ? rnd() : 0);
			C.push_back(rnd()), D.push_back(rnd());
			G.push_back(rng() % 5 ? rnd() : 0);
			idx.push_back(i ? int(rng() % i) : 0);
		}
	}
	// value of f_i, g_i from h[0..i-1]
	pair<ll, ll> val(int i, const vl& h) {
		ll hp = i ? h[i-1] : 0, hr = i ? h[idx[i]] : 0;
		ll f = (A[i] * hp + B[i] + hr * hr % mod) % mod;
		ll g = mode == 1 ? G[i] : mode == 2 ? f :
			(C[i] * hp % mod * hp + D[i] + hr) % mod;
		return {f, g};
	}
};

vl brute(Rule& R) {
	int n = R.n;
	vl f(n), g(n), h(n);
	rep(i,0,n) {
		tie(f[i], g[i]) = R.val(i, h);
		rep(j,0,i+1) h[i] = (h[i] + f[j] * g[i-j]) % mod;
	}
	return h;
}

int main() {
	// tiny cases, every n
	rep(n,0,301) rep(mode,0,3) {
		Rule R(n, mode);
		vl hb = brute(R);
		vl f, g, h;
		if (mode == 1) g = R.G;
		int next = 0;
		onlineConv(f, g, h, n, [&](int i) {
			assert(i == next++);
			rep(j,0,i) assert(h[j] == hb[j]);
			auto [a, b] = R.val(i, h);
			f[i] = a;
			if (mode != 1) g[i] = b;
		});
		assert(next == n);
		assert(h == hb);
	}
	puts("brute ok");
	// medium random sizes
	rep(it,0,30) {
		int n = int(rng() % 3000) + 1, mode = it % 3;
		Rule R(n, mode);
		vl hb = brute(R), f, g, h;
		if (mode == 1) g = R.G;
		onlineConv(f, g, h, n, [&](int i) {
			if (i) assert(h[i-1] == hb[i-1] &&
				h[R.idx[i]] == hb[R.idx[i]]);
			auto [a, b] = R.val(i, h);
			f[i] = a;
			if (mode != 1) g[i] = b;
		});
		assert(h == hb);
	}
	puts("medium ok");
	// Catalan: f_0 = 1, f_i = h_{i-1} with h = f * f
	{
		int n = 100000;
		vl f, g, h;
		auto t0 = clock();
		onlineConv(f, g, h, n, [&](int i) {
			f[i] = g[i] = i ? h[i-1] : 1;
		});
		printf("catalan n=1e5: %.3fs\n",
			double(clock() - t0) / CLOCKS_PER_SEC);
		vl fa(2 * n + 2, 1);
		rep(i,1,2*n+2) fa[i] = fa[i-1] * i % mod;
		rep(i,0,n) {
			ll c = fa[2*i] * modpow(fa[i], mod - 2) % mod *
				modpow(fa[i+1], mod - 2) % mod;
			assert(f[i] == c);
		}
	}
	// timing random rules (and check vs semi-online: g preset)
	for (int n : {100000, 200000}) {
		Rule R(n, 0);
		vl f, g, h;
		auto t0 = clock();
		onlineConv(f, g, h, n, [&](int i) {
			tie(f[i], g[i]) = R.val(i, h);
		});
		printf("n=%d: %.3fs\n", n,
			double(clock() - t0) / CLOCKS_PER_SEC);
		// final check: h == conv(f, g) truncated
		f.resize(n), g.resize(n);
		vl c = conv(f, g);
		rep(i,0,n) assert(h[i] == c[i]);
	}
	puts("Tests passed!");
}
