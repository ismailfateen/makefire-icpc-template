/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Sum over subsets / supersets (zeta transform) and inverses (Mobius).
 *  sz(f) must be a power of two. subsetSum: $f[m] \gets \sum_{s \subseteq m} f[s]$;
 *  supersetSum: $f[m] \gets \sum_{s \supseteq m} f[s]$; inv=1 undoes it.
 *  Replace += by max= etc. for other idempotent ops (no inverse then).
 *  For example, ordered pairs (i, j) with $a_i \,\&\, a_j = 0$ (i = j counted if $a_i = 0$):
 *  c[x] = count of x, g = subsetSum(c), answer $\sum_x c[x] \cdot g[\sim x \,\&\, (2^B-1)]$.
 *  For AND convolution: supersetSum both, multiply pointwise, invert. OR: same with subsetSum.
 * Usage: vector<ll> g = c; subsetSum(g); ... subsetSum(g, 1); // back to c
 * Time: O(2^B B)
 * Status: stress-tested against brute force
 */
#pragma once

void subsetSum(vector<ll>& f, bool inv = 0) {
	for (int b = 1; b < sz(f); b *= 2) rep(m,0,sz(f)) if (m & b)
		f[m] += inv ? -f[m ^ b] : f[m ^ b];
}
void supersetSum(vector<ll>& f, bool inv = 0) {
	for (int b = 1; b < sz(f); b *= 2) rep(m,0,sz(f)) if (!(m & b))
		f[m] += inv ? -f[m | b] : f[m | b];
}
