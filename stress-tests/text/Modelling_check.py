# Brute-force checks for content/graph/Modelling.txt. Prints OK.
import random, itertools
from math import comb, factorial
from fractions import Fraction
R = random.Random(12345)

def popc(x): return bin(x).count("1")

# ---------- max flow (Edmonds-Karp on matrix) ----------
def maxflow(n, cap, s, t):
    c = [row[:] for row in cap]
    f = 0
    while True:
        par = [-1] * n; par[s] = s; q = [s]
        for u in q:
            for v in range(n):
                if par[v] < 0 and c[u][v] > 0:
                    par[v] = u; q.append(v)
        if par[t] < 0:
            reach = [par[v] >= 0 for v in range(n)]
            return f, reach
        b = float("inf"); v = t
        while v != s: b = min(b, c[par[v]][v]); v = par[v]
        v = t
        while v != s: c[par[v]][v] -= b; c[v][par[v]] += b; v = par[v]
        f += b

def bip_matching(nl, nr, adj):  # adj[i] = bitmask of right
    match = [-1] * nr
    def tr(u, seen):
        for v in range(nr):
            if adj[u] >> v & 1 and not seen[v]:
                seen[v] = True
                if match[v] < 0 or tr(match[v], seen):
                    match[v] = u; return True
        return False
    return sum(tr(u, [False] * nr) for u in range(nl))

def gen_matching_brute(n, edges):  # max matching any graph, brute
    best = 0
    m = len(edges)
    for S in range(1 << m):
        used = 0; ok = True
        for i in range(m):
            if S >> i & 1:
                a, b = edges[i]
                if used >> a & 1 or used >> b & 1: ok = False; break
                used |= 1 << a | 1 << b
        if ok: best = max(best, popc(S))
    return best

def min_vc(n, edges):
    return min(popc(S) for S in range(1 << n)
               if all(S >> a & 1 or S >> b & 1 for a, b in edges))

def max_is(n, edges):
    return max(popc(S) for S in range(1 << n)
               if all(not (S >> a & 1 and S >> b & 1) for a, b in edges))

def min_edge_cover(n, edges):
    m = len(edges); best = None
    for S in range(1 << m):
        cov = 0
        for i in range(m):
            if S >> i & 1: cov |= 1 << edges[i][0] | 1 << edges[i][1]
        if cov == (1 << n) - 1:
            best = popc(S) if best is None else min(best, popc(S))
    return best

# Konig + Gallai (bipartite) + Hall deficiency
for it in range(300):
    nl, nr = R.randint(1, 5), R.randint(1, 5)
    p = R.random()
    adj = [sum(1 << j for j in range(nr) if R.random() < p) for i in range(nl)]
    edges = [(i, nl + j) for i in range(nl) for j in range(nr) if adj[i] >> j & 1]
    n = nl + nr
    nu = bip_matching(nl, nr, adj)
    assert nu == gen_matching_brute(n, edges)
    assert min_vc(n, edges) == nu                       # Konig
    assert max_is(n, edges) == n - nu
    # Hall deficiency: nu = nl - max_S (|S| - |N(S)|)
    dmax = 0
    for S in range(1 << nl):
        N = 0
        for i in range(nl):
            if S >> i & 1: N |= adj[i]
        dmax = max(dmax, popc(S) - popc(N))
    assert nu == nl - dmax
    # Konig line colouring: bipartite chromatic index = max degree
    # (checked via: edges can be split into maxdeg matchings) - brute below
# Gallai on general graphs
for it in range(300):
    n = R.randint(1, 7); p = R.random()
    edges = [(a, b) for a in range(n) for b in range(a + 1, n) if R.random() < p]
    if len(edges) > 14: continue
    nu = gen_matching_brute(n, edges); tau = min_vc(n, edges)
    assert max_is(n, edges) + tau == n
    deg = [0] * n
    for a, b in edges: deg[a] += 1; deg[b] += 1
    if all(deg):
        assert min_edge_cover(n, edges) == n - nu

# bipartite edge chromatic index = max degree (small brute colouring)
def edge_colourable(edges, k):
    m = len(edges); col = [-1] * m
    def go(i):
        if i == m: return True
        for c in range(k):
            if all(not (col[j] == c and set(edges[j]) & set(edges[i])) for j in range(i)):
                col[i] = c
                if go(i + 1): return True
        col[i] = -1
        return False
    return go(0)
for it in range(100):
    nl, nr = R.randint(1, 4), R.randint(1, 4)
    edges = [(i, nl + j) for i in range(nl) for j in range(nr) if R.random() < 0.6]
    if not edges: continue
    deg = {}
    for a, b in edges: deg[a] = deg.get(a, 0) + 1; deg[b] = deg.get(b, 0) + 1
    D = max(deg.values())
    assert edge_colourable(edges, D)

# ---------- DAG path covers ----------
def rand_dag(n, p):
    perm = list(range(n)); R.shuffle(perm)
    adj = [[False] * n for _ in range(n)]
    for i in range(n):
        for j in range(i + 1, n):
            if R.random() < p: adj[perm[i]][perm[j]] = True
    return adj

def closure(adj):
    n = len(adj); c = [r[:] for r in adj]
    for k in range(n):
        for i in range(n):
            for j in range(n):
                if c[i][k] and c[k][j]: c[i][j] = True
    return c

for it in range(300):
    n = R.randint(1, 6); adj = rand_dag(n, R.random())
    # vertex-disjoint: brute over permutations
    best = n
    for perm in itertools.permutations(range(n)):
        best = min(best, 1 + sum(not adj[perm[i]][perm[i + 1]] for i in range(n - 1)) if n else 0)
    m = bip_matching(n, n, [sum(1 << j for j in range(n) if adj[i][j]) for i in range(n)])
    assert best == n - m
    # paths may share vertices: brute set cover by all paths
    paths = set()
    def dfs(v, mask):
        paths.add(mask)
        for w in range(n):
            if adj[v][w]: dfs(w, mask | 1 << w)
    for v in range(n): dfs(v, 1 << v)
    dist = {0: 0}; q = [0]
    for s in q:
        for P in paths:
            t = s | P
            if t not in dist: dist[t] = dist[s] + 1; q.append(t)
    c = closure(adj)
    m2 = bip_matching(n, n, [sum(1 << j for j in range(n) if c[i][j]) for i in range(n)])
    assert dist[(1 << n) - 1] == n - m2

# ---------- Dilworth / Mirsky on random posets ----------
def min_partition(n, good):  # min number of 'good' sets partitioning [n]
    f = [99] * (1 << n); f[0] = 0
    for S in range(1, 1 << n):
        low = S & -S; T = S
        sub = S
        while sub:
            if sub & low and good(sub): f[S] = min(f[S], f[S ^ sub] + 1)
            sub = (sub - 1) & S
    return f[(1 << n) - 1]
for it in range(150):
    n = R.randint(1, 7); lt = closure(rand_dag(n, R.random()))
    comp = lambda a, b: lt[a][b] or lt[b][a]
    def is_chain(S):
        el = [i for i in range(n) if S >> i & 1]
        return all(comp(a, b) for a, b in itertools.combinations(el, 2))
    def is_anti(S):
        el = [i for i in range(n) if S >> i & 1]
        return all(not comp(a, b) for a, b in itertools.combinations(el, 2))
    maxchain = max(popc(S) for S in range(1 << n) if is_chain(S))
    maxanti = max(popc(S) for S in range(1 << n) if is_anti(S))
    assert min_partition(n, is_chain) == maxanti                  # Dilworth
    assert min_partition(n, is_anti) == maxchain                  # Mirsky
    m = bip_matching(n, n, [sum(1 << j for j in range(n) if lt[i][j]) for i in range(n)])
    assert maxanti == n - m

# ---------- Menger / vertex split / undirected edges ----------
for it in range(200):
    n = R.randint(2, 6); s, t = 0, n - 1
    directed = R.random() < 0.5
    edges = []
    for a in range(n):
        for b in range(n):
            if a != b and (directed or a < b) and R.random() < 0.4: edges.append((a, b))
    if len(edges) > 13: continue
    def connected(rem_e, rem_v):
        adj = [[] for _ in range(n)]
        for i, (a, b) in enumerate(edges):
            if rem_e >> i & 1 or rem_v >> a & 1 or rem_v >> b & 1: continue
            adj[a].append(b)
            if not directed: adj[b].append(a)
        seen = {s}; q = [s]
        for u in q:
            for v in adj[u]:
                if v not in seen: seen.add(v); q.append(v)
        return t in seen
    mincut_e = min(popc(S) for S in range(1 << len(edges)) if not connected(S, 0))
    cap = [[0] * n for _ in range(n)]
    for a, b in edges:
        cap[a][b] += 1
        if not directed: cap[b][a] += 1
    assert maxflow(n, cap, s, t)[0] == mincut_e
    # vertex-disjoint paths (s,t not adjacent) via split: v_in=v, v_out=v+n
    if any((a, b) in ((s, t), (t, s)) for a, b in edges): continue
    mids = [(1 << n) - 1 ^ 1 << s ^ 1 << t]
    mincut_v = min(popc(S) for S in range(1 << n) if S & (1 << s | 1 << t) == 0 and not connected(0, S))
    N = 2 * n; INF = 100
    cap = [[0] * N for _ in range(N)]
    for v in range(n): cap[v][v + n] = INF if v in (s, t) else 1
    for a, b in edges:
        cap[a + n][b] = INF
        if not directed: cap[b + n][a] = INF
    assert maxflow(N, cap, s, t + n)[0] == mincut_v

# ---------- project selection / max closure + min cut recovery ----------
for it in range(300):
    n = R.randint(1, 7)
    p = [R.randint(-10, 10) for _ in range(n)]
    req = [(a, b) for a in range(n) for b in range(n) if a != b and R.random() < 0.2]
    best = max(sum(p[i] for i in range(n) if S >> i & 1) for S in range(1 << n)
               if all(not (S >> a & 1) or S >> b & 1 for a, b in req))
    N = n + 2; s, t = n, n + 1; INF = 10 ** 6
    cap = [[0] * N for _ in range(N)]
    for i in range(n):
        if p[i] > 0: cap[s][i] = p[i]
        else: cap[i][t] = -p[i]
    for a, b in req: cap[a][b] = INF
    f, reach = maxflow(N, cap, s, t)
    assert best == sum(x for x in p if x > 0) - f
    S = [i for i in range(n) if reach[i]]
    assert all(not reach[a] or reach[b] for a, b in req)
    assert sum(p[i] for i in S) == best

# ---------- labelled connected graphs / DAGs ----------
def conn_count(n):
    E = [(a, b) for a in range(n) for b in range(a + 1, n)]; cnt = 0
    for S in range(1 << len(E)):
        par = list(range(n))
        def fd(x):
            while par[x] != x: x = par[x]
            return x
        for i, (a, b) in enumerate(E):
            if S >> i & 1: par[fd(a)] = fd(b)
        cnt += len({fd(v) for v in range(n)}) == 1
    return cnt
c = [0, 1]
for n in range(2, 12):
    c.append(2 ** comb(n, 2) - sum(comb(n - 1, k - 1) * c[k] * 2 ** comb(n - k, 2) for k in range(1, n)))
for n in range(1, 6): assert c[n] == conn_count(n)
assert c[1:7] == [1, 1, 4, 38, 728, 26704]

def dag_count(n):
    E = [(a, b) for a in range(n) for b in range(n) if a != b]; cnt = 0
    for S in range(1 << len(E)):
        inn = [0] * n
        for i, (a, b) in enumerate(E):
            if S >> i & 1: inn[b] |= 1 << a
        done = 0; ch = True
        while ch:
            ch = False
            for v in range(n):
                if not done >> v & 1 and inn[v] & ~done == 0: done |= 1 << v; ch = True
        cnt += done == (1 << n) - 1
    return cnt
a = [1]
for n in range(1, 10):
    a.append(sum((-1) ** (k + 1) * comb(n, k) * 2 ** (k * (n - k)) * a[n - k] for k in range(1, n + 1)))
for n in range(1, 5): assert a[n] == dag_count(n)
assert a[:7] == [1, 1, 3, 25, 543, 29281, 3781503]

# ---------- BEST theorem ----------
def det(M):
    M = [[Fraction(x) for x in r] for r in M]; n = len(M); d = Fraction(1)
    for i in range(n):
        piv = next((r for r in range(i, n) if M[r][i] != 0), None)
        if piv is None: return 0
        if piv != i: M[i], M[piv] = M[piv], M[i]; d = -d
        d *= M[i][i]
        for r in range(i + 1, n):
            f = M[r][i] / M[i][i]
            for k in range(i, n): M[r][k] -= f * M[i][k]
    return d
tested = 0
while tested < 60:
    n = R.randint(1, 4)
    # build eulerian multigraph as union of random cycles
    edges = []
    for _ in range(R.randint(1, 3)):
        L = R.randint(1, 3); cyc = [R.randrange(n) for _ in range(L)]
        for i in range(L): edges.append((cyc[i], cyc[(i + 1) % L]))
    if len(edges) > 8: continue
    verts = {v for e in edges for v in e}
    # connectivity of vertices with edges
    par = {v: v for v in verts}
    def fd(x):
        while par[x] != x: x = par[x]
        return x
    for x, y in edges: par[fd(x)] = fd(y)
    if len({fd(v) for v in verts}) > 1: continue
    m = len(edges); w = edges[0][0]
    # brute: number of edge sequences starting with edge 0 forming Euler circuit
    cnt = 0
    def go(cur, used, k):
        global cnt
        if k == m:
            cnt += cur == w; return
        for i in range(m):
            if not used >> i & 1 and edges[i][0] == cur: go(edges[i][1], used | 1 << i, k + 1)
    go(edges[0][1], 1, 1)
    V = sorted(verts); idx = {v: i for i, v in enumerate(V)}; k = len(V)
    L = [[0] * k for _ in range(k)]
    deg = [0] * k
    for x, y in edges:
        L[idx[x]][idx[y]] -= 1; L[idx[y]][idx[y]] += 1; deg[idx[x]] += 1
    r = idx[w]
    sub = [[L[i][j] for j in range(k) if j != r] for i in range(k) if i != r]
    tw = det(sub) if k > 1 else 1
    prod = 1
    for d in deg: prod *= factorial(d - 1)
    assert cnt == tw * prod, (edges, cnt, tw, prod)
    tested += 1

# ---------- tournaments ----------
for n in range(1, 6):
    pairs = list(itertools.combinations(range(n), 2))
    for S in range(1 << len(pairs)):
        beat = [[False] * n for _ in range(n)]
        for i, (x, y) in enumerate(pairs):
            if S >> i & 1: beat[x][y] = True
            else: beat[y][x] = True
        sc = sorted(sum(r) for r in beat)
        # Hamiltonian path always
        assert any(all(beat[p[i]][p[i + 1]] for i in range(n - 1)) for p in itertools.permutations(range(n)))
        # 3-cycles
        tri = sum(1 for x, y, z in itertools.combinations(range(n), 3)
                  if (beat[x][y] and beat[y][z] and beat[z][x]) or (beat[x][z] and beat[z][y] and beat[y][x]))
        assert tri == comb(n, 3) - sum(comb(s, 2) for s in sc)
        # strongly connected <=> hamiltonian cycle (n>=3)
        reach = [r[:] for r in beat]
        for k in range(n):
            for i in range(n):
                for j in range(n):
                    if reach[i][k] and reach[k][j]: reach[i][j] = True
        strong = all(reach[i][j] for i in range(n) for j in range(n) if i != j)
        if n >= 3:
            ham = any(all(beat[p[i]][p[(i + 1) % n]] for i in range(n)) for p in itertools.permutations(range(n)) if p[0] == 0)
            assert strong == ham
    # Landau: all sequences satisfying condition are realised
    realised = set()
    for S in range(1 << len(pairs)):
        sc = [0] * n
        for i, (x, y) in enumerate(pairs): sc[x if S >> i & 1 else y] += 1
        realised.add(tuple(sorted(sc)))
    for seq in itertools.combinations_with_replacement(range(n), n):
        ok = all(sum(seq[:k]) >= comb(k, 2) for k in range(1, n + 1)) and sum(seq) == comb(n, 2)
        assert ok == (seq in realised)

# ---------- Ore / Dirac, Mantel / Turan ----------
def hamcycle(n, adj):
    if n < 3: return False
    full = (1 << n) - 1
    dp = [[False] * n for _ in range(1 << n)]; dp[1][0] = True
    for S in range(1 << n):
        for v in range(n):
            if dp[S][v]:
                for w in range(n):
                    if adj[v] >> w & 1 and not S >> w & 1: dp[S | 1 << w][w] = True
    return any(dp[full][v] and adj[v] & 1 for v in range(n))
for n in range(3, 7):
    E = list(itertools.combinations(range(n), 2))
    maxtri = 0; maxk4 = 0
    for S in range(1 << len(E)):
        adj = [0] * n
        for i, (x, y) in enumerate(E):
            if S >> i & 1: adj[x] |= 1 << y; adj[y] |= 1 << x
        deg = [popc(a) for a in adj]
        if all(deg[u] + deg[v] >= n for u, v in E if not adj[u] >> v & 1):
            assert hamcycle(n, adj)
        m = popc(S)
        if not any(adj[x] >> y & 1 and adj[y] >> z & 1 and adj[x] >> z & 1 for x, y, z in itertools.combinations(range(n), 3)):
            maxtri = max(maxtri, m)
        if not any(all(adj[a] >> b & 1 for a, b in itertools.combinations(q, 2)) for q in itertools.combinations(range(n), 4)):
            maxk4 = max(maxk4, m)
    assert maxtri == n * n // 4
    # Turan graph T(n,3) edges
    parts = [n // 3 + (i < n % 3) for i in range(3)]
    assert maxk4 == comb(n, 2) - sum(comb(x, 2) for x in parts)
    assert maxk4 <= (1 - 1 / 3) * n * n / 2

# ---------- max antichain from any min vertex cover of split graph ----------
for it in range(150):
    n = R.randint(1, 6); lt = closure(rand_dag(n, R.random()))
    E = [(i, n + j) for i in range(n) for j in range(n) if lt[i][j]]
    N = 2 * n
    tau = min_vc(N, E)
    width = max(popc(S) for S in range(1 << n)
                if all(not lt[a][b] for a in range(n) for b in range(n) if S >> a & 1 and S >> b & 1))
    for C in range(1 << N):
        if popc(C) == tau and all(C >> a & 1 or C >> b & 1 for a, b in E):
            A = [x for x in range(n) if not C >> x & 1 and not C >> (x + n) & 1]
            assert len(A) == width and all(not lt[a][b] for a in A for b in A)

# ---------- sequence: min #non-increasing subseqs = LIS (strict) ----------
for it in range(300):
    n = R.randint(1, 7); a = [R.randint(1, 4) for _ in range(n)]
    def ok_noninc(S):
        b = [a[i] for i in range(n) if S >> i & 1]
        return all(x >= y for x, y in zip(b, b[1:]))
    def ok_inc(S):
        b = [a[i] for i in range(n) if S >> i & 1]
        return all(x < y for x, y in zip(b, b[1:]))
    lis = max(popc(S) for S in range(1, 1 << n) if ok_inc(S))
    lnd = max(popc(S) for S in range(1, 1 << n) if ok_noninc(S))
    assert min_partition(n, ok_noninc) == lis
    assert min_partition(n, ok_inc) == lnd

# ---------- cut models: penalty arcs, two-label, bipartite MWIS ----------
def mincut_val(N, cap, s, t): return maxflow(N, cap, s, t)[0]
for it in range(300):
    n = R.randint(1, 6); s, t = n, n + 1; N = n + 2; INF = 10 ** 6
    # selection with "pay c if v chosen but u not"
    p = [R.randint(-8, 8) for _ in range(n)]
    pen = [(v, u, R.randint(0, 6)) for v in range(n) for u in range(n) if v != u and R.random() < 0.25]
    best = max(sum(p[i] for i in range(n) if S >> i & 1) - sum(c for v, u, c in pen if S >> v & 1 and not S >> u & 1)
               for S in range(1 << n))
    cap = [[0] * N for _ in range(N)]
    for i in range(n):
        if p[i] > 0: cap[s][i] += p[i]
        else: cap[i][t] += -p[i]
    for v, u, c in pen: cap[v][u] += c
    assert best == sum(x for x in p if x > 0) - mincut_val(N, cap, s, t)
    # two-label
    A = [R.randint(0, 9) for _ in range(n)]; B = [R.randint(0, 9) for _ in range(n)]
    pairs = [(i, j, R.randint(0, 5)) for i in range(n) for j in range(i + 1, n) if R.random() < 0.4]
    best = min(sum(A[i] if S >> i & 1 else B[i] for i in range(n)) + sum(c for i, j, c in pairs if (S >> i & 1) != (S >> j & 1))
               for S in range(1 << n))
    cap = [[0] * N for _ in range(N)]
    for i in range(n): cap[s][i] += B[i]; cap[i][t] += A[i]
    for i, j, c in pairs: cap[i][j] += c; cap[j][i] += c
    assert best == mincut_val(N, cap, s, t)
    # bipartite max weight independent set
    nl = R.randint(0, n); w = [R.randint(1, 9) for _ in range(n)]
    conf = [(i, j) for i in range(nl) for j in range(nl, n) if R.random() < 0.4]
    best = max(sum(w[i] for i in range(n) if S >> i & 1) for S in range(1 << n)
               if all(not (S >> i & 1 and S >> j & 1) for i, j in conf))
    cap = [[0] * N for _ in range(N)]
    for i in range(nl): cap[s][i] = w[i]
    for j in range(nl, n): cap[j][t] = w[j]
    for i, j in conf: cap[i][j] = INF
    assert best == sum(w) - mincut_val(N, cap, s, t)

# ---------- Eulerian digraph: #arborescences into w == out of w ----------
for it in range(200):
    n = R.randint(2, 5); edges = []
    for _ in range(R.randint(1, 4)):
        L = R.randint(2, 4); cyc = [R.randrange(n) for _ in range(L)]
        edges += [(cyc[i], cyc[(i + 1) % L]) for i in range(L) if cyc[i] != cyc[(i + 1) % L]]
    Lin = [[0] * n for _ in range(n)]; Lout = [[0] * n for _ in range(n)]
    for x, y in edges:
        Lin[x][y] -= 1; Lin[y][y] += 1; Lout[x][y] -= 1; Lout[x][x] += 1
    for r in range(n):
        a1 = det([[Lin[i][j] for j in range(n) if j != r] for i in range(n) if i != r])
        a2 = det([[Lout[i][j] for j in range(n) if j != r] for i in range(n) if i != r])
        assert a1 == a2

print("OK")
