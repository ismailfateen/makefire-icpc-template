/**
 * Author: Simon Lindholm
 * Date: 2016-10-08
 * License: CC0
 * Source: me
 * Description: Pointer segment tree on int values: range add, range set, range
 *  max. All ranges are 0-indexed \textbf{half-open} $[L, R)$. query returns -inf
 *  ($-10^9$) on an empty range. Node(v, 0, sz(v)) builds from v; Node(lo, hi)
 *  is an all -inf tree over $[lo, hi)$ whose children are created lazily.
 *  Can be changed to other things. Use with a bump allocator for better
 *  performance, and SmallPtr or implicit indices to save memory.
 *  \textbf{Use for} a lazy tree whose nodes are created on demand over $[lo, hi)$
 *  (pointer version). Usually LazySeg.h or LazySegGen.h is simpler.
 * Usage: Node* tr = new Node(v, 0, sz(v)); tr->add(l, r, x); tr->set(l, r, x);
 *  int mx = tr->query(l, r); // max of v[l..r-1]
 * Time: O(\log N).
 * Status: stress-tested a bit
 */
#pragma once

#include "../various/BumpAllocator.h"

const int inf = 1e9;
struct Node {
	Node *l = 0, *r = 0;
	int lo, hi, mset = inf, madd = 0, val = -inf;
	Node(int lo,int hi):lo(lo),hi(hi){} // Large interval of -inf
	Node(vi& v, int lo, int hi) : lo(lo), hi(hi) {
		if (lo + 1 < hi) {
			int mid = lo + (hi - lo)/2;
			l = new Node(v, lo, mid); r = new Node(v, mid, hi);
			val = max(l->val, r->val);
		}
		else val = v[lo];
	}
	int query(int L, int R) {
		if (R <= lo || hi <= L) return -inf;
		if (L <= lo && hi <= R) return val;
		push();
		return max(l->query(L, R), r->query(L, R));
	}
	void set(int L, int R, int x) {
		if (R <= lo || hi <= L) return;
		if (L <= lo && hi <= R) mset = val = x, madd = 0;
		else {
			push(), l->set(L, R, x), r->set(L, R, x);
			val = max(l->val, r->val);
		}
	}
	void add(int L, int R, int x) {
		if (R <= lo || hi <= L) return;
		if (L <= lo && hi <= R) {
			if (mset != inf) mset += x;
			else madd += x;
			val += x;
		}
		else {
			push(), l->add(L, R, x), r->add(L, R, x);
			val = max(l->val, r->val);
		}
	}
	void push() {
		if (!l) {
			int mid = lo + (hi - lo)/2;
			l = new Node(lo, mid); r = new Node(mid, hi);
		}
		if (mset != inf)
			l->set(lo,hi,mset), r->set(lo,hi,mset), mset = inf;
		else if (madd)
			l->add(lo,hi,madd), r->add(lo,hi,madd), madd = 0;
	}
};
