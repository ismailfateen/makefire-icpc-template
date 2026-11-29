/**
 * Author: Lukas Polacek
 * Date: 2009-10-30
 * License: CC0
 * Source: folklore/TopCoder
 * Description: Computes partial sums a[0] + a[1] + ... + a[pos - 1], and updates single elements a[i],
 * taking the difference between the old and new value.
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