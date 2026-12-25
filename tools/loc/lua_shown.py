"""lua_shown.py - which texts of the game's Lua reach the screen, traced to the binding that draws them (not guessed by their look).

The bindings that show a text (SINKS: name -> which arguments are texts) are the exe's own: MissionNarrative.. (the line at the top), DisplayScores
and DisplayUnitHP (the counters), Countdown (the timer), SetGuiName (a unit's name). A Lua function that hands one of its parameters to a sink is
a sink itself (luaMissionFailedNew, luaAamSay ..; found to a fixed point, functions of scripts/global for every file, a mission's own for that file).
A field that a sink shows from a table (TABLE_FIELDS: the objectives) counts wherever a table sets it. A variable handed to a sink is
followed to what is assigned to it: a plain name inside its function, a dotted name (Mission.FailMsg) in the whole file.

shown(files) -> [Shown]: file, line, sink, parts. parts = the expression as a list: ('text', bytes as latin-1) and ('value', source); a literal
alone is one 'text' part; "FC " .. n .. " full" is text, value, text = a text put together at run time, which no table can hold as it is.
"""
import re

SINKS = {'MissionNarrative': (0,), 'MissionNarrativeUrgent': (0,), 'MissionNarrativeOverride': (0,), 'MissionNarrativeParty': (1,),
         'MissionNarrativePlayer': (1,), 'Countdown': (0,), 'DisplayUnitHP': (1,), 'SetGuiName': (1,),
         'DisplayScores': tuple(range(2, 12)), 'Scoring_SetConditionMessage': (0, 1, 2), 'Scoring_SetVictoryMessage': (0, 1, 2)}
TABLE_FIELDS = {'Text', 'TextCompleted', 'TextFailed'}                    # objective tables (luaObj_*: MissionNarrative and the objective list)
WRAPPED = 'luaLocText'                                                   # luaLocText(format, ...): the format is a table text, the values are put in by C++
TOK = re.compile(r'--\[(=*)\[.*?\]\1\]|--[^\n]*|\[(=*)\[.*?\]\2\]|"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'|[A-Za-z_]\w*|\d+(?:\.\d+)?(?:[eE][-+]?\d+)?|'
                 r'\.\.\.|\.\.|[=~<>]=|\s+|.', re.S)
OPEN, CLOSE = {'(', '{', '['}, {')', '}', ']'}
BLOCK = {'function', 'do', 'then', 'repeat'}                              # elseif's 'then' is taken back below


class Tok:
    __slots__ = ('t', 'line', 'kind')

    def __init__(self, t, line, kind):
        self.t, self.line, self.kind = t, line, kind


class Shown:
    __slots__ = ('file', 'line', 'sink', 'parts')

    def __init__(self, file, line, sink, parts):
        self.file, self.line, self.sink, self.parts = file, line, sink, parts

    @property
    def literal(self):
        """the text when the expression is one literal, else None"""
        return self.parts[0][1] if len(self.parts) == 1 and self.parts[0][0] == 'text' else None

    @property
    def template(self):
        """the expression with its values as %1 %2 .."""
        out, n = '', 0
        for kind, v in self.parts:
            if kind == 'text':
                out += v
            else:
                n += 1
                out += '%%%d' % n
        return out


ESC = {'n': '\n', 't': '\t', 'r': '\r', '"': '"', "'": "'", '\\': '\\', '\n': '\n', 'a': '\a', 'b': '\b', 'f': '\f', 'v': '\v'}


def unquote(t):
    if t[0] == '[':
        body = t[t.index('[', 1) + 1:]
        body = body[:body.rindex(']', 0, len(body) - 1)]
        return body[1:] if body.startswith('\n') else body
    return re.sub(r'\\(\d{1,3}|.)', lambda m: chr(int(m.group(1)) & 255) if m.group(1).isdigit() else ESC.get(m.group(1), m.group(1)), t[1:-1], flags=re.S)


def tokens(text):
    out, line = [], 1
    for m in TOK.finditer(text):
        t = m.group(0)
        c = t[0]
        if not (c.isspace() or t.startswith('--')):
            long_string = c == '[' and len(t) > 1
            out.append(Tok(t, line, 'str' if c in '"\'' or long_string else 'name' if c.isalpha() or c == '_' else 'op'))
        line += t.count('\n')
    return out


class File:
    """one Lua file: tokens, functions (name, parameters, token range), assignments"""

    def __init__(self, rel, text):
        self.rel, self.toks = rel, tokens(text)
        self.match = {}
        stack = []
        for i, k in enumerate(self.toks):
            if k.kind != 'op':
                continue
            if k.t in OPEN:
                stack.append(i)
            elif k.t in CLOSE and stack:
                self.match[stack.pop()] = i
        self.functions, self.calls, self.fields, self.assigned = [], [], [], {}
        self._functions()
        self._scan()

    def path_back(self, i):
        """(start, dotted name) of the name that ends at token i (a.b.c or a:b)"""
        s = i
        while s >= 2 and self.toks[s - 1].t in ('.', ':') and self.toks[s - 2].kind == 'name':
            s -= 2
        return s, ''.join(k.t for k in self.toks[s:i + 1])

    def _functions(self):
        stack, T = [], self.toks
        for i, k in enumerate(T):
            if k.kind != 'name':
                continue
            if k.t in ('function', 'do', 'then', 'repeat', 'elseif', 'end', 'until'):
                if k.t == 'elseif':                                       # closes the 'then' block before it; its own 'then' opens the next
                    if stack:
                        stack.pop()
                elif k.t in ('end', 'until'):
                    if stack:
                        f = stack.pop()
                        if f is not None:
                            f['end'] = i
                elif k.t == 'function':
                    j, name = i + 1, ''
                    while j < len(T) and T[j].t != '(':
                        name += T[j].t
                        j += 1
                    if not name and i >= 2 and T[i - 1].t == '=' and T[i - 2].kind == 'name':
                        name = self.path_back(i - 2)[1]                    # f = function(..)
                    end = self.match.get(j, j)
                    f = {'name': name, 'params': [x.t for x in T[j + 1:end] if x.kind == 'name'], 'start': i, 'end': len(T)}
                    self.functions.append(f)
                    stack.append(f)
                else:
                    stack.append(None)

    def function_at(self, i):
        best = None
        for f in self.functions:
            if f['start'] < i < f['end'] and (best is None or f['start'] > best['start']):
                best = f
        return best

    def split(self, a, b):
        """the token ranges between the commas of [a, b)"""
        out, i, s = [], a, a
        while i < b:
            if self.toks[i].t in OPEN and self.toks[i].kind == 'op' and i in self.match:
                i = self.match[i]
            elif self.toks[i].t in (',', ';') and self.toks[i].kind == 'op':
                out.append((s, i))
                s = i + 1
            i += 1
        if s < b:
            out.append((s, b))
        return out

    def value_end(self, i):
        """the end of the expression that starts at i (an assignment's right side: until the statement ends)"""
        T, start = self.toks, i
        while i < len(T):
            k = T[i]
            if k.kind == 'op' and k.t in OPEN and i in self.match:
                i = self.match[i] + 1
            elif k.kind == 'op' and k.t in CLOSE | {',', ';'}:
                return i
            else:
                i += 1
            if i < len(T) and i > start:                                  # two operands without an operator between them: the next statement
                p, n = T[i - 1], T[i]
                ends = p.kind == 'str' or p.t in CLOSE or p.t[0].isdigit() or (p.kind == 'name' and p.t not in ('and', 'or', 'not'))
                starts = (n.kind == 'name' and n.t not in ('and', 'or'))
                if ends and starts:
                    return i
        return i

    def _scan(self):
        T = self.toks
        for i, k in enumerate(T):
            if k.kind == 'name' and i + 1 < len(T) and T[i + 1].t == '(' and i + 1 in self.match:
                s, name = self.path_back(i)
                if s and T[s - 1].t == 'function':
                    continue
                self.calls.append((i, name, self.split(i + 2, self.match[i + 1])))
            elif k.t == '=' and k.kind == 'op' and i:
                p = T[i - 1]
                if p.t == ']' and i >= 3 and T[i - 2].kind == 'str' and T[i - 3].t == '[':
                    name = unquote(T[i - 2].t)
                    self.fields.append((i, name, (i + 1, self.value_end(i + 1))))
                elif p.kind == 'name':
                    s, name = self.path_back(i - 1)
                    self.assigned.setdefault(name, []).append((i, (i + 1, self.value_end(i + 1))))
                    if '.' not in name:
                        self.fields.append((i, name, (i + 1, self.value_end(i + 1))))

    def parts(self, a, b):
        """the expression [a, b) as text / value parts, or None when it is no concatenation of values"""
        T, out, i, value = self.toks, [], a, []

        def flush():
            if value:
                out.append(('value', ' '.join(value)))
                value.clear()
        while a < b and T[a].t == '(' and self.match.get(a) == b - 1:
            a, b = a + 1, b - 1
            i = a
        while i < b:
            k = T[i]
            if k.kind == 'str' and not value and (i + 1 >= b or T[i + 1].t == '..'):
                out.append(('text', unquote(k.t)))
                i += 1
            elif k.t == '..' and k.kind == 'op':
                flush()
                i += 1
            elif k.kind == 'op' and k.t in OPEN and i in self.match:
                value.append(''.join(x.t for x in T[i:self.match[i] + 1]))
                i = self.match[i] + 1
            else:
                value.append(k.t)
                i += 1
        flush()
        joined = []                                                       # neighbouring literals: "a" .. "b" is one text
        for p in out:
            if joined and p[0] == 'text' == joined[-1][0]:
                joined[-1] = ('text', joined[-1][1] + p[1])
            else:
                joined.append(p)
        return joined


def wrappers(files, known):
    """{function: argument numbers} of the functions of `files` that hand a parameter to a sink (known + new, to a fixed point): straight, or by
    way of a variable (luaInitMissionEnd puts endText into Mission.MissionEndParams.Text, another function shows that)"""
    found = {}
    stored = {}                                                           # dotted name -> [(function, right side)] over all files
    for f in files:
        for name, at in f.assigned.items():
            if '.' in name:
                stored.setdefault(name, []).extend((f.function_at(i), f.parts(*rng)) for i, rng in at)

    def param(fn, v):
        if fn and fn['name'] and fn['name'] not in known and v in fn['params']:
            found[fn['name']] = tuple(sorted(set(found.get(fn['name'], ())) | {fn['params'].index(v)}))

    while True:
        sinks = dict(known)
        sinks.update(found)
        before = dict(found)
        for f in files:
            for i, name, args in f.calls:
                if name not in sinks:
                    continue
                fn = f.function_at(i)
                for n in sinks[name]:
                    if n >= len(args):
                        continue
                    for kind, v in f.parts(*args[n]):
                        if kind != 'value':
                            continue
                        param(fn, v)
                        for g, parts in stored.get(v.replace(' ', ''), ()):
                            for kind2, w in parts:
                                if kind2 == 'value':
                                    param(g, w)
        if found == before:
            return found


def alternatives(f, a, b):
    """`c and "x" or "y"`: every operand of and / or is a value the expression can have"""
    out, s, i = [], a, a
    T = f.toks
    while i < b:
        if T[i].kind == 'op' and T[i].t in OPEN and i in f.match:
            i = f.match[i]
        elif T[i].kind == 'name' and T[i].t in ('and', 'or'):
            out.append((s, i))
            s = i + 1
        i += 1
    out.append((s, b))
    return out if len(out) > 1 else [(a, b)]


def shown_of(f, sinks):
    """[Shown] of one file"""
    out, seen = [], set()

    def follow(a, b, sink, at, depth=0):
        if a >= b or (a, b) in seen:
            return
        T = f.toks
        while T[a].t == '(' and f.match.get(a) == b - 1:                  # (target and "ACQUIRING" or "SEARCH")
            a, b = a + 1, b - 1
        if a >= b:
            return
        if T[a].t == WRAPPED and a + 1 in f.match:                        # luaLocText("format", value ...): the format is a text of the table,
            args = f.split(a + 2, f.match[a + 1])
            seen.add((a, b))
            if args:
                p = f.parts(*args[0])
                out.append(Shown(f.rel, T[a].line, WRAPPED, p))
                for x, y in args[1:]:                                     # and a value is looked up by itself (status = "NO MISSILES")
                    follow(x, y, WRAPPED, at, depth + 1)
            return
        alts = alternatives(f, a, b)
        if len(alts) > 1:
            for x, y in alts:
                if any(k.kind == 'str' for k in T[x:y]) and not any(k.t in ('==', '~=', '<', '>', '<=', '>=') for k in T[x:y]):
                    follow(x, y, sink, at, depth)
            return
        parts = f.parts(a, b)
        if any(k == 'text' for k, v in parts):
            seen.add((a, b))
            out.append(Shown(f.rel, T[a].line, sink, parts))
        elif depth < 3 and len(parts) == 1 and re.fullmatch(r'[A-Za-z_][\w. ]*', parts[0][1]):
            name = parts[0][1].replace(' ', '')
            fn = f.function_at(at)
            for i, rng in f.assigned.get(name, []):
                if '.' in name or (fn is not None and fn['start'] < i < fn['end']) or (fn is None):
                    follow(rng[0], rng[1], sink, i, depth + 1)
        elif depth < 3 and T[a].t == '{' and f.match.get(a) == b - 1:      # a list of texts
            for x, y in f.split(a + 1, b - 1):
                follow(x, y, sink, at, depth + 1)

    for i, name, args in f.calls:
        for n in sinks.get(name, ()):
            if n < len(args):
                follow(args[n][0], args[n][1], name, i)
    for i, name, rng in f.fields:
        if name in TABLE_FIELDS:
            follow(rng[0], rng[1], '["%s"]' % name, i)
    return out


def shown(texts):
    """[Shown] of {relative path: Lua text}"""
    files = [File(rel, text) for rel, text in sorted(texts.items())]
    common = dict(SINKS)
    common.update(wrappers([f for f in files if f.rel.startswith('scripts/global/')], SINKS))
    out = []
    for f in files:
        sinks = common if f.rel.startswith('scripts/global/') else dict(common, **wrappers([f], common))
        out += shown_of(f, sinks)
    return out
