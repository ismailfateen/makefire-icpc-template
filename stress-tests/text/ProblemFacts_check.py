# Brute-force checks for content/various/ProblemFacts.txt. Prints OK.
import random, itertools, math
from fractions import Fraction as Fr
from math import comb, isqrt
R = random.Random(2026)

# ---------- Manhattan / Chebyshev ----------
for it in range(2000):
    x1, y1, x2, y2 = [R.randint(-50, 50) for _ in range(4)]
    u1, v1, u2, v2 = x1 + y1, x1 - y1, x2 + y2, x2 - y2
    assert abs(x1 - x2) + abs(y1 - y2) == max(abs(u1 - u2), abs(v1 - v2))
    assert 2 * max(abs(x1 - x2), abs(y1 - y2)) == abs(u1 - u2) + abs(v1 - v2)
for it in range(200):
    k = R.randint(1, 4); P = [[R.randint(-20, 20) for _ in range(k)] for _ in range(R.randint(1, 8))]
    brute = max(sum(abs(a - b) for a, b in zip(p, q)) for p in P for q in P)
    best = 0
    for s in itertools.product([1, -1], repeat=k):
        vals = [sum(c * x for c, x in zip(s, p)) for p in P]
        best = max(best, max(vals) - min(vals))
    assert brute == best

# ---------- expectations ----------
for it in range(100):
    w = [R.randint(0, 5) for _ in range(8)]; tot = sum(w) or 1
    E = Fr(sum(i * w[i] for i in range(8)), tot)
    assert E == sum(Fr(sum(w[k:]), tot) for k in range(1, 8))
for n in range(1, 8):
    H = sum(Fr(1, i) for i in range(1, n + 1)); fp = inv = cyc = rec = 0; N = 0
    for p in itertools.permutations(range(n)):
        N += 1; fp += sum(p[i] == i for i in range(n))
        inv += sum(p[i] > p[j] for i in range(n) for j in range(i + 1, n))
        seen = [0] * n
        for i in range(n):
            if not seen[i]:
                cyc += 1; j = i
                while not seen[j]: seen[j] = 1; j = p[j]
        m = -1
        for x in p:
            if x > m: rec += 1; m = x
    assert Fr(fp, N) == 1 and Fr(inv, N) == Fr(n * (n - 1), 4)
    assert Fr(cyc, N) == H and Fr(rec, N) == H
for n in range(1, 6):
    for k in range(0, 6):
        tot = sum(len(set(t)) for t in itertools.product(range(n), repeat=k))
        assert Fr(tot, n ** k) == n * (1 - Fr(n - 1, n) ** k)

def solve(A, b):
    n = len(A); M = [A[i][:] + [b[i]] for i in range(n)]
    for c in range(n):
        p = next(r for r in range(c, n) if M[r][c] != 0); M[c], M[p] = M[p], M[c]
        for r in range(n):
            if r != c and M[r][c] != 0:
                f = M[r][c] / M[c][c]
                M[r] = [a - f * bb for a, bb in zip(M[r], M[c])]
    return [M[i][n] / M[i][i] for i in range(n)]
# coupon collector: Markov chain on #distinct seen
for n in range(1, 9):
    A = [[Fr(0)] * n for _ in range(n)]; b = [Fr(1)] * n
    for i in range(n):  # E_i = 1 + i/n E_i + (n-i)/n E_{i+1}
        A[i][i] += 1 - Fr(i, n)
        if i + 1 < n: A[i][i + 1] -= Fr(n - i, n)
    assert solve(A, b)[0] == n * sum(Fr(1, i) for i in range(1, n + 1))
# gambler's ruin / hitting times
for n in range(2, 10):
    for p in [Fr(1, 2), Fr(1, 3), Fr(3, 5)]:
        q = 1 - p; m = n - 1  # unknowns states 1..n-1
        A = [[Fr(0)] * m for _ in range(m)]; bP = [Fr(0)] * m; bT = [Fr(1)] * m
        for i in range(1, n):
            A[i - 1][i - 1] = Fr(1)
            if i + 1 < n: A[i - 1][i] -= p
            else: bP[i - 1] += p
            if i - 1 > 0: A[i - 1][i - 2] -= q
        P = solve(A, bP); T = solve(A, bT)
        for i in range(1, n):
            if p == Fr(1, 2):
                assert P[i - 1] == Fr(i, n) and T[i - 1] == i * (n - i)
            else:
                r = q / p; assert P[i - 1] == (1 - r ** i) / (1 - r ** n)
    # reflecting at 0, fair: from 0 to n takes n^2
    A = [[Fr(0)] * n for _ in range(n)]; b = [Fr(1)] * n
    for i in range(n):
        A[i][i] = Fr(1)
        if i == 0:
            A[0][1 if n > 1 else 0] -= 1
        else:
            A[i][i - 1] -= Fr(1, 2)
            if i + 1 < n: A[i][i + 1] -= Fr(1, 2)
    assert solve(A, b)[0] == n * n
# return time 2E/deg on random connected graphs
for it in range(60):
    n = R.randint(2, 6)
    while True:
        E = [(a, b) for a in range(n) for b in range(a + 1, n) if R.random() < 0.5]
        par = list(range(n))
        def fd(x):
            while par[x] != x: x = par[x]
            return x
        for a, b in E: par[fd(a)] = fd(b)
        if len({fd(v) for v in range(n)}) == 1: break
    adj = [[] for _ in range(n)]
    for a, b in E: adj[a].append(b); adj[b].append(a)
    v = 0; others = list(range(1, n)); idx = {u: i for i, u in enumerate(others)}
    A = [[Fr(0)] * (n - 1) for _ in range(n - 1)]; b = [Fr(1)] * (n - 1)
    for u in others:
        A[idx[u]][idx[u]] += 1
        for w in adj[u]:
            if w != v: A[idx[u]][idx[w]] -= Fr(1, len(adj[u]))
    h = solve(A, b)
    ret = 1 + sum(Fr(1, len(adj[v])) * h[idx[w]] for w in adj[v])
    assert ret == Fr(2 * len(E), len(adj[v]))

# ---------- scheduling ----------
for it in range(400):
    n = R.randint(1, 6)
    a = [R.randint(1, 9) for _ in range(n)]; b = [R.randint(1, 9) for _ in range(n)]
    def mk(order):
        t1 = t2 = 0
        for i in order: t1 += a[i]; t2 = max(t2, t1) + b[i]
        return t2
    best = min(mk(p) for p in itertools.permutations(range(n)))
    first = sorted([i for i in range(n) if a[i] <= b[i]], key=lambda i: a[i])
    second = sorted([i for i in range(n) if a[i] > b[i]], key=lambda i: -b[i])
    assert mk(first + second) == best
    # Smith's rule
    t = a; w = b
    def wc(order):
        c = s = 0
        for i in order: c += t[i]; s += w[i] * c
        return s
    best = min(wc(p) for p in itertools.permutations(range(n)))
    import functools
    o = sorted(range(n), key=functools.cmp_to_key(lambda i, j: t[i] * w[j] - t[j] * w[i]))
    assert wc(o) == best
    # EDD minimizes max lateness
    d = [R.randint(1, 30) for _ in range(n)]
    def lat(order):
        c = 0; L = -10 ** 9
        for i in order: c += t[i]; L = max(L, c - d[i])
        return L
    assert lat(sorted(range(n), key=lambda i: d[i])) == min(lat(p) for p in itertools.permutations(range(n)))
    # Moore-Hodgson: max #jobs on time
    import heapq
    hp = []; c = 0
    for i in sorted(range(n), key=lambda i: d[i]):
        heapq.heappush(hp, -t[i]); c += t[i]
        if c > d[i]: c += heapq.heappop(hp)
    bestcnt = 0
    for S in range(1 << n):
        J = sorted([i for i in range(n) if S >> i & 1], key=lambda i: d[i]); c2 = 0; ok = True
        for i in J:
            c2 += t[i]
            if c2 > d[i]: ok = False
        if ok: bestcnt = max(bestcnt, len(J))
    assert len(hp) == bestcnt
    # unit jobs with deadlines and profits
    pr = [R.randint(1, 20) for _ in range(n)]; dl = [R.randint(1, n) for _ in range(n)]
    hp = []
    for i in sorted(range(n), key=lambda i: dl[i]):
        heapq.heappush(hp, pr[i])
        if len(hp) > dl[i]: heapq.heappop(hp)
    best = 0
    for S in range(1 << n):
        J = sorted(dl[i] for i in range(n) if S >> i & 1)
        if all(J[k] >= k + 1 for k in range(len(J))): best = max(best, sum(pr[i] for i in range(n) if S >> i & 1))
    assert sum(hp) == best
    slot = [False] * (n + 1); tot = 0
    for i in sorted(range(n), key=lambda i: -pr[i]):
        for s in range(dl[i], 0, -1):
            if not slot[s]: slot[s] = True; tot += pr[i]; break
    assert tot == best
# smallest concatenation
for it in range(400):
    S = ["".join(R.choice("ab") for _ in range(R.randint(1, 3))) for _ in range(R.randint(1, 5))]
    o = sorted(S, key=functools.cmp_to_key(lambda x, y: -1 if x + y < y + x else (1 if x + y > y + x else 0)))
    assert "".join(o) == min("".join(p) for p in itertools.permutations(S))

# ---------- fractional programming ----------
for it in range(300):
    n = R.randint(1, 7); k = R.randint(1, n)
    a = [R.randint(0, 20) for _ in range(n)]; b = [R.randint(1, 20) for _ in range(n)]
    best = max(Fr(sum(a[i] for i in c), sum(b[i] for i in c)) for c in itertools.combinations(range(n), k))
    lam = Fr(0)
    while True:
        c = sorted(range(n), key=lambda i: -(a[i] - lam * b[i]))[:k]
        nl = Fr(sum(a[i] for i in c), sum(b[i] for i in c))
        if nl == lam: break
        lam = nl
    assert lam == best
    # binary-search criterion: max sum(a - L b) >= 0 iff L <= best
    for L in [best - Fr(1, 1000), best, best + Fr(1, 1000)]:
        c = sorted(range(n), key=lambda i: -(a[i] - L * b[i]))[:k]
        assert (sum(a[i] - L * b[i] for i in c) >= 0) == (L <= best)

# ---------- tree knapsack merge cost ----------
for it in range(300):
    n = R.randint(1, 300); K = R.randint(1, 30)
    kind = it % 3
    par = [-1] + [(i - 1 if kind == 0 else 0 if kind == 1 else R.randrange(i)) for i in range(1, n)]
    sz = [1] * n; full = capd = 0
    for v in range(n - 1, 0, -1):
        p = par[v]
        full += sz[p] * sz[v]; capd += min(sz[p], K) * min(sz[v], K)
        sz[p] += sz[v]
    assert full == comb(n, 2)
    assert capd <= 2 * n * K

# ---------- sliding puzzle parity ----------
def check_board(H, W):
    N = H * W; goal = tuple(list(range(1, N)) + [0])
    seen = {goal}; q = [goal]
    for s in q:
        z = s.index(0); r, c = divmod(z, W)
        for dr, dc in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            rr, cc = r + dr, c + dc
            if 0 <= rr < H and 0 <= cc < W:
                l = list(s); l[z], l[rr * W + cc] = l[rr * W + cc], l[z]; t = tuple(l)
                if t not in seen: seen.add(t); q.append(t)
    for s in itertools.permutations(range(N)):
        tiles = [x for x in s if x]
        inv = sum(tiles[i] > tiles[j] for i in range(len(tiles)) for j in range(i + 1, len(tiles)))
        z = s.index(0); rowb = H - z // W  # 1-based from bottom
        rule = inv % 2 == 0 if W % 2 else (inv + rowb) % 2 == 1
        assert rule == (s in seen), (H, W, s)
    assert len(seen) * 2 == math.factorial(N)
for H, W in [(2, 2), (2, 3), (3, 2), (3, 3), (2, 4), (4, 2)]: check_board(H, W)

# ---------- Wythoff ----------
M = 200
win = [[False] * M for _ in range(M)]
for x in range(M):
    for y in range(M):
        w = any(not win[x - k][y] for k in range(1, x + 1)) or any(not win[x][y - k] for k in range(1, y + 1)) \
            or any(not win[x - k][y - k] for k in range(1, min(x, y) + 1))
        win[x][y] = w
lose = {(x, y) for x in range(M) for y in range(M) if not win[x][y]}
mine = set()
for k in range(0, M):
    ak = (k + isqrt(5 * k * k)) // 2; bk = ak + k
    assert ak == math.floor(k * (1 + 5 ** 0.5) / 2)
    if bk < M: mine.add((ak, bk)); mine.add((bk, ak))
assert lose == mine

# ---------- prefix function ----------
def pf(s):
    p = [0] * len(s)
    for i in range(1, len(s)):
        g = p[i - 1]
        while g and s[i] != s[g]: g = p[g - 1]
        p[i] = g + (s[i] == s[g])
    return p
for it in range(3000):
    s = "".join(R.choice("ab" if it % 2 else "abc") for _ in range(R.randint(1, 12)))
    n = len(s); p = pf(s)
    periods = [q for q in range(1, n + 1) if all(s[i] == s[i + q] for i in range(n - q))]
    assert periods[0] == n - p[-1]
    chain = []; g = p[-1]
    while g: chain.append(n - g); g = p[g - 1]
    assert sorted(chain + [n]) == periods
    power = any(n % q == 0 and q < n and s == s[:q] * (n // q) for q in range(1, n))
    q0 = n - p[-1]
    assert power == (q0 < n and n % q0 == 0)

# ---------- edit distance ----------
def ed(a, b):
    d = [[i + j if i * j == 0 else 0 for j in range(len(b) + 1)] for i in range(len(a) + 1)]
    for i in range(1, len(a) + 1):
        for j in range(1, len(b) + 1):
            d[i][j] = min(d[i - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + (a[i - 1] != b[j - 1]))
    return d[-1][-1]
def ed_bfs(a, b):
    lim = max(len(a), len(b)) + 1
    dist = {a: 0}; q = [a]
    for s in q:
        if s == b: return dist[s]
        nb = set()
        for i in range(len(s) + 1):
            for ch in "ab":
                if len(s) < lim: nb.add(s[:i] + ch + s[i:])
                if i < len(s): nb.add(s[:i] + ch + s[i + 1:])
            if i < len(s): nb.add(s[:i] + s[i + 1:])
        for t in nb:
            if t not in dist: dist[t] = dist[s] + 1; q.append(t)
for it in range(300):
    a = "".join(R.choice("ab") for _ in range(R.randint(0, 4)))
    b = "".join(R.choice("ab") for _ in range(R.randint(0, 4)))
    assert ed(a, b) == ed_bfs(a, b)

# ---------- solids (numeric integration / Monte Carlo) ----------
def integ(f, lo, hi, n=20000):
    h = (hi - lo) / n
    return sum(f(lo + (i + 0.5) * h) for i in range(n)) * h
pi = math.pi
r, h = 1.7, 0.6
assert abs(integ(lambda z: pi * (r * r - z * z), r - h, r) - pi * h * h * (3 * r - h) / 3) < 1e-6
assert abs(integ(lambda z: pi * (r * r - z * z), -r, r) - 4 / 3 * pi * r ** 3) < 1e-6
# sphere zone area = 2 pi r h (Archimedes): integrate 2 pi r dz
R1, R2, H = 2.0, 0.7, 1.3
assert abs(integ(lambda z: pi * (R1 + (R2 - R1) * z / H) ** 2, 0, H) - pi * H * (R1 * R1 + R1 * R2 + R2 * R2) / 3) < 1e-6
sl = math.hypot(R1 - R2, H)
assert abs(integ(lambda z: 2 * pi * (R1 + (R2 - R1) * z / H) * sl / H, 0, H) - pi * (R1 + R2) * sl) < 1e-6
# cone = frustum with top radius 0
assert abs(integ(lambda z: pi * (R1 * (1 - z / H)) ** 2, 0, H) - pi * R1 * R1 * H / 3) < 1e-6
assert abs(integ(lambda z: 2 * pi * R1 * (1 - z / H) * math.hypot(R1, H) / H, 0, H) - pi * R1 * math.hypot(R1, H)) < 1e-6
# sphere zone area 2 pi r h: surface of revolution with radius sqrt(r^2-z^2)
rr = 1.7
def zone(z0, z1):
    f = lambda z: 2 * pi * math.sqrt(rr * rr - z * z) * rr / math.sqrt(rr * rr - z * z)
    return integ(f, z0, z1)
assert abs(zone(-0.3, 0.9) - 2 * pi * rr * 1.2) < 1e-6
assert abs(zone(-rr + 1e-12, rr - 1e-12) - 4 * pi * rr * rr) < 1e-6
# torus area: integrate 2 pi (R + r cos t) r dt
TR, Tr = 3.0, 1.0
assert abs(integ(lambda t: 2 * pi * (TR + Tr * math.cos(t)) * Tr, 0, 2 * pi) - 4 * pi * pi * TR * Tr) < 1e-6
a_, b_ = 3.0, 1.2
assert abs(integ(lambda x: 2 * b_ * math.sqrt(max(0, 1 - x * x / a_ / a_)), -a_, a_, 200000) - pi * a_ * b_) < 1e-4
# torus volume 2 pi^2 R r^2 (Pappus) by integrating cross sections
Rt, rt = 3.0, 1.0
assert abs(integ(lambda z: pi * ((Rt + math.sqrt(rt * rt - z * z)) ** 2 - (Rt - math.sqrt(rt * rt - z * z)) ** 2), -rt, rt, 200000)
           - 2 * pi * pi * Rt * rt * rt) < 1e-4
# Girard: octant triangle (3 right angles) area = r^2 * pi/2 = 4 pi r^2 / 8
assert abs(1.0 ** 2 * (3 * pi / 2 - pi) - 4 * pi / 8) < 1e-12
# Girard on random triangles by Monte Carlo
def angle_at(A, B, C):
    def tang(P, Q):
        d = sum(p * q for p, q in zip(P, Q)); v = [q - d * p for p, q in zip(P, Q)]
        n_ = math.sqrt(sum(x * x for x in v)); return [x / n_ for x in v]
    u, v = tang(A, B), tang(A, C)
    return math.acos(max(-1, min(1, sum(x * y for x, y in zip(u, v)))))
def norm(v): n_ = math.sqrt(sum(x * x for x in v)); return [x / n_ for x in v]
def cross(a, b): return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
def dot(a, b): return sum(x * y for x, y in zip(a, b))
G = random.Random(5)
for it in range(3):
    A, B, C = [norm([G.gauss(0, 1) for _ in range(3)]) for _ in range(3)]
    if dot(cross(A, B), C) < 0: B, C = C, B
    E = angle_at(A, B, C) + angle_at(B, C, A) + angle_at(C, A, B) - pi
    inside = 0; T = 400000
    for _ in range(T):
        P = [G.gauss(0, 1) for _ in range(3)]
        if dot(cross(A, B), P) >= 0 and dot(cross(B, C), P) >= 0 and dot(cross(C, A), P) >= 0: inside += 1
    assert abs(inside / T * 4 * pi - E) < 0.03, (inside / T * 4 * pi, E)

print("OK")
