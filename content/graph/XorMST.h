/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (binary trie divide and conquer)
 * Description: Weight of the MST of the complete graph on values
 *  a (any order, duplicates ok), w(i, j) = a[i] xor a[j],
 *  $0 \le a_i < 2^B$. Splits on the top bit: MST of each half plus
 *  the cheapest cross edge (found by walking both halves together).
 *  For the edges themselves use Boruvka.h with a trie hook.
 * Usage: ll w = xorMST(a);
 * Time: $O(N B^2)$ worst, usually much less
 * Status: stress-tested vs Prim (3e4 cases n<=40, B=1..6, duplicates,
 *  n=0/1; n=2000 B=30; n=500 B=60) and vs trie-query D\&C at n=2e5
 *  (also Boruvka.h + trie hook); n=2e5 B=30 0.18s
 */
#pragma once

typedef vector<ll>::iterator It;
ll xorCross(It a, It b, It c, It d, int k) { // a..b x c..d
	if (k < 0) return 0;
	auto bit = [&](ll x) { return !(x >> k & 1); };
	It m = partition_point(a, b, bit), n = partition_point(c, d, bit);
	ll r = LLONG_MAX;
	if (a != m && c != n) r = xorCross(a, m, c, n, k - 1);
	if (m != b && n != d) r = min(r, xorCross(m, b, n, d, k - 1));
	if (r < LLONG_MAX) return r;
	return (1LL << k) + (a != m ? xorCross(a, m, n, d, k - 1)
	                            : xorCross(m, b, c, n, k - 1));
}
ll xorMSTRec(It a, It b, int k) {
	if (b - a < 2 || k < 0) return 0;
	It m = partition_point(a, b, [&](ll x) { return !(x >> k & 1); });
	ll r = xorMSTRec(a, m, k - 1) + xorMSTRec(m, b, k - 1);
	if (a != m && m != b)
		r += (1LL << k) + xorCross(a, m, m, b, k - 1);
	return r;
}
ll xorMST(vector<ll> a, int B = 30) {
	sort(all(a));
	return xorMSTRec(all(a), B - 1);
}
