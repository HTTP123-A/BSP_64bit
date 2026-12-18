"""fxdis.py - capstone, doc-only. Recursive-descent listing of one exe function (port_effect_1211).
usage: py fxdis.py [-e exe] VA [VA ...]          -> listing to stdout
       py fxdis.py --scan functions.md out.tsv    -> triage table for every row of functions.md
Function extent = blocks reachable from entry through jcc/jmp (jmp tables decoded); call/ret end nothing.
A jmp whose target is outside [entry-0x10, entry+0x8000) or another known function start = tail call."""
import re, struct, sys
from pathlib import Path
import capstone

VANILLA = str(Path(__file__).resolve().parents[4] / "out/ref/bsp.exe")
_REF = Path(__file__).resolve().parents[4] / "out/ref"
HYBRID = str(_REF / "bsp_hybrid.exe")   # chep tu MOD\hybrid\out/game/bsp_hybrid.exe (10/12 22:19, sha256 5c77efff...)
NAMES = Path(__file__).resolve().parents[4] / "tools/ref/bsp_names.tsv"           # chep tu MOD\migrate/bsp_names.tsv
VANILLA_END = 0x122F000   # het anh bsp.exe vanilla (.rsrc ket thuc 0x122E0C0); section sau do = cave hybrid


class Pe:
    def __init__(self, path):
        self.b = b = Path(path).read_bytes()
        pe = struct.unpack_from("<I", b, 0x3C)[0]
        ns = struct.unpack_from("<H", b, pe + 6)[0]
        opt = struct.unpack_from("<H", b, pe + 20)[0]
        self.base = struct.unpack_from("<I", b, pe + 52)[0]
        self.secs = []
        for i in range(ns):
            o = pe + 24 + opt + 40 * i
            vs, va, rs, ra = struct.unpack_from("<IIII", b, o + 8)
            self.secs.append((va, vs, ra, rs))
        # hyb 11/12: section moi cua bsp_hybrid.exe (code cave, VA >= VANILLA_END). Exe vanilla: rong -> walk khong doi.
        self.cave = [(self.base + va, self.base + va + max(vs, rs)) for va, vs, ra, rs in self.secs
                     if self.base + va >= VANILLA_END]
        if self.cave:   # render_rest 11/12: bsp_hybrid.exe con dat cave o phan dem cuoi .text (0xCE1137..0xCE2000)
            va, vs, ra, rs = self.secs[0]
            if rs > vs:
                self.cave.append((self.base + va + vs, self.base + va + rs))

    def in_cave(self, v):
        return any(lo <= v < hi for lo, hi in self.cave)

    def off(self, v):
        r = v - self.base
        for va, vs, ra, rs in self.secs:
            if va <= r < va + rs:
                return ra + r - va
        return None

    def read(self, v, n):
        o = self.off(v)
        return None if o is None else self.b[o:o + n]

    def u32(self, v):
        d = self.read(v, 4)
        return None if d is None or len(d) < 4 else struct.unpack("<I", d)[0]

    def f32(self, v):
        d = self.read(v, 4)
        return None if d is None or len(d) < 4 else struct.unpack("<f", d)[0]

    def f64(self, v):
        d = self.read(v, 8)
        return None if d is None or len(d) < 8 else struct.unpack("<d", d)[0]


_names = None


def names():
    global _names
    if _names is None:
        _names = {}
        for line in NAMES.read_text(encoding="utf-8", errors="replace").splitlines():
            p = line.split("\t")
            if len(p) >= 2:
                try:
                    _names[int(p[0], 16)] = p[1]
                except ValueError:
                    pass
    return _names


MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
MD.detail = True
TRANS = {"fsin", "fcos", "fsincos", "fptan", "fpatan", "fyl2x", "fyl2xp1", "f2xm1", "fscale", "fprem", "fprem1",
         "frndint", "fxtract"}


def walk(pe, entry, limit=0x8000):
    """returns dict addr->insn (capstone), list of jump tables."""
    nm = names()
    seen = {}
    work = [entry]
    tables = []
    while work:
        a = work.pop()
        while a not in seen:
            code = pe.read(a, 16)
            if code is None:
                break
            ins = next(MD.disasm(code, a), None)
            if ins is None:
                break
            seen[a] = ins
            m = ins.mnemonic
            nxt = a + ins.size
            if m == "int3":
                break
            if m in ("ret", "retn"):
                break
            if m.startswith("j"):
                op = ins.operands[0]
                if op.type == capstone.x86.X86_OP_IMM:
                    t = op.imm
                    inside = entry - 0x10 <= t < entry + limit and (t == entry or t not in nm or t > entry and False)
                    if t in nm and t != entry:
                        inside = False
                    if pe.cave and pe.in_cave(t) and not pe.in_cave(entry):
                        inside = True    # hyb: jmp vao code cave = than ham (cave jmp ve lai ham / ret N rieng)
                    if inside:
                        work.append(t)
                    if m == "jmp":
                        break
                elif m == "jmp" and op.type == capstone.x86.X86_OP_MEM and op.mem.index != 0 and op.mem.scale == 4 \
                        and op.mem.base == 0:
                    tb = op.mem.disp & 0xFFFFFFFF
                    tgts = []
                    k = 0
                    while k < 256:
                        t = pe.u32(tb + 4 * k)
                        if t is None or not (entry <= t < entry + limit):
                            break
                        tgts.append(t)
                        k += 1
                    tables.append((a, tb, tgts))
                    work.extend(tgts)
                    break
                else:
                    if m == "jmp":
                        break
            a = nxt
    return seen, tables


def comment(pe, ins):
    cm = ""
    for t in re.findall(r"0x[0-9a-f]{5,8}", ins.op_str):
        x = int(t, 16)
        nm = names().get(x)
        if nm and (ins.mnemonic == "call" or ins.mnemonic.startswith("j")):
            cm += f"  ; {nm}"
        elif "qword ptr [0x" in ins.op_str and pe.f64(x) is not None:
            cm += f"  ; d={pe.f64(x)!r}"
        elif "dword ptr [0x" in ins.op_str and (ins.mnemonic.startswith("f") or "ss" in ins.mnemonic) \
                and pe.f32(x) is not None:
            cm += f"  ; f={pe.f32(x)!r}"
        elif nm:
            cm += f"  ; {nm}"
    return cm


def listing(pe, entry):
    seen, tables = walk(pe, entry)
    out = []
    addrs = sorted(seen)
    prev = None
    for a in addrs:
        ins = seen[a]
        if prev is not None and a != prev:
            out.append(f"         ; ---- gap {prev:08x}..{a:08x}")
        out.append(f"{a:08x}  {ins.bytes.hex():<20} {ins.mnemonic:<7} {ins.op_str}{comment(pe, ins)}")
        prev = a + ins.size
    for (a, tb, tg) in tables:
        out.append(f"; jumptable at {a:08x} table {tb:08x}: " + " ".join(f"{t:08x}" for t in tg))
    return out, seen, tables


def summarize(pe, pe2, entry):
    seen, tables = walk(pe, entry)
    addrs = sorted(seen)
    lo, hi = addrs[0], max(a + seen[a].size for a in addrs)
    calls, icalls, trans, x87, sse = [], [], set(), 0, 0
    for a in addrs:
        ins = seen[a]
        m = ins.mnemonic
        if m == "call":
            op = ins.operands[0]
            if op.type == capstone.x86.X86_OP_IMM:
                calls.append(op.imm)
            else:
                icalls.append(ins.op_str)
        if m in TRANS:
            trans.add(m)
        if m.startswith("f"):
            x87 += 1
        if "xmm" in ins.op_str:
            sse += 1
    tails = []
    for a in addrs:
        ins = seen[a]
        if ins.mnemonic == "jmp" and ins.operands[0].type == capstone.x86.X86_OP_IMM:
            t = ins.operands[0].imm
            if t not in seen:
                tails.append(t)
    patched = []
    if pe2 is not None:
        for a in addrs:
            ins = seen[a]
            if pe2.read(a, ins.size) != bytes(ins.bytes):
                patched.append(a)
    return dict(lo=lo, hi=hi, n=len(addrs), calls=calls, icalls=icalls, trans=sorted(trans), x87=x87, sse=sse,
                tables=len(tables), tails=tails, patched=patched)


def scan(fn_md, out_tsv):
    pe = Pe(VANILLA)
    pe2 = Pe(HYBRID)
    nm = names()
    rows = []
    for line in Path(fn_md).read_text(encoding="utf-8").splitlines():
        p = [x.strip() for x in line.strip().strip("|").split("|")]
        if len(p) < 6:
            continue
        va = int(p[1], 16)
        s = summarize(pe, pe2, va)
        cn = ",".join(f"{c:x}:{nm.get(c, '?')[:40]}" for c in s["calls"])
        rows.append("\t".join([p[1], p[2], p[4], p[5], str(s["n"]), f"{s['hi'] - s['lo']}", str(len(s["calls"])),
                               str(len(s["icalls"])), str(s["x87"]), str(s["sse"]), "|".join(s["trans"]),
                               str(s["tables"]), ",".join(f"{t:x}" for t in s["tails"]),
                               ",".join(f"{t:x}" for t in s["patched"]), cn, " ; ".join(s["icalls"])]))
    hdr = "va\tname\tself\tincl\tinsns\tspan\tncall\tnicall\tx87\tsse\ttrans\tjtab\ttails\tpatched_in_hybrid\tcalls\ticalls"
    Path(out_tsv).write_text(hdr + "\n" + "\n".join(rows) + "\n", encoding="utf-8")


if __name__ == "__main__":
    a = sys.argv[1:]
    if a and a[0] == "--scan":
        scan(a[1], a[2])
        sys.exit(0)
    exe = VANILLA
    if a and a[0] == "-e":
        exe = a[1]
        a = a[2:]
    pe = Pe(exe)
    for v in a:
        lines, _, _ = listing(pe, int(v, 16))
        print(f"; {int(v,16):08x} {names().get(int(v,16), '')}  ({exe})")
        print("\n".join(lines))
