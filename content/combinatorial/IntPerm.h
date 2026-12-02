/**
 * Author: Simon Lindholm
 * Date: 2018-07-06
 * License: CC0
 * Description: Permutation -> integer conversion: maps a permutation v of
 *  0..n-1 to a unique integer in $[0, n!)$ (not order preserving, so not the
 *  lexicographic rank). Needs $n \le 12$ for int.
 *  Integer -> permutation can use a lookup table.
 * Usage: vi v = {2, 0, 1}; int id = permToInt(v);
 * Time: O(n)
 */
#pragma once

int permToInt(vi& v) {
	int use = 0, i = 0, r = 0;
	for(int x:v) r = r * ++i + __builtin_popcount(use & -(1<<x)),
		use |= 1 << x;                     // (note: minus, not ~!)
	return r;
}
