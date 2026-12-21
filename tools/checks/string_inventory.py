"""Inventory source declarations and possible string crossings in own/."""
import ctypes
if hasattr(ctypes, "windll"):
    ctypes.windll.kernel32.SetErrorMode(3)
import collections
import re
from pathlib import Path

root = Path(__file__).resolve().parents[2]
out = root / "out/st1"
out.mkdir(parents=True, exist_ok=True)
names = {}
for line in (root / "src/game/exe/exe.tsv").read_text(encoding="utf8").splitlines():
    fields = line.split("\t")
    if fields[0] == "fn":
        names[fields[2]] = "%08X" % int(fields[1], 16)

patterns = {
    "game": r"\b(?:String|OwnedString|NativeString\w*|TextShell)\b|BSP_NativeString",
    "CRT": r"(?:SboString|SBOString|StdString|BasicString|basic_string|SmallString|MsvcString|STL_String|StringSso)",
    "wide": r"(?:WideString|WString|wstring|wchar_t|char16_t|WCHAR|LPWSTR|LPCWSTR|\bu16\s*\*)",
    "char": r"\bchar\s*(?:\*|\w+\s*\[)|\b(?:LPCSTR|LPSTR)\b",
    "hash": r"(?:name\w*hash|hash\w*name|string\w*hash|hash\w*string|hashed\w*key)",
}
patterns = {k: re.compile(v, 0 if k in ("game", "char") else re.I) for k, v in patterns.items()}
edges = dict(translated=r"\b(?:call\w*|invoke)\s*\(|\bx32::call", save=r"save|serializ|archive|stream",
             Lua=r"lua|script", renderer=r"render|texture|shader|d3d", file=r"file|path|fopen|directory")
rows = collections.defaultdict(set)
counts = collections.Counter()
direct = collections.defaultdict(set)
# Match the definitions used by the row table. Keep file evidence separate.
entry = re.compile(r'\{\s*(?:EXE_ROW\((?:[\w:]*fn::)([\w:]+)\)|(0x[\da-fA-F]+))\s*,\s*"[^"]*",\s*"([^"]+)",\s*GAME_\w+\((?:&)?([\w:]+)')
definition = re.compile(r"(?m)^[^{};\n]*?\b(\w+)\s*\([^{};]*?\)\s*(?:const\s*)?\{")
evidence = []
def crossings(text):
    return " ".join(k for k, v in edges.items() if re.search(v, text, re.I))


def declarations(source):
    # Skip method bodies but retain adjacent fields and brace initializers.
    stack = []
    start = 0
    for token in re.finditer(r"[{};]", source):
        mark = token[0]
        head = source[start:token.start()].strip()
        start = token.end()
        if mark == "{":
            record = re.search(r"\b(?:struct|class|union)\s+(\w+)[^()]*$", head)
            if stack and stack[-1] and not record and "(" not in head and head:
                yield from members(head)
            stack.append(record[1] if record else None)
        elif mark == "}":
            if stack:
                stack.pop()
        elif stack and stack[-1] and "(" not in head and head:
            yield from members(head)


def members(head):
    if re.match(r"(?:static|using|friend|typedef|enum|template)\b", head):
        return
    # A declaration such as String key, value contributes two fields.
    if "<" not in head and "," in head:
        first, *rest = head.split(",")
        if not first.strip(): return
        yield first
        typ = first.rsplit(None, 1)[0]
        for name in rest:
            yield typ + " " + name.strip()
    else:
        yield head


base = root / "src/x64/clean/own"
with (out / "inventory.tsv").open("w", encoding="utf8") as f:
    print("type", "source", "rows in unit", "field candidates", "possible crossings", sep="\t", file=f)
    for p in sorted(base.rglob("*")):
        if p.suffix not in (".h", ".cpp", ".c", ".inl", ".inc", ".hpp", ".cc"):
            continue
        path = p.relative_to(base).as_posix()
        s = re.sub(r"//[^\n]*|/\*.*?\*/", "", p.read_text(encoding="utf8", errors="replace"), flags=re.S)
        ids = set()
        for a, b in re.findall(r'\{\s*(?:EXE_ROW\((?:[\w:]*fn::)([\w:]+)\)|(0x[\da-fA-F]+))\s*,\s*"', s):
            if b or a in names:
                ids.add("%08X" % int(b, 16) if b else names[a])
        targets = collections.defaultdict(list)
        for symbol, address, label, fn in entry.findall(s):
            va = "%08X" % int(address, 16) if address else names.get(symbol)
            if va:
                targets[fn.split("::")[-1]].append((va, label, symbol))
        if targets:
            for match in definition.finditer(s):
                fn = match[1]
                if fn not in targets:
                    continue
                depth = 1
                end = match.end()
                while depth and end < len(s):
                    depth += (s[end] == "{") - (s[end] == "}")
                    end += 1
                body = s[match.start():end]
                for va, label, symbol in targets[fn]:
                    for kind, pat in patterns.items():
                        if pat.search(body + " " + symbol + " " + label):
                            direct[kind].add(va)
                            evidence.append((kind, va, path, label, crossings(body)))
        fields = list(declarations(s))
        for kind, pat in patterns.items():
            if not pat.search(s):
                continue
            hits = [re.sub(r"\s+", " ", x) for x in fields if pat.search(x)]
            rows[kind].update(ids)
            counts[kind] += len(hits)
            flags = crossings(path + "\n" + s)
            print(kind, path, " ".join(sorted(ids)), " | ".join(hits), flags, sep="\t", file=f)
for kind in patterns:
    print(kind, len(direct[kind]), len(rows[kind]), counts[kind])
with (out / "row_inventory.tsv").open("w", encoding="utf8") as f:
    print("type", "row", "source", "name", "possible crossings in function", sep="\t", file=f)
    for row in sorted(set(evidence)):
        print(*row, sep="\t", file=f)
