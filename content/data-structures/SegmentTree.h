/**
 * Author: Lucian Bicsi
 * Date: 2017-10-31
 * License: CC0
 * Source: folklore
 * Description: Zero-indexed max-tree (bottom-up), point assign, query on the
 *  \textbf{inclusive} range $[b, e]$; returns unit if $b > e$. Change T, f and
 *  unit for sum/min/gcd... (unit = identity of f: 0 for sum, INT\_MAX for min).
 *  Tree(n, def) sets every node (also internal ones) to def: fine for max/min,
 *  but for sum use def = 0 and update(i, x) each leaf.
 *  \textbf{Use for} point update + range query with any associative op; the default
 *  when there are no range updates.
 * Usage: Tree st(n); st.update(i, x); int mx = st.query(l, r);
 * Time: O(\log N)
 * Status: stress-tested
 */
#pragma once

struct Tree {
    typedef int T;
    static constexpr T unit = INT_MIN;
    T f(T a, T b) { return max(a, b); } // (any associative fn)
    vector<T> s; int n;
    Tree(int n = 0, T def = unit) : s(2*n, def), n(n) {}
    void update(int pos, T val) {
        for (s[pos += n] = val; pos /= 2;)
            s[pos] = f(s[pos * 2], s[pos * 2 + 1]);
    }
    T query(int b, int e) { // query [b, e]
        e++;
        T ra = unit, rb = unit;
        for (b += n, e += n; b < e; b /= 2, e /= 2) {
            if (b % 2) ra = f(ra, s[b++]);
            if (e % 2) rb = f(s[--e], rb);
        }
        return f(ra, rb);
    }
};