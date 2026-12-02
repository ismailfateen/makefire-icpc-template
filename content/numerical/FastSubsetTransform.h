/**
 * Author: Lucian Bicsi
 * Date: 2015-06-25
 * License: GNU Free Documentation License 1.2
 * Source: csacademy
 * Description: conv(a, b) returns c with $c[z] = \sum_{x \oplus y = z} a[x] \cdot b[y]$
 *  where $\oplus$ is AND as written, or OR / XOR by swapping in the commented
 *  lines (for XOR also the division by n). a and b must have the same size, a
 *  power of two (pad with zeros). FST(a, inv) is the in-place transform or its
 *  inverse. Values are int: beware overflow (use ll or work mod p; then the XOR
 *  inverse multiplies by $n^{-1}$ instead of dividing).
 * Usage: vi c = conv(a, b); // c[z] = sum of a[x]*b[y] over x \& y == z
 * Time: O(N \log N)
 * Status: stress-tested
 */
#pragma once

void FST(vi& a, bool inv) {
	for (int n = sz(a), step = 1; step < n; step *= 2) {
		for (int i = 0; i < n; i += 2 * step) rep(j,i,i+step) {
			int &u = a[j], &v = a[j + step]; tie(u, v) =
				inv ? pii(v - u, u) : pii(v, u + v); // AND
				// inv ? pii(v, u - v) : pii(u + v, u); // OR /// include-line
				// pii(u + v, u - v);                   // XOR /// include-line
		}
	}
	// if (inv) for (int& x : a) x /= sz(a); // XOR only /// include-line
}
vi conv(vi a, vi b) {
	FST(a, 0); FST(b, 0);
	rep(i,0,sz(a)) a[i] *= b[i];
	FST(a, 1); return a;
}
