/**
 * Author: Lukas Polacek
 * Date: 2009-10-30
 * License: CC0
 * Source: folklore/TopCoder
 * Description: Fenwick tree over a[0..n-1], 0-indexed, all zero initially.
 *  update(i, d): a[i] += d. query(i) = a[0] + ... + a[i] (\textbf{inclusive};
 *  query(-1) = 0, so the sum over $[l, r]$ is query(r) - query(l - 1)).
 *  lower\_bound(s) = min i with query(i) $\ge$ s (needs all a[i] $\ge 0$);
 *  returns -1 if s $\le 0$, n if the total is $<$ s.
 *  \textbf{Use for} point add + prefix/range sum, inversion counting, k-th smallest of
 *  a multiset of small values (counts per value + lower\_bound). Shortest and fastest;
 *  for min/max with arbitrary updates use SegmentTree.h.
 * Usage: FT ft(n); ft.update(i, 5); ll s = ft.query(r) - ft.query(l - 1);
 * Time: Both operations are $O(\log N)$.
 * Status: Stress-tested
 */
#pragma once

struct FT {
    vector<ll> s;
    FT(int n) : s(n+1) {}
    void update(int pos, ll dif) { // a[pos] += dif, 0 based [0,n)
        for (++pos; pos < sz(s); pos += pos & -pos) s[pos] += dif;
    }
    ll query(int pos) { // sum of values in [0, pos]
        ll res = 0;
        for (++pos; pos > 0; pos -= pos & -pos) res += s[pos];
        return res;
    }
    int lower_bound(ll sum) {// min pos st sum of [0, pos] >= sum
        // Returns n if no sum is >= sum, or -1 if empty sum is.
        if (sum <= 0) return -1;
        int pw = 1, pos = 0;
        while ((pw << 1) < sz(s)) pw <<= 1;
        for (; pw; pw >>= 1) {
            if (pos + pw < sz(s) && s[pos + pw] < sum) sum -= s[pos += pw];
        }
        return pos;
    }
};