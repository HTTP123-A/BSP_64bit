"""Check nested map lifetimes and the order of script and tree reader calls."""
import ctypes
if hasattr(ctypes, "windll"):
    ctypes.windll.kernel32.SetErrorMode(3)

from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "src/game/script"
OWN = ROOT / "src/x64/clean/own"


def functions(text):
    text = re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.S)
    for match in re.finditer(r"^\S[^\n{};]*?\b(\w+)\([^;{}\n]*\)\s*\{", text, re.M):
        level = 1
        for brace in re.finditer("[{}]", text[match.end():]):
            level += 1 if brace[0] == "{" else -1
            if level == 0:
                yield match[1], re.sub(r"\s+", "", text[match.end():match.end()+brace.start()])
                break


def faults(text):
    for name, body in functions(text):
        if name == "mapAt" or ("Mapvalue;" in body and "insertBefore(" in body):
            events = re.findall(r"(?:makeMap|destroyMap)\(&[\w.]+|copyConstruct,[^)]*|insertBefore\(", body)
            if events != ["makeMap(&empty", "copyConstruct,&entry.value,&empty", "insertBefore(",
                          "destroyMap(&entry.value", "destroyMap(&empty"]:
                yield name
        if "weapons(" in body and "call.isUnit(" in body:
            if body.index("weapons(") < body.index("call.isUnit("):
                yield name
        if name == "readTreeCell":
            if ("cpu().cw" not in body or "double(high)" not in body or
                    not re.search(r"firstTree=readInteger.*quarterCount=0", body)):
                yield name


def main():
    files = [*SCRIPT.rglob("*.h"), *(OWN / "script").glob("*.cpp"), OWN / "scene/foliage.cpp"]
    errors = []
    for path in files:
        text = path.read_text(encoding="utf8")
        errors.extend(f"{path.relative_to(ROOT)} {name}" for name in faults(text))
    plants = [
        (SCRIPT / "lua_cpp/script_events.h", "mapAt", "makeMap(&empty, valueCalls);", ""),
        (OWN / "script/orders.cpp", "setFireTargetOf", "void setFireTargetOf(Call& call) {",
         "void setFireTargetOf(Call& call) { weapons(call.object(0));"),
        (OWN / "scene/foliage.cpp", "readTreeCell", "double(high)", "high"),
    ]
    for path, name, old, new in plants:
        source = path.read_text(encoding="utf8")
        if source.count(old) != 1 or name not in faults(source.replace(old, new)):
            errors.append("missed plant " + name)
    if errors:
        raise SystemExit("\n".join(errors))
    print(f"Checked {len(files)} files, caught {len(plants)} plants")


if __name__ == "__main__":
    main()
