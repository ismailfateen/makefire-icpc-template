/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (relaxed multiplication via CDQ)
 * Description: Online convolution mod 998244353:
 *  $h_i = \sum_{j+k=i} f_j g_k$ for $i < n$, where $f_i, g_i$ may
 *  depend on $h_0 \dots h_{i-1}$. For i = 0..n-1 in order, calls
 *  set(i), which must write f[i] and g[i] (in [0, mod)); at that
 *  time h[0..i-1] are final. At the end h has size n (f, g are
 *  resized to the next power of 2). g may also be filled in advance
 *  (then set only writes f[i]); for self-convolution set g[i] = f[i].
 * Usage: vl f, g, h; // Catalan: f_i = sum_{j<i} f_j f_{i-1-j}
 *  onlineConv(f, g, h, n, [\&](int i) {
 *    f[i] = g[i] = i ? h[i-1] : 1; });
 * Time: $O(n \log^2 n)$
 * Status: vs O(n^2) brute (random online rules for f and g, preset
 *  g, self-convolution, n = 0..300), Catalan vs closed form for
 *  n = 1e5; n = 1e5 0.2s, 2e5 0.5s
 */
#pragma once

#include "NumberTheoreticTransform.h"

template<class F>
void onlineConv(vl& f, vl& g, vl& h, int n, F set) {
	int N = 1;
	while (N < n) N *= 2;
	f.resize(N), g.resize(N), h.assign(N, 0);
	auto add = [&](vl& a, vl& b, int l, int m, int r, int w) {
		vl x(a.begin() + l, a.begin() + m), c,
			y(b.begin(), b.begin() + w);
		if (m - l > 32) c = conv(x, y);
		else {
			c.assign(m - l + w - 1, 0);
			rep(i,0,m-l) rep(j,0,w)
				c[i+j] = (c[i+j] + x[i] * y[j]) % mod;
		}
		rep(t,m,r) if (t - l < sz(c)) h[t] = (h[t] + c[t-l]) % mod;
	};
	auto go = [&](int l, int r, auto& self) -> void {
		if (l >= n) return;
		if (r - l == 1) {
			set(l);
			h[l] = (h[l] + f[l] * g[0] + (l ? f[0] * g[l] : 0)) % mod;
			return;
		}
		int m = (l + r) / 2;
		self(l, m, self);
		if (m >= n) return;
		if (!l) add(f, g, 0, m, r, m);
		else add(f, g, l, m, r, r - l), add(g, f, l, m, r, r - l);
		self(m, r, self);
	};
	go(0, N, go);
	h.resize(n);
}
