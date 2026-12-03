# Generates random expressions for ExpressionParser.cpp.
# Expected values come from Python's own parser (ast) on the same
# string with C++ semantics for / and %, and are cross-checked
# against the generating tree. Output: "expr<TAB>value" lines.
import ast, random, sys

LIM = 2**62
def tdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q
def tmod(a, b): return a - b * tdiv(a, b)
class Bad(Exception): pass
def chk(v):
    if abs(v) > LIM: raise Bad()
    return v
def binop(op, a, b):
    if op == '+': return chk(a + b)
    if op == '-': return chk(a - b)
    if op == '*': return chk(a * b)
    if op in '/%':
        if b == 0: raise Bad()
        return chk(tdiv(a, b) if op == '/' else tmod(a, b))
    if op == '^':
        if b < 0 or (abs(a) > 1 and b > 62): raise Bad()
        return chk(a ** b)

def gen(d):
    # node: ('n', v) | ('u', op, x) | ('b', op, l, r)
    if d == 0 or random.random() < 0.25:
        k = random.random()
        v = random.randint(0, 3) if k < .4 else random.randint(0, 20) if k < .8 else random.randint(0, 10**random.randint(1, 18))
        return ('n', v)
    if random.random() < 0.15: return ('u', random.choice('-+'), gen(d - 1))
    op = random.choice('+-*/%^' if random.random() < .9 else '^')
    return ('b', op, gen(d - 1), gen(d - 1))

def val(t):
    if t[0] == 'n': return t[1]
    if t[0] == 'u': return chk(-val(t[2])) if t[1] == '-' else val(t[2])
    return binop(t[1], val(t[2]), val(t[3]))

def lev(t):
    if t[0] == 'n': return 5
    if t[0] == 'u': return 3
    return {'+': 1, '-': 1, '*': 2, '/': 2, '%': 2, '^': 4}[t[1]]

def sp(): return ' ' * random.choice([0, 0, 0, 1, 2]) if random.random() < .5 else ''
def par(s, need):
    if need or random.random() < 0.05: return '(' + sp() + s + sp() + ')'
    return s
def show(t):
    if t[0] == 'n': return str(t[1])
    if t[0] == 'u': return t[1] + sp() + par(show(t[2]), lev(t[2]) < 3)
    op, l, r = t[1], t[2], t[3]
    L = lev(t)
    if op == '^':
        ls, rs = par(show(l), lev(l) < 5), par(show(r), lev(r) < 3)
    else:
        ls, rs = par(show(l), lev(l) < L), par(show(r), lev(r) <= L)
    return ls + sp() + op + sp() + rs

def pyeval(s):
    e = ast.parse(s.strip().replace('^', '**').replace('/', '//'), mode='eval').body
    def ev(n):
        if isinstance(n, ast.Constant): return n.value
        if isinstance(n, ast.UnaryOp):
            v = ev(n.operand)
            return -v if isinstance(n.op, ast.USub) else v
        a, b = ev(n.left), ev(n.right)
        o = {ast.Add: '+', ast.Sub: '-', ast.Mult: '*', ast.FloorDiv: '/', ast.Mod: '%', ast.Pow: '^'}[type(n.op)]
        return binop(o, a, b)
    return ev(e)

random.seed(int(sys.argv[2]) if len(sys.argv) > 2 else 1)
N = int(sys.argv[1]) if len(sys.argv) > 1 else 100000
out = []
while len(out) < N:
    t = gen(random.randint(0, 7))
    try:
        v = val(t)
    except Bad:
        continue
    s = sp() + show(t) + sp()
    assert pyeval(s) == v, s
    out.append(s + '\t' + str(v))
print('\n'.join(out))
