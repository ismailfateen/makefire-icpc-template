/**
 * Author: someone on Codeforces
 * Date: 2017-03-14
 * Source: folklore
 * Description: Implicit treap: a sequence with log-time split/merge.
 *  All ranges are 0-indexed \textbf{half-open} $[l, r)$. split(t, k) = (first
 *  k elements, rest); merge(a, b) concatenates; ins(t, n, i) puts node n at
 *  index i; each(t, f) calls f(val) in order. move(t, l, r, k) moves $[l, r)$
 *  to just before the element originally at index k ($k \le l$ or $k \ge r$,
 *  k = n appends). Supports lazy range reverse; add more lazy tags in
 *  push()/apply, more aggregates in recalc().
 *  To build: Node* root = 0; then root = ins(root, new Node(x), i).
 *  \textbf{Use for} ``implicit treap'' / rope: cut and paste ranges, reverse a range,
 *  insert or erase at a position, with range aggregates. For a balanced BST by key,
 *  split by value instead of by size.
 * Usage: reverse(root, l, r); move(root, l, r, k);
 *  range_query(root, l, r, [\&](Node* b){ return cnt(b); });
 * Time: $O(\log N)$
 * Status: stress-tested
 */
#pragma once

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
struct Node;
int cnt(Node* n);
struct Node {
	Node *l = 0, *r = 0;
	int val, y, c = 1;
	bool rev = 0; // lazy tag
	Node(int val) : val(val), y(rng()) {}
	void apply_rev() { swap(l, r); rev ^= 1; }
	void push() {
		if (rev) {
			if (l) l->apply_rev();
			if (r) r->apply_rev();
			rev = 0;
		}
	}
	void recalc() { c = cnt(l) + cnt(r) + 1; } // + other aggregates
};
int cnt(Node* n) { return n ? n->c : 0; }

template<class F> void each(Node* n, F f) {
	if (n) { n->push(); each(n->l, f); f(n->val); each(n->r, f); }
}

pair<Node*, Node*> split(Node* n, int k) {
	if (!n) return {};
	n->push();
	if (cnt(n->l) >= k) { // "n->val >= k" for lower_bound(k)
		auto [L,R] = split(n->l, k);
		n->l = R;
		n->recalc();
		return {L, n};
	} else {
		auto [L,R] = split(n->r,k - cnt(n->l) - 1); // and just "k"
		n->r = L;
		n->recalc();
		return {n, R};
	}
}

Node* merge(Node* l, Node* r) {
	if (!l) return r;
	if (!r) return l;
	if (l->y > r->y) {
		l->push();
		l->r = merge(l->r, r);
		return l->recalc(), l;
	} else {
		r->push();
		r->l = merge(l, r->l);
		return r->recalc(), r;
	}
}

Node* ins(Node* t, Node* n, int pos) {
	auto [l,r] = split(t, pos);
	return merge(merge(l, n), r);
}

// Example application: move the range [l, r) to index k
void move(Node*& t, int l, int r, int k) {
	Node *a, *b, *c;
	tie(a,b) = split(t, l); tie(b,c) = split(b, r - l);
	if (k <= l) t = merge(ins(a, b, k), c);
	else t = merge(a, ins(c, b, k - r));
}

void reverse(Node*& t, int l, int r) {
	Node *a, *b, *c;
	tie(a,b) = split(t, l); tie(b,c) = split(b, r - l);
	if (b) b->apply_rev();
	t = merge(merge(a, b), c);
}

// f gets the root of the subtreap for [l, r) (may be null)
template<class F> auto range_query(Node*& t, int l, int r, F f) {
	Node *a, *b, *c;
	tie(a,b) = split(t, l); tie(b,c) = split(b, r - l);
	auto ret = f(b);
	t = merge(merge(a, b), c);
	return ret;
}
