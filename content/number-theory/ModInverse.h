/**
 * Author: Simon Lindholm
 * Date: 2016-07-24
 * License: CC0
 * Source: Russian page
 * Description: Pre-computation of modular inverses: afterwards inv[i] = $i^{-1}$
 *  mod mod for $1 \le i <$ LIM (inv is shifted by one: inv[0] is invalid).
 *  Assumes LIM $\le$ mod and that mod is a prime. These are statements:
 *  paste them inside a function (e.g. main).
 * Status: Works
 */
#pragma once

// const ll mod = 1000000007, LIM = 200000; ///include-line
ll* inv = new ll[LIM] - 1; inv[1] = 1;
rep(i,2,LIM) inv[i] = mod - (mod / i) * inv[mod % i] % mod;
