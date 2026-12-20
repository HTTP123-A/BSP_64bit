"""Offline port risk inventory. Run from any directory with Python and Capstone."""
import csv
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MOD = ROOT / "hybrid/modules"
sys.path.insert(0, str(MOD / "render_rest/tools"))
import fxdis
from capstone import CS_AC_WRITE
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

OUT = ROOT / "analysis/risk"
ADDRESS = re.compile(r"(?<![A-Za-z0-9])(?:0x)?([0-9a-f]{6,8})(?![A-Za-z0-9])", re.I)
WEIGHTS = dict(allocator=5, indexed_write=4, indirect_call=3, exception=4,
               abi=3, float_precision=2, buffer=3, shared_state=3, prior_failure=5)


def rows(path):
    with path.open(encoding="utf-8-sig", errors="replace") as stream:
        yield from csv.DictReader(stream, delimiter="\t")


def write_plans():
    """Use registered lift VAs where a runner accepts an address selector."""
    plans = ["# Offline regression plans", "",
             "Run from MOD in PowerShell. Commands assume the module reference DLL has been built.",
             "", "```powershell",
             "$env:BSP_VANILLA_EXE = (Resolve-Path hybrid/modules/net_lift/ref/bsp.exe).Path",
             "```", ""]
    inventory = list(rows(OUT / "risk.tsv"))
    for tier, samples in [("Xanh", 50), ("Vang", 200)]:
        plans.extend([f"## {tier}", ""])
        mutation = " --mutate" if tier == "Vang" else ""
        for module in sorted({m for r in inventory for m in r["module"].split(",")}):
            targets = {r["va"] for r in inventory if r["class"] == tier and module in r["module"].split(",")}
            if not targets:
                continue
            folder = MOD / ("audio_port" if module == "audio" else module)
            plans.extend([f"### {module} ({len(targets)} addresses)", ""])
            runners = sorted((folder / "test").glob("run*.py"))
            overrides = {"weapon": "weapon/harness/run_weapon.py",
                         "physics": "physics_port/harness/run_phy.py",
                         "camera_input": "camera_input/lift/harness/run_fx.py",
                         "lua_binding": "lua_binding/test/lb_harness.py"}
            if module in overrides:
                runners = [MOD / overrides[module]]
            if not runners:
                plans.extend(["Runner mapping requires review.", ""])
                continue
            runner = runners[0]
            source = runner.read_text(encoding="utf-8-sig")
            base = f"tools/python312/python.exe {runner.relative_to(ROOT).as_posix()}"
            commands = []
            if ('add_argument("--fn"' in source and 'add_argument("--pc"' in source) or module == "rest_lift":
                import json
                for case_set, filename in [("lift", "lift.json"), ("hyb", "lift_hyb.json")]:
                    registry = (folder / "lift" if module == "camera_input" else folder) / "out" / filename
                    if module == "rest_lift" and case_set == "hyb":
                        continue
                    if not registry.exists():
                        continue
                    available = {f"{int(k, 16):08X}" for k in json.loads(registry.read_text(encoding="utf-8-sig"))}
                    selected = sorted(targets & available)
                    for i in range(0, len(selected), 40):
                        selector = ",".join("0x" + v for v in selected[i:i+40])
                        image = "hybrid/out/game/bsp_hybrid.exe" if case_set == "hyb" else "hybrid/modules/net_lift/ref/bsp.exe"
                        commands.extend([f"$env:BSP_VANILLA_EXE = (Resolve-Path {image}).Path",
                                         f"{base} --set {case_set} --fn {selector} -n {samples} --pc pc24,pc53{mutation}"])
                plans.append("Commands cover addresses registered for each image.")
            elif all(f'add_argument("{opt}"' in source for opt in ["--n", "--fpcw", "--mutate"]):
                plans.append("Module-wide commands exercise all registered cases.")
                commands = ["$env:BSP_VANILLA_EXE = (Resolve-Path hybrid/modules/net_lift/ref/bsp.exe).Path"]
                commands.extend(f"{base} --n {samples} --fpcw {pc}{mutation}" for pc in ["pc24", "pc53"])
            if commands:
                plans.extend(["", "```powershell", *commands, "```", ""])
            else:
                plans.extend(["Runner options or case registration require review.", ""])
    (OUT / "test_plans.md").write_text("\n".join(plans), encoding="utf-8")


def features(body, names):
    found = {}
    calls = 0
    for ins in body.values():
        m, ops = ins.mnemonic, ins.operands
        def mark(key):
            found.setdefault(key, f"{ins.address:08X}")
        if m == "call" and ops:
            if ops[0].type != X86_OP_IMM:
                mark("indirect_call")
            else:
                calls += 1
                target = ops[0].imm
                name = names.get(target, "").lower()
                if target == 0x4f71a0 or re.search(r"malloc|calloc|realloc|operator.new|operator.delete|(?:^|_)free|pool.*(?:alloc|release)|allocat", name):
                    mark("allocator")
                if re.search(r"strcpy|strncpy|sprintf|memcpy|memmove|strcat|strlen", name):
                    mark("buffer")
                if re.search(r"longjmp|lua_error|except_handler|raiseexception", name):
                    mark("exception")
        if m.startswith("ret") and ops or calls >= 4:
            mark("abi")
        if "fs:[0]" in ins.op_str:
            mark("exception")
        if m.startswith(("fcom", "fucom", "ucomis", "comis", "fldcw", "fadd", "fsub", "fmul", "fdiv")):
            mark("float_precision")
        for op in ops:
            if op.type == X86_OP_MEM and op.access & CS_AC_WRITE:
                if op.mem.index:
                    mark("indexed_write")
                if not op.mem.base and op.mem.disp >= 0x400000:
                    mark("shared_state")
        if m.startswith(("lock ", "rep movs")):
            mark("shared_state" if m.startswith("lock") else "buffer")
    return found


def main():
    names = fxdis.names()
    systems = {int(r["address"], 16): r["subsystem"] for r in rows(ROOT / "migrate/names_by_subsystem.tsv")}
    vanilla = fxdis.Pe(MOD / "net_lift/ref/bsp.exe")
    hybrid = fxdis.Pe(ROOT / "hybrid/out/game/bsp_hybrid.exe")
    members = defaultdict(set)
    evidence = defaultdict(dict)
    for path in sorted((ROOT / "native64").glob("PORT_STATUS_*.md")):
        module = path.stem.removeprefix("PORT_STATUS_")
        for line in path.read_text(encoding="utf-8-sig").splitlines():
            for match in ADDRESS.finditer(line):
                va = int(match[1], 16)
                if va in names or (0x401000 <= va < 0xce2000 and re.fullmatch(r"[\s`|]*(?:0x)?[\da-fA-F]{6,8}[\s`|]*", next((c for c in line.split("|") if match[0] in c), ""))):
                    members[va].add(module)
                    if line.startswith("|") and re.search(r"\|\s*(?:FAIL|BAD)\s*\|", line, re.I):
                        evidence[va]["prior_failure"] = path.name
    for path in MOD.rglob("*.tsv"):
        kind = path.name.lower()
        if "verdict" not in kind and kind not in {"ret.tsv", "livein.tsv"}:
            continue
        for row in rows(path):
            site = row.get("va") or row.get("site") or row.get("VA") or ""
            if not re.fullmatch(r"(?:0x)?[\da-fA-F]{6,8}", site):
                continue
            va = int(site, 16)
            missing = row.get("missing", "")
            bad = any(re.search(r"\b(?:BAD|FAIL)\b", str(v), re.I) for v in row.values())
            if bad or (kind == "livein.tsv" and missing not in ("", "OK", "-")):
                evidence[va]["prior_failure"] = str(path.relative_to(ROOT))
                if kind in ("livein.tsv", "ret.tsv"):
                    evidence[va]["abi"] = kind
    audit = ROOT / "agents/codex/eax_ret_1211/RESULT.md"
    for line in audit.read_text(encoding="utf-8-sig").splitlines():
        hit = re.match(r"\|\s*0x([0-9a-f]+)\s*\|.*\|\s*BAD\b", line, re.I)
        if hit:
            evidence[int(hit[1], 16)].update(abi="EAX audit", prior_failure="EAX audit")
    for line in (ROOT / "hybrid/tools/livein_known_bad.txt").read_text().splitlines():
        hit = re.search(r"_([0-9a-f]{6,8})\s*$", line, re.I)
        if hit:
            evidence[int(hit[1], 16)].update(abi="livein_known_bad.txt", prior_failure="livein_known_bad.txt")
    crash_sites = set()
    counts = Counter()
    lookup = {names[v].lower(): v for v in members if v in names}
    for path in [ROOT / "hybrid/out/game/bsp_ultra.log", *(ROOT / "analysis/user_notes").glob("*.md")]:
        with path.open(encoding="utf-8-sig", errors="replace") as f:
            for line in f:
                if path.suffix == ".log" and "CRASH" in line:
                    hit = re.search(r"\bat bsp_hybrid\.exe\+([0-9a-f]+)", line, re.I)
                    if hit:
                        crash_sites.add(hybrid.base + int(hit[1], 16))
                elif "CRASH" in line.upper():
                    for match in ADDRESS.finditer(line):
                        evidence[int(match[1], 16)]["prior_failure"] = path.name
                if "BSPCHECK" in line:
                    for key, value in re.findall(r"(\w+)_calls=(\d+)", line):
                        va = lookup.get(key.lower())
                        if va is None and re.fullmatch(r"(?:0x)?[\da-fA-F]{6,8}", key):
                            va = int(key, 16)
                        if va in members:
                            counts[va] = max(counts[va], int(value))
    OUT.mkdir(parents=True, exist_ok=True)
    tally = defaultdict(Counter)
    total = Counter()
    with (OUT / "risk.tsv").open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f, delimiter="\t")
        writer.writerow("va name module system score class reasons".split())
        for va, modules in sorted(members.items()):
            body, _ = fxdis.walk(vanilla, va)
            flags = features(body, names)
            hybrid_body = body
            if any(hybrid.read(a, i.size) != i.bytes for a, i in body.items()) or not body:
                hybrid_body = fxdis.walk(hybrid, va)[0]
                for key, loc in features(hybrid_body, names).items():
                    flags.setdefault(key, "hybrid@" + loc)
            if crash_sites.intersection(hybrid_body):
                evidence[va]["prior_failure"] = "bsp_ultra.log crash instruction"
            flags.update(evidence[va])
            freq = counts[va]
            score = sum(WEIGHTS[key] for key in flags) + (freq > 0) + (freq >= 1000) + (freq >= 100000)
            tier = "Do" if score >= 10 else "Vang" if score >= 5 else "Xanh"
            reasons = [f"{k}+{WEIGHTS[k]}({v})" for k, v in sorted(flags.items())]
            if freq:
                reasons.append(f"calls={freq}")
            writer.writerow([f"{va:08X}", names.get(va, f"sub_{va:08X}"), ",".join(sorted(modules)),
                             systems.get(va, "unknown"), score, tier, "; ".join(reasons)])
            total[tier] += 1
            for module in modules:
                tally[module][tier] += 1
    summary = ["# Port risk by module", "", "| Module | Do | Vang | Xanh |", "|---|---:|---:|---:|"]
    for module, c in [*sorted(tally.items()), ("Unique VAs", total)]:
        summary.append(f"| {module} | {c['Do']} | {c['Vang']} | {c['Xanh']} |")
    summary += ["", "Module rows include shared memberships. The final row counts each VA once.",
                "Indexed writes are conservatively flagged even when a bounds check may dominate the store. Absolute writes approximate shared state. Four direct call sites trigger the ABI/call feature. Call-frequency thresholds are 1, 1000 and 100000 observed calls. Aggregate counters are excluded.",
                "A zero score means no recognized signals. Coverage depends on symbol resolution, reachable disassembly and address-attributable evidence."]
    (OUT / "risk_summary.md").write_text("\n".join(summary) + "\n", encoding="utf-8")
    write_plans()


if __name__ == "__main__":
    main()
