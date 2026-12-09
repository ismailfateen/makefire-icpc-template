/**
 * Author: Johan Sannemo, pajenegod
 * Date: 2015-02-06
 * License: CC0
 * Source: Folklore
 * Description: Sparse table for static Range Minimum Queries. query(a, b)
 *  returns min(V[a], V[a + 1], ... V[b - 1]) in constant time: 0-indexed,
 *  \textbf{half-open} $[a, b)$, needs $a < b$. Works for any idempotent op
 *  (max, gcd, and, or): replace both min calls.
 *  \textbf{Use for} static range min/max/gcd in O(1), LCA via Euler tour.
 * Usage: RMQ rmq(v); int m = rmq.query(l, r + 1); // min of v[l..r]
 * Time: $O(|V| \log |V| + Q)$
 * Status: stress-tested
 */
#pragma once

template<class T>
struct RMQ {
    vector<vector<T>> jmp;
    RMQ(const vector<T>& V) : jmp(1, V) {
        for (int pw = 1, k = 1; pw * 2 <= sz(V); pw *= 2, ++k) {
            jmp.emplace_back(sz(V) - pw * 2 + 1);
            rep(j,0,sz(jmp[k]))
                jmp[k][j] = min(jmp[k - 1][j], jmp[k - 1][j + pw]);
        }
    }
    T query(int a, int b) { // [a, b)
        assert(a < b); // or return inf if a == b
        int dep = 31 - __builtin_clz(b - a);
        return min(jmp[dep][a], jmp[dep][b - (1 << dep)]);
    }
};