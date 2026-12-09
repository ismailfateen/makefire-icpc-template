/**
 * Author: Johan Sannemo
 * Date: 2014-11-28
 * License: CC0
 * Source: Folklore
 * Description: 2D prefix sums on a non-empty R x C matrix, 0-indexed.
 *  sum(r1, c1, r2, c2) = sum of v[r][c] over $r_1 \le r \le r_2$, $c_1 \le c \le c_2$
 *  (\textbf{inclusive} corners, needs $r_1 \le r_2$, $c_1 \le c_2$). Use T = ll
 *  if sums can overflow int.
 *  \textbf{Use for} static rectangle sums.
 * Usage: SubMatrix<int> m(matrix);
 *  m.sum(0, 0, 1, 1); // top left 4 elements
 * Time: O(N^2 + Q)
 * Status: Tested on Kattis
 */
#pragma once

template<class T>
struct SubMatrix {
    vector<vector<T>> p;
    SubMatrix(vector<vector<T>>& v) {
        int R = sz(v), C = sz(v[0]);
        p.assign(R, vector<T>(C));
        rep(r,0,R){
            rep(c,0,C){
                p[r][c] = v[r][c] + (r ? p[r-1][c] : 0) + (c ? p[r][c-1] : 0) - (r && c ? p[r-1][c-1] : 0);
            }
        }
    }
    T sum(int r1, int c1, int r2, int c2) { // [r1, r2] x [c1, c2]
        return p[r2][c2] - (r1 ? p[r1-1][c2] : 0) - (c1 ? p[r2][c1-1] : 0) + (r1 && c1 ? p[r1-1][c1-1] : 0);
    }
};