"""lua_tree.py - a Lua 5.1 parser for the checks of the mission scripts (mission_faults.py). parse(text) -> list of statements.
Every node is a tuple (kind, line, ...):
  statements   ('local', l, [names], [exprs]) ('set', l, [targets], [exprs]) ('call', l, callexpr) ('do', l, block) ('while', l, cond, block)
               ('repeat', l, block, cond) ('if', l, [(cond, block)], else block or None) ('for', l, name, [exprs], block) ('forin', l, [names], [exprs], block)
               ('function', l, name expr, function expr) ('localfunction', l, name, function expr) ('return', l, [exprs]) ('break', l)
  expressions  ('nil'|'true'|'false'|'...', l) ('num', l, text) ('str', l, value) ('name', l, name) ('index', l, object, key) ('invoke', l, fn, [args], method or None)
               ('fn', l, [params], is vararg, block, last line) ('bin', l, op, a, b) ('un', l, op, a) ('table', l, [(key or None, value)]) ('paren', l, e)"""
import re

TOKEN = re.compile(r'''(?P<ws>\s+)|(?P<comment>--(?!\[=*\[)[^\n]*)|(?P<long>(?:--)?\[(?P<eq>=*)\[.*?\](?P=eq)\])|(?P<name>[A-Za-z_]\w*)
|(?P<num>0[xX][0-9a-fA-F]+|(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)|(?P<str>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')|(?P<op>\.\.\.|\.\.|==|~=|<=|>=|[-+*/%^\#<>=(){}\[\];:,.])''', re.S | re.X)
WORDS = set('and break do else elseif end false for function if in local nil not or repeat return then true until while'.split())
LEVEL = {'or': (1, 1), 'and': (2, 2), '<': (3, 3), '>': (3, 3), '<=': (3, 3), '>=': (3, 3), '~=': (3, 3), '==': (3, 3), '..': (5, 4), '+': (6, 6), '-': (6, 6), '*': (7, 7), '/': (7, 7), '%': (7, 7), '^': (10, 9)}


class Bad(Exception): pass


def tokens(t):
    out, at, line = [], 0, 1
    while at < len(t):
        m = TOKEN.match(t, at)
        if not m: raise Bad('line %d: %r' % (line, t[at:at + 20]))
        k, v = m.lastgroup, m[0]
        if m['long'] is not None and not m['eq']:                      # [[ ]]: the game's Lua counts pairs inside (LUA_COMPAT_LSTR 2)
            deep, e = 0, at
            for q in re.compile(r'\[\[|\]\]').finditer(t, at):
                deep += 1 if q[0] == '[[' else -1; e = q.end()
                if not deep: break
            v = t[at:e]
        else: e = m.end()
        if m['long'] is not None: k = 'comment' if v.startswith('--') else 'str'
        elif m['ws'] is None and k == 'eq': k = 'str'
        if k == 'name' and v in WORDS: k = v
        elif k == 'op': k = v
        if k == 'str': v = re.sub(r'\\(.)', lambda q: {'n': '\n', 't': '\t', '\n': '\n'}.get(q[1], q[1]), v[1:-1], flags=re.S) if m['long'] is None else v[2 + len(m['eq']):-2 - len(m['eq'])]
        if k not in ('ws', 'comment'): out.append((k, v, line))
        line += t.count('\n', at, e); at = e
    out.append(('eof', '', line)); return out


class Parser:
    def __init__(self, text): self.t = tokens(text); self.i = 0
    def kind(self): return self.t[self.i][0]
    def line(self): return self.t[self.i][2]
    def take(self, k=None):
        c = self.t[self.i]
        if k and c[0] != k: raise Bad('line %d: %s expected, found %r' % (c[2], k, c[1]))
        self.i += 1; return c
    def maybe(self, k):
        if self.kind() == k: self.i += 1; return True
        return False
    def block(self):
        out = []
        while self.kind() not in ('end', 'else', 'elseif', 'until', 'eof'):
            if self.maybe(';'): continue
            s = self.statement(); out.append(s); self.maybe(';')
            if s[0] in ('return', 'break'): break
        return out
    def names(self):
        out = [self.take('name')[1]]
        while self.maybe(','): out.append(self.take('name')[1])
        return out
    def exprs(self):
        out = [self.expr()]
        while self.maybe(','): out.append(self.expr())
        return out
    def statement(self):
        k, _, l = self.t[self.i]
        if k == 'if':
            arms, other = [], None; self.take()
            while True:
                c = self.expr(); self.take('then'); arms.append((c, self.block()))
                if self.maybe('elseif'): continue
                if self.maybe('else'): other = self.block()
                self.take('end'); return ('if', l, arms, other)
        if k == 'while':
            self.take(); c = self.expr(); self.take('do'); b = self.block(); self.take('end'); return ('while', l, c, b)
        if k == 'do': self.take(); b = self.block(); self.take('end'); return ('do', l, b)
        if k == 'repeat': self.take(); b = self.block(); self.take('until'); return ('repeat', l, b, self.expr())
        if k == 'for':
            self.take(); n = self.names()
            if self.maybe('='): e = self.exprs(); self.take('do'); b = self.block(); self.take('end'); return ('for', l, n[0], e, b)
            self.take('in'); e = self.exprs(); self.take('do'); b = self.block(); self.take('end'); return ('forin', l, n, e, b)
        if k == 'function':
            self.take(); n = ('name', l, self.take('name')[1])
            while self.kind() in ('.', ':'): self.take(); n = ('index', l, n, ('str', l, self.take('name')[1]))
            return ('function', l, n, self.body(l))
        if k == 'local':
            self.take()
            if self.maybe('function'): n = self.take('name')[1]; return ('localfunction', l, n, self.body(l))
            n = self.names(); return ('local', l, n, self.exprs() if self.maybe('=') else [])
        if k == 'return':
            self.take(); return ('return', l, [] if self.kind() in ('end', 'else', 'elseif', 'until', 'eof', ';') else self.exprs())
        if k == 'break': self.take(); return ('break', l)
        e = self.suffixed()
        if self.kind() in ('=', ','):
            left = [e]
            while self.maybe(','): left.append(self.suffixed())
            self.take('='); return ('set', l, left, self.exprs())
        if e[0] != 'invoke': raise Bad('line %d: not a statement' % l)
        return ('call', l, e)
    def body(self, l):
        self.take('('); p, dots = [], False
        while self.kind() != ')':
            if self.maybe('...'): dots = True; break
            p.append(self.take('name')[1])
            if not self.maybe(','): break
        self.take(')'); b = self.block(); last = self.take('end')[2]; return ('fn', l, p, dots, b, last)
    def suffixed(self):
        k, v, l = self.take()
        if k == '(': e = ('paren', l, self.expr()); self.take(')')
        elif k == 'name': e = ('name', l, v)
        else: raise Bad('line %d: unexpected %r' % (l, v))
        while True:
            k, v, l = self.t[self.i]
            if k == '.': self.take(); e = ('index', l, e, ('str', l, self.take('name')[1]))
            elif k == '[': self.take(); q = self.expr(); self.take(']'); e = ('index', l, e, q)
            elif k == ':': self.take(); m = self.take('name')[1]; e = ('invoke', l, e, self.args(), m)
            elif k in ('(', 'str', '{'): e = ('invoke', l, e, self.args(), None)
            else: return e
    def args(self):
        k, v, l = self.t[self.i]
        if k == 'str': self.take(); return [('str', l, v)]
        if k == '{': return [self.table()]
        self.take('('); out = [] if self.kind() == ')' else self.exprs(); self.take(')'); return out
    def table(self):
        l = self.take('{')[2]; out = []
        while self.kind() != '}':
            if self.kind() == '[': self.take(); k = self.expr(); self.take(']'); self.take('='); out.append((k, self.expr()))
            elif self.kind() == 'name' and self.t[self.i + 1][0] == '=': k = ('str', self.line(), self.take()[1]); self.take(); out.append((k, self.expr()))
            else: out.append((None, self.expr()))
            if not (self.maybe(',') or self.maybe(';')): break
        self.take('}'); return ('table', l, out)
    def simple(self):
        k, v, l = self.t[self.i]
        if k in ('nil', 'true', 'false', '...'): self.take(); return (k, l)
        if k in ('num', 'str'): self.take(); return (k, l, v)
        if k == '{': return self.table()
        if k == 'function': self.take(); return self.body(l)
        return self.suffixed()
    def expr(self, low=0):
        k, v, l = self.t[self.i]
        if k in ('not', '-', '#'): self.take(); e = ('un', l, k, self.expr(8))
        else: e = self.simple()
        while self.kind() in LEVEL and LEVEL[self.kind()][0] > low:
            op, _, l = self.take(); e = ('bin', l, op, e, self.expr(LEVEL[op][1]))
        return e


def parse(text):
    if text.startswith('#'): text = '--' + text
    p = Parser(text.replace('\r\n', '\n').replace('\r', '\n')); b = p.block()
    if p.kind() != 'eof': raise Bad('line %d: %r after the end' % (p.line(), p.t[p.i][1]))
    return b


def walk(node):
    """every node (tuple whose first item is a kind) under node, itself first"""
    if isinstance(node, tuple) and node and isinstance(node[0], str) and len(node) > 1 and isinstance(node[1], int): yield node
    if isinstance(node, (tuple, list)):
        for x in node:
            if isinstance(x, (tuple, list)): yield from walk(x)
