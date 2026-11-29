/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Linear basis over GF(2) of 64-bit values (xor of subsets).
 *  $b[i]$ is the basis vector with highest bit $i$ (or 0). The values reachable
 *  as a xor of a subset are exactly $2^{r}$ distinct numbers, $r$ = size;
 *  each of them is hit by exactly $2^{n-r}$ subsets of the $n$ inserted
 *  numbers (the empty subset gives 0). kth(k) gives the k-th smallest
 *  reachable value, 0-indexed, so kth(0) = 0; requires $k < 2^r$.
 *  For "max of $x \oplus$ subset", start maxXor from $x$. Merge = insert all of b.
 * Usage: XorBasis B; B.insert(5); B.maxXor(); B.can(x); B.kth(k);
 * Time: O(64) per operation, kth O(64^2)
 * Status: stress-tested against brute force
 */
#pragma once

typedef unsigned long long ull;
struct XorBasis {
	ull b[64] = {}; int r = 0;
	bool insert(ull x) { // false if x was already representable
		for (int i = 63; i >= 0; i--) if (x >> i & 1) {
			if (!b[i]) return b[i] = x, ++r;
			x ^= b[i];
		}
		return false;
	}
	bool can(ull x) {
		for (int i = 63; i >= 0; i--) if (x >> i & 1) x ^= b[i];
		return !x;
	}
	ull maxXor(ull x = 0) {
		for (int i = 63; i >= 0; i--) if (!(x >> i & 1)) x ^= b[i];
		return x;
	}
	ull kth(ull k) {
		ull c[64]; copy(b, b + 64, c);
		vector<ull> v;
		rep(i,0,64) if (c[i]) {
			rep(j,i+1,64) if (c[j] >> i & 1) c[j] ^= c[i];
			v.push_back(c[i]); // c[i] is final once bit i is done
		}
		ull x = 0;
		rep(i,0,sz(v)) if (k >> i & 1) x ^= v[i];
		return x;
	}
};
