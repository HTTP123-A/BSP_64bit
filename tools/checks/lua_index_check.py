"""lua_index_check.py - B20.9 (23.12): no data script may index a nil table entry while it loads.

  python -B tools/checks/lua_index_check.py DIR_OR_FILE... [--plant]     exit 0 clean, 1 findings, 2 usage / plant missed

Why: B20.9 stopped every machine at the main menu ("lua64: Lua error outside of a protected call") because the sfx layer appended
    ArcadeTable[352]["Bullet"][1]["FireEfx"] = 790
to classtables/arcade/deviceclasses.lua, and the game's ArcadeTable[352].Bullet[1] is commented out (--[[ ... ]]): index of nil while
the class table loads through dofile, outside any pcall -> the whole game stops. Text tools that edit these tables line by line are
comment-blind; this check reads the file as Lua does.

What it does, per .lua file (statically, no Lua needed): every top-level table built by a constructor is modelled (nested tables, keys
as Lua normalises them); then each top-level assignment `Root[k1][k2]...[kn] = v` is applied in order and every prefix Root[k1]..[ki]
(i < n) must be a table. Anything the model cannot know is OPAQUE and never reported: tables passed to or read by other code, values
of calls, assignments inside functions / if / loops (they only make the touched path opaque), roots not built in this file.
So a finding is certain: the script, run top to bottom, indexes nil (or a number / string / boolean) at that line.
"""
import os, re, sys

KEYWORDS = {'and', 'break', 'do', 'else', 'elseif', 'end', 'false', 'for', 'function', 'if', 'in', 'local', 'nil', 'not', 'or',
            'repeat', 'return', 'then', 'true', 'until', 'while'}
BINOPS = {'+': 6, '-': 6, '*': 7, '/': 7, '%': 7, '^': 10, '..': 5, '==': 3, '~=': 3, '<': 3, '<=': 3, '>': 3, '>=': 3, 'and': 2, 'or': 1}


class Opaque:      # a value the model does not know (may be a table, may have any keys)
    pass
OPAQUE = Opaque()


class Scalar:      # a known non-table value (number, string, boolean, function)
    def __init__(self, what): self.what = what
NIL = None


class Table:
    def __init__(self): self.d = {}; self.opaque = False


def long_end(text, i, sep):
    """index after the closing bracket of a long string / comment whose opening bracket ends at i. As the game's llex.c (LUA_COMPAT_LSTR 2):
    inside a level-0 bracket a [[ opens a nested level that a ]] closes (an old "--[[ .. --[[ .. ]] .. ]]" stays ONE comment)."""
    n, cont, close, open_ = len(text), 0, ']%s]' % ('=' * sep), '[%s[' % ('=' * sep)
    while i < n:
        if text.startswith(open_, i): cont += 1; i += len(open_); continue
        if text.startswith(close, i):
            i += len(close)
            if sep == 0:
                cont -= 1
                if cont >= 0: continue
            return i
        i += 1
    return n


def tokens(text):
    """[(kind, value, line)]: kind in name / kw / num / str / op / eof. Comments and long strings as Lua 5.1 reads them."""
    out, i, n, line = [], 0, len(text), 1
    while i < n:
        c = text[i]
        if c == '\n': line += 1; i += 1; continue
        if c in ' \t\r\f\v': i += 1; continue
        if text.startswith('--', i):
            m = re.match(r'--\[(=*)\[', text[i:i + 70])
            if m:
                j = long_end(text, i + len(m.group(0)), len(m.group(1)))
            else:
                j = text.find('\n', i); j = n if j < 0 else j
            line += text.count('\n', i, j); i = j; continue
        m = re.match(r'\[(=*)\[', text[i:i + 70])
        if m:
            j = long_end(text, i + len(m.group(0)), len(m.group(1)))
            out.append(('str', text[i + len(m.group(0)):j - len(m.group(1)) - 2].lstrip('\n'), line)); line += text.count('\n', i, j); i = j; continue
        if c in '"\'':
            j, buf = i + 1, []
            while j < n and text[j] != c:
                if text[j] == '\\' and j + 1 < n:
                    e = text[j + 1]
                    if e.isdigit():
                        k = re.match(r'\d{1,3}', text[j + 1:j + 4]).group(0); buf.append(chr(int(k))); j += 1 + len(k); continue
                    buf.append({'n': '\n', 't': '\t', 'r': '\r', 'a': '\a', 'b': '\b', 'f': '\f', 'v': '\v', '\n': '\n'}.get(e, e)); j += 2; continue
                if text[j] == '\n': break
                buf.append(text[j]); j += 1
            out.append(('str', ''.join(buf), line)); i = j + 1; continue
        m = re.match(r'0[xX][0-9a-fA-F]+|(\d+\.?\d*|\.\d+)([eE][-+]?\d+)?', text[i:i + 80])
        if m and (c.isdigit() or (c == '.' and i + 1 < n and text[i + 1].isdigit())):
            s = m.group(0); out.append(('num', float(int(s, 16)) if s[:2].lower() == '0x' else float(s), line)); i += len(s); continue
        m = re.match(r'[A-Za-z_]\w*', text[i:i + 200])
        if m:
            w = m.group(0); out.append(('kw' if w in KEYWORDS else 'name', w, line)); i += len(w); continue
        for op in ('...', '..', '==', '~=', '<=', '>=', '::'):
            if text.startswith(op, i): out.append(('op', op, line)); i += len(op); break
        else:
            out.append(('op', c, line)); i += 1
    out.append(('eof', None, line))
    return out


def norm_key(v):
    if isinstance(v, float) and v.is_integer(): return int(v)
    return v


class Model:
    def __init__(self, toks, name):
        self.t, self.p, self.name = toks, 0, name
        self.globals = {}          # root name -> Table / Scalar / OPAQUE (absent = not known: never reported)
        self.findings = []

    # -- token helpers
    def peek(self, k=0): return self.t[min(self.p + k, len(self.t) - 1)]
    def next(self): tok = self.t[self.p]; self.p = min(self.p + 1, len(self.t) - 1); return tok
    def is_(self, kind, value=None, k=0):
        tok = self.peek(k); return tok[0] == kind and (value is None or tok[1] == value)
    def accept(self, kind, value=None):
        if self.is_(kind, value): return self.next()
        return None
    def expect(self, kind, value=None):
        tok = self.next()
        if tok[0] != kind or (value is not None and tok[1] != value): raise SyntaxError('%s:%d: %r expected, %r found' % (self.name, tok[2], value or kind, tok[1]))
        return tok

    # -- values
    def taint(self, v):
        """v is read by code the model does not follow: it may change it in any way"""
        if isinstance(v, Table) and not v.opaque:
            v.opaque = True
            for x in v.d.values(): self.taint(x)

    def index(self, v, key):
        if isinstance(v, Table):
            if v.opaque or key is OPAQUE: return OPAQUE
            return v.d.get(key, NIL)
        return OPAQUE

    # -- expressions: return Table (a constructor), Scalar, NIL or OPAQUE. `read` = the value escapes into unknown code
    def expr(self, limit=0):
        tok = self.peek()
        if tok[0] == 'kw' and tok[1] == 'not' or tok[0] == 'op' and tok[1] in ('-', '#'):
            self.next(); v = self.expr(8); self.taint(v); left = OPAQUE
        else:
            left = self.simple()
        while True:
            tok = self.peek(); op = tok[1] if tok[0] in ('op', 'kw') else None
            if op not in BINOPS or BINOPS[op] <= limit: break
            self.next(); self.taint(left); right = self.expr(BINOPS[op] - (1 if op in ('^', '..') else 0)); self.taint(right); left = OPAQUE
        return left

    def simple(self):
        tok = self.next()
        if tok[0] == 'num': return Scalar('number')
        if tok[0] == 'str': return Scalar('string')
        if tok[0] == 'kw' and tok[1] in ('true', 'false'): return Scalar('boolean')
        if tok[0] == 'kw' and tok[1] == 'nil': return NIL
        if tok[0] == 'op' and tok[1] == '...': return OPAQUE
        if tok[0] == 'kw' and tok[1] == 'function': self.funcbody(); return Scalar('function')
        if tok[0] == 'op' and tok[1] == '{': return self.constructor()
        self.p -= 1
        v, _ = self.prefixexp()
        return v

    def constructor(self):
        t, n = Table(), 0
        while not self.accept('op', '}'):
            if self.is_('op', '['):
                self.next(); k = self.key(); self.expect('op', ']'); self.expect('op', '='); v = self.expr()
                if k is OPAQUE: t.opaque = True; self.taint(v)
                else: t.d[k] = v
            elif self.is_('name') and self.is_('op', '=', 1):
                k = self.next()[1]; self.next(); t.d[k] = self.expr()
            else:
                v = self.expr(); n += 1; t.d[n] = v
            if not (self.accept('op', ',') or self.accept('op', ';')):
                self.expect('op', '}'); break
        for k in [k for k, v in t.d.items() if v is NIL]: del t.d[k]
        return t

    def key(self):
        """a key expression: its constant value (normalised as Lua does) or OPAQUE"""
        tok, nxt = self.peek(), self.peek(1)
        if tok[0] in ('num', 'str') and nxt[0] == 'op' and nxt[1] == ']':
            self.next(); return norm_key(tok[1])
        if tok[0] == 'kw' and tok[1] in ('true', 'false') and nxt[1] == ']':
            self.next(); return tok[1] == 'true'
        if tok[0] == 'op' and tok[1] == '-' and self.peek(1)[0] == 'num' and self.peek(2)[1] == ']':
            self.next(); return norm_key(-self.next()[1])
        self.taint(self.expr()); return OPAQUE

    def args(self):
        if self.accept('op', '('):
            while not self.accept('op', ')'):
                self.taint(self.expr())
                if not self.accept('op', ','): self.expect('op', ')'); break
        elif self.is_('op', '{'):
            self.next(); self.taint(self.constructor())
        else:
            self.expect('str')

    def prefixexp(self):
        """(value, path): path = (root, [keys]) while the expression is a plain path from a global name, else None"""
        tok = self.next()
        if tok[0] == 'name':
            v = self.globals.get(tok[1], OPAQUE); path = (tok[1], [])
        elif tok[0] == 'op' and tok[1] == '(':
            v = self.expr(); self.expect('op', ')'); self.taint(v); v, path = OPAQUE, None
        else:
            raise SyntaxError('%s:%d: unexpected %r' % (self.name, tok[2], tok[1]))
        while True:
            if self.is_('op', '['):
                self.next(); k = self.key(); self.expect('op', ']'); v = self.index(v, k); path = path and (path[0], path[1] + [k])
            elif self.is_('op', '.') and self.is_('name', None, 1):
                self.next(); k = self.next()[1]; v = self.index(v, k); path = path and (path[0], path[1] + [k])
            elif self.is_('op', ':'):
                self.next(); self.expect('name'); self.taint(v); self.args(); v, path = OPAQUE, None
            elif self.is_('op', '(') or self.is_('op', '{') or self.is_('str'):
                self.taint(v); self.args(); v, path = OPAQUE, None
            else:
                return v, path

    def funcbody(self):
        self.expect('op', '(')
        while not self.accept('op', ')'): self.next()
        self.block(maybe=True); self.expect('kw', 'end')

    # -- statements
    def block(self, maybe):
        while not (self.is_('eof') or self.is_('kw') and self.peek()[1] in ('end', 'else', 'elseif', 'until')):
            if self.is_('kw', 'return'):
                self.next()
                if not (self.is_('eof') or self.is_('op', ';') or self.is_('kw') and self.peek()[1] in ('end', 'else', 'elseif', 'until')):
                    self.taint(self.expr())
                    while self.accept('op', ','): self.taint(self.expr())
                self.accept('op', ';'); continue
            self.statement(maybe)

    def statement(self, maybe):
        if self.accept('op', ';'): return
        tok = self.peek()
        if tok[0] == 'kw':
            w = tok[1]; self.next()
            if w == 'break': return
            if w == 'do': self.block(True); self.expect('kw', 'end'); return
            if w == 'while': self.taint(self.expr()); self.expect('kw', 'do'); self.block(True); self.expect('kw', 'end'); return
            if w == 'repeat': self.block(True); self.expect('kw', 'until'); self.taint(self.expr()); return
            if w == 'if':
                self.taint(self.expr()); self.expect('kw', 'then'); self.block(True)
                while self.accept('kw', 'elseif'): self.taint(self.expr()); self.expect('kw', 'then'); self.block(True)
                if self.accept('kw', 'else'): self.block(True)
                self.expect('kw', 'end'); return
            if w == 'for':
                self.expect('name')
                if self.accept('op', '='):
                    self.taint(self.expr()); self.expect('op', ','); self.taint(self.expr())
                    if self.accept('op', ','): self.taint(self.expr())
                else:
                    while self.accept('op', ','): self.expect('name')
                    self.expect('kw', 'in'); self.taint(self.expr())
                    while self.accept('op', ','): self.taint(self.expr())
                self.expect('kw', 'do'); self.block(True); self.expect('kw', 'end'); return
            if w == 'function':
                name = self.expect('name')[1]; keys = []
                while self.accept('op', '.') or self.accept('op', ':'): keys.append(self.expect('name')[1])
                self.funcbody(); self.assign((name, keys), Scalar('function'), True, tok[2]); return
            if w == 'local':
                if self.accept('kw', 'function'): self.expect('name'); self.funcbody(); return
                self.expect('name')
                while self.accept('op', ','): self.expect('name')
                if self.accept('op', '='):
                    self.taint(self.expr())
                    while self.accept('op', ','): self.taint(self.expr())
                return
            raise SyntaxError('%s:%d: unexpected %r' % (self.name, tok[2], w))
        # an assignment or a call
        targets = []
        start = self.p
        v, path = self.prefixexp()
        if not (self.is_('op', '=') or self.is_('op', ',')):
            return                                    # a call statement (its arguments are tainted already)
        targets.append((path, tok[2]))
        while self.accept('op', ','):
            _, p2 = self.prefixexp(); targets.append((p2, self.peek()[2]))
        self.expect('op', '=')
        values = [self.expr()]
        while self.accept('op', ','): values.append(self.expr())
        for i, (p, line) in enumerate(targets):
            val = values[i] if i < len(values) else NIL
            if len(targets) > 1 or len(values) > 1: self.taint(val); val = OPAQUE
            if p is None: continue
            self.assign(p, val, maybe, line)

    def assign(self, path, val, maybe, line):
        root, keys = path
        if not keys:
            if maybe:
                self.globals[root] = OPAQUE; self.taint(val)
            else:
                self.globals[root] = val if val is not None else NIL
            return
        cur = self.globals.get(root, OPAQUE)
        shown = root
        for k in keys[:-1]:
            if isinstance(cur, Table) and not cur.opaque and k is not OPAQUE:
                nxt = cur.d.get(k, NIL)
            elif isinstance(cur, Table) or cur is OPAQUE:
                return                                     # opaque from here: nothing known
            else:
                nxt = cur
            if nxt is NIL or isinstance(nxt, Scalar):
                if not maybe:
                    what = 'nil' if nxt is NIL else 'a %s' % nxt.what
                    self.findings.append('%s:%d: %s%s is %s, so %s%s = ... indexes %s: the script stops here (Lua error outside of a protected call)'
                                         % (self.name, line, shown, fmt([k]), what, root, fmt(keys), what))
                return
            cur = nxt; shown += fmt([k])
        last = keys[-1]
        if isinstance(cur, Table) and not cur.opaque and last is not OPAQUE:
            if maybe: cur.d[last] = OPAQUE; self.taint(val)
            elif val is NIL: cur.d.pop(last, None)
            else: cur.d[last] = val
        elif isinstance(cur, Table) and last is OPAQUE:
            cur.opaque = True; self.taint(val)
        else:
            self.taint(val)

    def run(self):
        self.block(False)
        if not self.is_('eof'): raise SyntaxError('%s:%d: %r unexpected' % (self.name, self.peek()[2], self.peek()[1]))
        return self.findings


def fmt(keys):
    return ''.join('[%s]' % ('"%s"' % k if isinstance(k, str) else '?' if k is OPAQUE else k) for k in keys)


def check_text(text, name):
    """(findings, parse_error or None)"""
    try:
        return Model(tokens(text), name).run(), None
    except (SyntaxError, IndexError, RecursionError) as e:
        return [], str(e)


def files(args):
    for a in args:
        if os.path.isdir(a):
            for d, _, fs in os.walk(a):
                for f in sorted(fs):
                    if f.lower().endswith('.lua'): yield os.path.join(d, f)
        elif os.path.isfile(a):
            yield a


PLANTS = {
    'b209_commented_entry': ('T = {}\nT[352] =\n{\n\t["Bullet"] =\n\t{\n\t\t--[[[1] =\n\t\t{\n\t\t\t["FireEfx"] = 5,\n\t\t},]]\n\t\t[2] =\n\t\t{\n\t\t\t["FireEfx"] = 501,\n\t\t},\n\t},\n}\n'
                             'T[352]["Bullet"][2]["FireEfx"] = 790\nT[352]["Bullet"][1]["FireEfx"] = 790   -- the B20.9 line\n', 1),
    'line_comment_entry': ('T = { a = { -- [1] = {x = 1},\n [2] = {x = 2} } }\nT.a[1].x = 3\n', 1),
    'index_a_number': ('T = { a = 5 }\nT.a.b = 1\n', 1),
    'removed_before': ('T = { a = { b = {} } }\nT.a.b = nil\nT.a.b.c = 1\n', 1),
    'float_key_same': ('T = { [1] = { x = 1 } }\nT[1.0].x = 2\n', 0),
    'made_by_code_ok': ('T = {}\nif X then T[1] = {} end\nT[1].x = 2\nfunction f(t) t[2] = {} end\nf(T)\nT[2].y = 1\n', 0),
    'nested_old_comment': ('T = { [1] = {} }\n--[[ if x then\n--[[ y = 1\nend]]\nT[1].a.b = 1\nend]]\nT[2].c = 1\n', 1),
    'block_string_ok':('T = { [1] = { s = [[ -- not a comment ]], q = [=[ --[[ ]=] } }\nT[1].s2 = 1\nU = { "--", { } }\nU[2].x = 1\n', 0),
}


def plant():
    missed = []
    for n, (text, want) in PLANTS.items():
        got, err = check_text(text, n)
        ok = err is None and len(got) == want
        print('plant %-22s %s%s' % (n, 'CAUGHT' if want and ok else 'ok (clean)' if ok else 'MISSED', (' (%s)' % (err or '; '.join(got))) if not ok else ''))
        if not ok: missed.append(n)
    return missed


def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    if '--plant' in sys.argv:
        missed = plant()
        if missed: print('LUA INDEX CHECK: plants MISSED: ' + ', '.join(missed)); return 2
    if not a and '--plant' not in sys.argv: print(__doc__); return 2
    bad, unparsed, n = [], [], 0
    for p in files(a):
        n += 1
        text = open(p, 'rb').read().decode('latin-1')
        f, err = check_text(text, p)
        bad += f
        if err: unparsed.append(err)
    for x in bad: print('FAIL ' + x)
    for x in unparsed: print('note: not read (no finding possible there): ' + x)
    if a: print('LUA INDEX CHECK %s: %d files, %d findings, %d not read' % ('FAIL' if bad else 'PASS', n, len(bad), len(unparsed)))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
