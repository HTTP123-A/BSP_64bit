"""Offline Lua 5.1 source checker. No Lua interpreter or third-party modules.
Allow lines: category symbol [path-glob]. Use name/count for arity.
Paths use forward slashes. Report the first occurrence per function and symbol.
Only direct named calls with one fixed signature are checked. Text checks cover
literal group.key references in known English groups and per-file NMT fields.
Warnings are heuristic. Missing actions and incomplete scans fail the check.
"""
import argparse
from collections import defaultdict
from fnmatch import fnmatchcase
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
DEFAULT = Path("D:/BSP_work/b2011/data_B2011/overlay")
LIB = set("""_G _VERSION assert collectgarbage dofile error getfenv getmetatable
ipairs load loadfile loadstring module next pairs pcall print rawequal rawget
rawset require select setfenv setmetatable tonumber tostring type unpack xpcall
coroutine debug io math os package string table newproxy gcinfo arg""".split())
TOKEN = re.compile(r"""\s+|--\[(=*)\[.*?\]\1\]|--[^\n]*|\[(=*)\[.*?\]\2\]|
    "(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|[a-zA-Z_]\w*|
    0[xX][\da-fA-F]+|(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?|
    \.\.\.?|[~=<>]=|.""", re.S | re.X | re.ASCII)
BRACKETS = re.compile(r"\[\[|\]\]")
PREC = {op: n for n, ops in enumerate(
    ["", "or", "and", "< > <= >= ~= ==", "..", "+ -", "* / %", "", "^"])
        for op in ops.split()}


def tokens(source):
    line = 1
    source = source.removeprefix("\xef\xbb\xbf")
    pos = 0
    while pos < len(source):
        match = TOKEN.match(source, pos)
        end = match.end()
        # The game's luaconf.h sets LUA_COMPAT_LSTR to 2.
        if match[1] == "" or match[2] == "":
            depth = 0
            for bracket in BRACKETS.finditer(source, pos):
                depth += 1 if bracket[0] == "[[" else -1
                if not depth:
                    end = bracket.end()
                    break
        s = source[pos:end]
        pos = end
        if not s.isspace() and not s.startswith("--"):
            yield s, line
        line += s.count("\n")
    while True:
        yield "", line


class Check:
    def __init__(self, engine=(), texts=(), allow=()):
        self.engine = set(engine)
        self.known = LIB.union(engine)
        self.rows = defaultdict(set)
        self.texts = set(texts)
        self.groups = {s.partition(".")[0] for s in self.texts}
        self.allow = defaultdict(list)
        for rule in allow:
            parts = rule.partition("#")[0].split()
            if parts:
                kind, name, *path = parts
                self.allow[kind, name].append(path[0] if path else "*")
        self.refs = {}
        self.signatures = defaultdict(set)
        self.actions = set()
        self.patched_actions = set()
        self.mission_text = defaultdict(set)
        self.functions = 0

    def note(self, kind, name, line, extra=None):
        self.refs.setdefault((self.path, self.func, kind, name, extra), line)

    def results(self):
        for (path, func, kind, name, arg), line in self.refs.items():
            detail = ""
            if kind == "global" and name in self.known:
                continue
            if kind == "text" and name in self.mission_text[path]:
                continue
            actions = self.patched_actions if path.startswith("keys/") else self.actions
            if kind == "action" and name in actions:
                layer = path.partition("/")[0]
                if not path.lower().endswith("/keyboardsetup.lua") or name in self.rows[layer]:
                    continue
                kind = "missing-row"
            if kind == "arity":
                if name in self.engine:
                    continue
                sizes = self.signatures.get(name, set())
                if len(sizes) != 1 or None in sizes or arg in sizes:
                    continue
                detail = f" expected {next(iter(sizes))}, got {arg}"
            symbol = name.split("@")[0] + "/" + str(arg) if kind == "arity" else name
            if any(fnmatchcase(path, p) for p in self.allow[kind, symbol]):
                continue
            level = "FAIL" if kind in ("action", "missing-row", "parse") else "WARN"
            yield f"{level} {path}:{line} {func} {kind} {name}{detail}"

    def advance(self, expect=None):
        self.steps += 1
        if not self.t or expect and self.t != expect:
            raise ValueError(expect or "token")
        if self.capture is not None:
            self.capture.append(self.t)
        old = self.t
        self.t, self.line = self.ahead
        self.ahead = next(self.stream)
        return old

    def eat(self, s):
        return self.t == s and self.advance()

    def scan(self, path, source):
        self.steps = 0
        self.path, self.func = path, "<chunk>"
        self.locals, self.maybe = set(), set()
        self.capture = None
        self.localsigs = {}
        self.stream = tokens(source)
        self.t, self.line = next(self.stream)
        self.ahead = next(self.stream)
        try:
            self.block()
            if self.t:
                raise ValueError("EOF")
        except (ValueError, RecursionError) as err:
            self.note("parse", f"expected {err}, found {self.t[:30]!r}", self.line)

    def names(self):
        names = [self.advance()]
        while self.eat(","):
            names.append(self.advance())
        return names

    def function(self, name, method=False, signature=None):
        self.advance("(")
        params = [] if self.t == ")" else self.names()
        self.advance(")")
        if signature:
            self.signatures[signature].add(None if "..." in params else len(params))
        saved = self.func, self.locals, self.maybe, self.localsigs
        self.localsigs = {k:v for k,v in self.localsigs.items() if k not in params}
        self.functions += 1
        self.func = name
        self.locals = self.locals.union(params)
        if method:
            self.locals.add("self")
        self.maybe = set()
        self.block()
        self.advance("end")
        self.func, self.locals, self.maybe, self.localsigs = saved

    def arguments(self):
        if not self.eat("("):
            self.expr(9)
            return 1
        args = [] if self.t == ")" else self.values()
        self.advance(")")
        return None if args and args[-1] == "multi" else len(args)

    def values(self):
        values = [self.expr()]
        while self.eat(","):
            values.append(self.expr())
        return values

    def read(self, name, line):
        if name not in self.locals:
            self.note("action" if name.startswith("IC_") else "global", name, line)

    def expr(self, minimum=1, lhs=False, assigned=None):
        line, name, state = self.line, None, "value"
        # A bare test establishes a fact only on the matching short-circuit path.
        negative = self.t == "not" and self.ahead[0] in self.maybe
        tested = self.ahead[0] if negative else None
        start = self.steps
        t = self.advance()
        if t in ("-", "#", "not"):
            self.expr(7)
        elif t == "(":
            self.expr()
            self.advance(")")
        elif t == "{":
            while not self.eat("}"):
                if self.eat("["):
                    key = self.t
                    if (key.startswith("IC_") and self.ahead[0] == "]"
                            and self.path.lower().endswith("/inputs.lua")):
                        self.rows[self.path.partition("/")[0]].add(key)
                    self.expr()
                    self.advance("]")
                    self.advance("=")
                    if assigned == "NMT":
                        self.mission_text[self.path].add("NMT." + key.strip("\'\""))
                elif self.ahead[0] == "=":
                    field = self.advance()
                    if assigned == "NMT":
                        self.mission_text[self.path].add("NMT." + field)
                    self.advance("=")
                self.expr()
                if not (self.eat(",") or self.eat(";")):
                    self.advance("}")
                    break
        elif t == "function":
            state = "function"
            self.function(assigned or f"<anonymous@{line}>", signature=assigned)
        elif t[0] in "\"'[":
            key = t[1:-1]
            if re.fullmatch(r"IC_[A-Z0-9_]+", key):
                self.note("action", key, line)
            elif (key.partition(".")[0] in self.groups and key not in self.texts
                  and re.fullmatch(r"\w+\.\w+", key) and self.t != ".."):
                self.note("text", key, line)
        elif t == "...":
            state = "multi"
        elif t == "nil":
            state = "nil"
        elif t not in ("true", "false") and (t[0].isalpha() or t[0] == "_"):
            name = t
            if lhs and self.t in ("=", ","):
                return name
            self.read(name, line)
            if name in self.maybe:
                state = "nil"
        if name or t == "(":
            while True:
                if self.t in ("[", ".", ":"):
                    if name and state == "nil":
                        self.note("nil", name, line)
                    if name == "NMT" and self.t == ".":
                        self.note("text", "NMT." + self.ahead[0], line)
                    op = self.advance()
                    if op == "[":
                        self.expr()
                        self.advance("]")
                    else:
                        self.advance()
                    state = "lookup"
                    if op == ":":
                        self.arguments()
                        state = "multi"
                elif self.t in ("(", "{") or self.t.startswith(("'", '"', "[[")):
                    count = self.arguments()
                    if name and count is not None:
                        target = self.localsigs.get(name) if name in self.locals else name
                        if target:
                            self.note("arity", target, line, count)
                    state = "multi"
                else:
                    break
                name = None
        if lhs:
            return None
        if self.steps != start + 2:
            tested = None
        while PREC.get(self.t, 0) >= minimum:
            op = self.advance()
            guard = name if op == "and" else tested if op == "or" else None
            guarded = guard in self.maybe
            if guarded:
                self.maybe.remove(guard)
            before = self.steps
            nil_test = self.t == "nil" and op in ("==", "~=")
            # Keep guards live across the rest of an and/or chain.
            right = self.expr(PREC[op] + (op not in ("^", "..", "and", "or")))
            if guarded:
                self.maybe.add(guard)
            state = right if op == "or" else "value"
            nil_test = nil_test and self.steps == before + 1
            tested = name if nil_test and op == "==" else None
            name = name if nil_test and op == "~=" else None
        return state

    def branch(self, safe=(), variables=()):
        saved = self.locals, self.maybe, self.localsigs
        self.locals = self.locals.union(variables)
        self.maybe = self.maybe.difference(safe, variables)
        self.localsigs = self.localsigs.copy()
        exits = self.block()
        after = self.maybe & saved[0]
        self.locals, self.maybe, self.localsigs = saved
        return exits, after

    @staticmethod
    def guards(condition, positive):
        """Facts implied by a true conjunction or a false disjunction."""
        depth = 0
        parts = [[]]
        for token in condition:
            if not depth and token in ("and", "or"):
                if token != ("and" if positive else "or"):
                    return set()
                parts.append([])
                continue
            depth += (token in ("(", "[", "{")) - (token in (")", "]", "}"))
            parts[-1].append(token)
        safe = set()
        for part in parts:
            if positive and (len(part) == 1 or part[1:] == ["~=", "nil"]):
                safe.add(part[0])
            elif not positive:
                if len(part) == 2 and part[0] == "not":
                    safe.add(part[1])
                elif part[1:] == ["==", "nil"]:
                    safe.add(part[0])
        return safe

    def conditional(self):
        outcomes = []
        remaining = self.maybe.copy()
        while True:
            self.maybe = remaining.copy()
            previous = self.capture
            self.capture = []
            probe = (self.path, self.func, "global", self.t, None)
            first = probe not in self.refs
            self.expr()
            condition, self.capture = self.capture, previous
            self.advance("then")
            remaining.difference_update(self.guards(condition, False))
            # An optional callback tested before use may be absent. Keep a
            # standalone flag warning and any unguarded read before or after.
            optional = first and len(condition) == 1 and self.refs.pop(probe, None)
            exits, after = self.branch(self.guards(condition, True))
            if optional and not self.refs.pop(probe, None):
                self.refs[probe] = optional
            if not exits:
                outcomes.append(after)
            if not self.eat("elseif"):
                break
        self.maybe = remaining
        if self.eat("else"):
            exits, after = self.branch()
            if not exits:
                outcomes.append(after)
        else:
            outcomes.append(remaining)
        self.advance("end")
        self.maybe = set().union(*outcomes)

    def block(self):
        while self.t not in ("", "end", "until", "else", "elseif"):
            if self.eat(";"):
                continue
            if self.eat("if"):
                self.conditional()
            elif self.t in ("for", "while", "do", "repeat"):
                loop = self.advance()
                names = []
                if loop == "for":
                    names = self.names()
                    self.advance()
                    self.values()
                elif loop == "while":
                    self.expr()
                if loop in ("for", "while"):
                    self.advance("do")
                _, after = self.branch(variables=names)
                self.maybe.update(after)
                if loop == "repeat":
                    self.advance("until")
                    self.expr()
                else:
                    self.advance("end")
            elif self.t in ("break", "return"):
                if self.advance() == "return" and self.t not in ("", ";", "end", "until", "else", "elseif"):
                    self.values()
                self.eat(";")
                return True
            else:
                local = self.eat("local")
                if self.eat("function"):
                    line = self.line
                    name = self.advance()
                    sig = name
                    if local:
                        self.locals.add(name)
                        sig = self.localsigs[name] = f"{name}@{self.path}:{line}"
                    elif self.t in (".", ":"):
                        self.read(name, line)
                        sig = None
                    elif name not in self.locals:
                        self.known.add(name)
                    while self.t in (".", ":"):
                        name += self.advance() + self.advance()
                    self.function(name, ":" in name, sig)
                    continue
                if local:
                    names = self.names()
                else:
                    names = [self.expr(lhs=True)]
                    while self.eat(","):
                        names.append(self.expr(lhs=True))
                values = []
                if self.eat("="):
                    for target in names:
                        if target and (local or target in self.locals) and self.t == "function":
                            target = self.localsigs[target] = f"{target}@{self.path}:{self.line}"
                        values.append(self.expr(assigned=target))
                        if not self.eat(","):
                            break
                    else:
                        self.values()
                for name, value in zip(names, values + ["value"] * (len(names) - len(values))):
                    if not name:
                        continue
                    if local:
                        self.locals.add(name)
                        if value != "function":
                            self.localsigs.pop(name, None)
                    if name in self.locals:
                        self.maybe.discard(name)
                        if value in ("nil", "lookup"):
                            self.maybe.add(name)
                    else:
                        self.known.add(name)
                        if name.startswith("IC_"):
                            if self.path.startswith("keys/"):
                                self.patched_actions.add(name)
                            else:
                                self.actions.add(name)
        return False


# A script of the data starts no program and loads no library (the Lua sandbox of the game stops it as well: src/game/features/luabridge.cpp, [lua] sandbox).
# 24.12: luaMissionCompleted of the mod's base data had os.execute("sus_prog.exe") on every mission won. No allow line for this one.
NOT_CODE = re.compile(r"""("(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')|--\[(=*)\[.*?\]\2\]|--[^\n]*""", re.S)
PROGRAM = re.compile(r"""\bos\s*(?:\.\s*execute\b|\[\s*["']execute)|\bio\s*(?:\.\s*popen\b|\[\s*["']popen)|\bloadlib\b""")


def programs(path, source):
    code = NOT_CODE.sub(lambda m: m[1] or "\n" * m[0].count("\n"), source)
    return [f"FAIL {path}:{code.count(chr(10), 0, m.start()) + 1} program {' '.join(m[0].split())}: a script starts a program or loads a library"
            for m in PROGRAM.finditer(code)]


def selftest():
    for text, want in (('os.execute("sus_prog.exe")', 1), ('local r = os["execute"]', 1), ("x = io . popen('dir')", 1), ('package.loadlib("a", "b")', 1),
                       ('-- os.execute("a")\nprint("os.time")', 0), ('--[[ io.popen("a")\n]] os.time()', 0), ('print("--") os.execute("a")', 1)):
        if len(programs("p.lua", text)) != want:
            raise SystemExit(f"FAIL programs selftest: {text!r}")
    check = Check(texts=["FE.ok"])
    check.scan("test.lua", """
local function take(a,b) return a end
function probe(t,k)
    local x = t[k]
    print(x.y, Unknown, IC_ABSENT, "FE.missing")
    take(1)
    if not x then return end
    print(x.z)
end
function safe(t,k)
    local x = t[k] or {}
    return x.y
end
""")
    rows = list(check.results())
    for row in rows:
        print(row)
    expected = ["global Unknown", "nil x", "action IC_ABSENT", "text FE.missing", "arity take"]
    if len(rows) != len(expected) or not all(any(s in r for r in rows) for s in expected):
        raise SystemExit("FAIL selftest")
    safe = Check(allow=["global Provided"])
    safe.scan("safe.lua", """
    --[[ nested --[[ Ignored() ]] ]]
    local f = function(x) return x end
    IC_VALID = 1
    NMT = {ok="hello"}
    local x = Provided[1]
    local y = Provided[2]
    if not y or y.dead or not y.ready then return end
    print(y.name)
    if x ~= nil and x.ready and x.name then print(x.name) end
    if y and x then print(x.name) end
    if OptionalHook then OptionalHook(x) end
    if x then print(x.y) end
    if x == nil then return end
    f(x.y)
    print(NMT.ok, IC_VALID)
    """)
    if list(safe.results()):
        raise SystemExit("FAIL guarded selftest")
    unsafe = Check()
    unsafe.scan("unsafe.lua", """
    local x = arg[1]
    if x and x.ready or arg[2] then print(x.name) end
    if OptionalHook then OptionalHook() end
    OptionalHook()
    """)
    if not all(any(issue in row for row in unsafe.results()) for issue in ("nil x", "global OptionalHook")):
        raise SystemExit("FAIL mixed guard selftest")
    menu = Check()
    menu.scan("overlay/Inputs.lua", "IC_X=1 IC_Y=2 Inputs={[IC_X]={}}")
    menu.scan("overlay/keyboardsetup.lua", "Keys={IC_X, IC_Y}")
    findings = list(menu.results())
    if len(findings) != 1 or "missing-row IC_Y" not in findings[0]:
        raise SystemExit("FAIL missing row selftest")
    print("OK selftest")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--overlay", type=Path, default=DEFAULT)
    parser.add_argument("--allow", type=Path, default=Path(__file__).with_suffix(".allow"))
    parser.add_argument("--selftest", action="store_true")
    args = parser.parse_args()
    if args.selftest:
        return selftest()
    base = args.overlay
    bindings = ROOT / "src/x64/clean/own/script/binding_text.inc"
    engine = set(re.findall(r'\{\s*"(\w+)"', bindings.read_text("latin1")))
    texts = set()
    for file in (base / "lockit").glob("englishauthentic.lan*"):
        for group, key in re.findall(rb"(?:^|\r)(\w+) (\w+) ", file.read_bytes()):
            texts.add((group + b"." + key).decode())
    if not engine or not texts:
        raise SystemExit("FAIL missing bindings or English text catalog")
    check = Check(engine, texts, args.allow.read_text(encoding="utf-8-sig").splitlines())
    sys.path.insert(0, str(ROOT / "tools/keys"))
    sys.dont_write_bytecode = True
    import keys_patch
    sys.path.insert(0, str(ROOT / "tools/scale_release_stage"))
    import lua_fix_layer
    tables = {f: keys_patch.read(base / "scripts/datatables" / f) for f in keys_patch.FILES}
    patched = keys_patch.patched(tables)
    files, started = 0, []
    for folder, prefix in [(base, "overlay"), (ROOT / "tools/newmis/lua", "tools/newmis/lua")]:
        for file in sorted(folder.rglob("*.lua")):
            rel = file.relative_to(folder).as_posix()
            source = file.read_bytes().decode("latin1")
            started += programs(prefix + "/" + rel, source)      # the file as it lies there, before any fix
            if prefix == "overlay":
                source = lua_fix_layer.fix(rel, source)
                if rel.lower() == "scripts/datatables/keyboardsetup.lua":
                    # Check the menu that ships. Keep the original Inputs action census.
                    source = keys_patch.drop_disabled_freecam(source)
            check.scan(prefix + "/" + rel, source)
            files += 1
    for file, source in patched.items():
        check.scan("keys/" + file, source)
    rows = started + list(check.results())
    for row in rows:
        print(row)
    failed = sum(r.startswith("FAIL") for r in rows)
    print("FAIL" if failed else "WARN" if rows else "OK",
          f"{files} files + {len(patched)} patched, {check.functions} functions,",
          f"{len(engine)} bindings, {len(texts)} texts, {len(check.actions)} original and",
          f"{len(check.patched_actions)} patched actions,",
          f"{len(rows)-failed} warnings, {failed} failures")
    return int(bool(failed))


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, AssertionError) as error:
        sys.exit(f"FAIL {error}")
