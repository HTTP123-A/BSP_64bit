# lua_tables.py - a small reader of the game's Lua data tables (VehicleClass[n] = {...}, ArcadeTable[n] = {...}): only what
# airgroup_data.py needs. Not a Lua interpreter: it reads table literals; calls like Platform(a, b) / KMH(x) are kept as text.
import re

class Call(str):
    """a call the reader does not evaluate, e.g. Platform("a", "b") -> its text"""

def _tokens(text):
    pat = re.compile(r'''\s+|--\[\[.*?\]\]|--[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|[A-Za-z_][A-Za-z_0-9.]*|-?\d+(?:\.\d*)?(?:[eE][-+]?\d+)?|[{}\[\]=,;()*/+-]''', re.S)
    pos = 0
    while pos < len(text):
        m = pat.match(text, pos)
        if not m: raise ValueError('lua_tables: cannot read at %d: %r' % (pos, text[pos:pos + 40]))
        tok = m.group(0)
        pos = m.end()
        if tok[0].isspace() or tok.startswith('--'): continue
        yield tok

class _Reader:
    def __init__(self, toks): self.t = list(toks); self.i = 0
    def peek(self, k=0): return self.t[self.i + k] if self.i + k < len(self.t) else None
    def take(self, want=None):
        tok = self.t[self.i]; self.i += 1
        if want is not None and tok != want: raise ValueError('lua_tables: wanted %r, got %r' % (want, tok))
        return tok
    def value(self):
        tok = self.peek()
        if tok == '{': return self.table()
        self.take()
        if tok[0] in '"\'': return tok[1:-1]
        if tok in ('true', 'false'): return tok == 'true'
        if tok == 'nil': return None
        if re.match(r'-?\d', tok):
            v = float(tok) if any(c in tok for c in '.eE') else int(tok)
            return self._arith(v)
        if self.peek() == '(':                                               # a call: keep its text
            depth, parts = 0, [tok]
            while True:
                p = self.take(); parts.append(p)
                depth += p == '('
                depth -= p == ')'
                if depth == 0: break
            return Call(''.join(parts))
        return Call(tok)                                                     # a name (KC_F1, USA ...)
    def _arith(self, v):
        while self.peek() in ('*', '/', '+') and self.peek(1) and re.match(r'-?\d', self.peek(1)):
            op = self.take(); w = float(self.take())
            v = v * w if op == '*' else v / w if op == '/' else v + w
        return v
    def table(self):
        self.take('{')
        out, n = {}, 1
        while self.peek() != '}':
            if self.peek() == '[':
                self.take('['); key = self.value(); self.take(']'); self.take('=')
                out[key] = self.value()
            elif self.peek(1) == '=' and re.match(r'[A-Za-z_]', self.peek()):
                key = self.take(); self.take('=')
                out[key] = self.value()
            else:
                out[n] = self.value(); n += 1
            if self.peek() in (',', ';'): self.take()
        self.take('}')
        return out

def read_tables(text, name):
    """{n: table} of every `NAME[n] = {...}` at the start of a line"""
    out = {}
    for m in re.finditer(r'^%s\[(\d+)\]\s*=\s*(?:--[^\n]*)?\s*\{' % re.escape(name), text, re.M):
        start = text.index('{', m.end() - 1)
        r = _Reader(_tokens(text[start:_end(text, start)]))
        out[int(m.group(1))] = r.table()
    return out

def _end(text, start):
    """index after the brace that closes the one at `start` (strings and comments skipped)"""
    depth, i = 0, start
    pat = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|--\[\[.*?\]\]|--[^\n]*|[{}]', re.S)
    for m in pat.finditer(text, start):
        tok = m.group(0)
        if tok == '{': depth += 1
        elif tok == '}':
            depth -= 1
            if depth == 0: return m.end()
    raise ValueError('lua_tables: unclosed table at %d' % start)

def read_file(path): return open(path, 'rb').read().decode('latin-1')
