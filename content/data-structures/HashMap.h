/**
 * Author: Simon Lindholm, chilli
 * Date: 2018-07-23
 * License: CC0
 * Source: http://codeforces.com/blog/entry/60737
 * Description: Hash map ll $\to$ int with mostly the same API as unordered\_map
 *  (h[key], h.find(key) != h.end(), h.erase(key)), but $\approx$ 3x faster.
 *  h[key] on a missing key inserts it with value 0. Uses 1.5x memory.
 *  Initial capacity (last ctor argument) must be a power of 2 (if provided).
 *  Change the gp\_hash\_table template arguments for other key/value types.
 *  \textbf{Use for} counting / memo with integer keys when unordered\_map is too slow.
 * Usage: h[x] += 2; if (h.find(y) != h.end()) cout << h[y];
 */
#pragma once

#include <bits/extc++.h> /** keep-include */
// To use most bits rather than just the lowest ones:
struct chash { // large odd number for C
	const uint64_t C = ll(4e18 * acos(0)) | 71;
	ll operator()(ll x) const { return __builtin_bswap64(x*C); }
};
__gnu_pbds::gp_hash_table<ll,int,chash> h({},{},{},{},{1<<16});

/** For CodeForces, or other places where hacking might be a problem:

const int RANDOM = chrono::high_resolution_clock::now().time_since_epoch().count();
struct chash { // To use most bits rather than just the lowest ones:
	const uint64_t C = ll(4e18 * acos(0)) | 71; // large odd number
	ll operator()(ll x) const { return __builtin_bswap64((x^RANDOM)*C); }
};
__gnu_pbds::gp_hash_table<ll, int, chash> h({},{},{},{}, {1 << 16});
*/
