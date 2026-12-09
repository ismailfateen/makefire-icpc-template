/**
 * Author: Simon Lindholm
 * Date: 2016-03-22
 * License: CC0
 * Source: hacKIT, NWERC 2015
 * Description: A set (not multiset!) with support for finding the n'th
 *  element, and finding the index of an element, both 0-indexed:
 *  find\_by\_order(k) = iterator to the k-th smallest (end() if k $\ge$ size),
 *  order\_of\_key(x) = number of elements $< x$. For a multiset, store
 *  pairs (x, unique id). To get a map, change \texttt{null\_type}.
 *  \textbf{Use for} ``ordered set'' (pbds): k-th element and rank in a dynamic set,
 *  online inversion counting. If values can be compressed offline, FenwickTree.h is
 *  faster.
 * Usage: Tree<int> t; t.insert(5); int k = t.order_of_key(7); // 1
 * Time: O(\log N)
 */
#pragma once

#include <bits/extc++.h> /** keep-include */
using namespace __gnu_pbds;

template<class T>
using Tree = tree<T, null_type, less<T>, rb_tree_tag,
    tree_order_statistics_node_update>;

void example() {
	Tree<int> t, t2; t.insert(8);
	auto it = t.insert(10).first;
	assert(it == t.lower_bound(9));
	assert(t.order_of_key(10) == 1);
	assert(t.order_of_key(11) == 2);
	assert(*t.find_by_order(0) == 8);
	t.join(t2); // assuming T < T2 or T > T2, merge t2 into t
}
