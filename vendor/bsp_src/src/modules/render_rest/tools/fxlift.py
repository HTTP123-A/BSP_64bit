"""fxlift.py - dich may x86 (exe goc) -> C++ tren cung mau Env cua port_effect_1211.
usage: py fxlift.py out.h out.json VA [VA ...]
       py fxlift.py --hyb src/rr_lifted_hyb.h out/lift_hyb.json VA ...   (hoac RR_LIFT_EXE=hybrid)
  --hyb: dich tu bsp_hybrid.exe (fxdis.HYBRID): jmp vao code cave + jmp ve = luong noi bo cua ham, call vao cave
  'pushfd/pushal; call X; popal/popfd; mov ...; ret' = callx(X) + cac lenh mov; ham ten lh_<va>, bang
  RR_LIFT_HYB_TABLE trong <out>_tab.h. Khong co --hyb: dau ra giu nguyen tung byte nhu truoc.
Moi ham -> template<int PC, class E> CallRet l_<va>(E& e, u32 ecx, u32 edx, u32 esp)
  esp = dia chi (32-bit) cua o "dia chi tra ve"; doi so o [esp+4]...; ham dung bo nho DUOI esp lam stack rieng.
Khong mo phong: SEH (fs:[0] bo qua), ngoai le C++."""
import json
import os
import re
import sys
from pathlib import Path

if "--hyb" in sys.argv:     # phai dat truoc khi import fxan (fxan.PE chon exe luc import)
    sys.argv.remove("--hyb")
    os.environ["RR_LIFT_EXE"] = "hybrid"
sys.path.insert(0, str(Path(__file__).resolve().parent))
from fxan import *  # noqa: E402,F403
from fxan import callee_writes  # noqa: E402  (L 12/12)
from fxan import Fn, NM, IMM, REG, MEM, R32, R8L, R8H, R16, X87CRT, FTOL, FLOOR, FMOD, CISQRT, CIEXP, \
    callee_nargs, regs_in, clobber_check, frame_need, x87dec, pushal_stub, HYB  # noqa: E402

PFX = "lh_" if HYB else "l_"      # ten ham sinh ra

FL_USE = {"je": "z", "jne": "z", "jb": "c", "jae": "c", "ja": "cz", "jbe": "cz", "jl": "so", "jge": "so", "jle": "soz",
          "jg": "soz", "jp": "p", "jnp": "p", "js": "s", "jns": "s", "jo": "o", "jno": "o"}
COND = {"e": "zf", "ne": "!zf", "b": "cf", "ae": "!cf", "a": "!(cf||zf)", "be": "(cf||zf)", "l": "(sf!=of)",
        "ge": "(sf==of)", "le": "(zf||sf!=of)", "g": "(!zf&&sf==of)", "p": "pf", "np": "!pf", "s": "sf", "ns": "!sf",
        "o": "of", "no": "!of"}
FLDEF_ALL = {"add", "sub", "cmp", "test", "and", "or", "xor", "neg", "imul", "mul", "sbb", "adc", "ucomiss", "comiss",
             "fcomi", "fcompi", "fucomi", "fucompi", "div", "idiv", "call"}
ANYF = set("zcsop")


def flags_used(i):
    m = i.mnemonic
    if m in FL_USE:
        return set(FL_USE[m])
    if m.startswith("set"):
        return set(FL_USE["j" + m[3:]])
    if m.startswith("cmov"):
        return set(FL_USE["j" + m[4:]])
    if m in ("sbb", "adc"):
        return {"c"}
    if m == "lahf":
        return set("szpc")
    return set()


def flags_def(i):
    m = i.mnemonic
    if m == "call" and HYB and i.operands[0].type == IMM and pushal_stub(i.operands[0].imm & 0xFFFFFFFF):
        return set()        # hyb: cave pushfd ... popfd giu nguyen co
    if m in FLDEF_ALL:
        return ANYF
    if m in ("shl", "shr", "sar"):
        return ANYF if i.operands[1].type == IMM else set()
    if m in ("inc", "dec"):
        return set("zsop")
    return set()


def xn(name):
    return f"x{int(name[3:])}"


class Gen:
    def __init__(self, fn):
        self.fn, self.ins, self.out, self.ncalls = fn, fn.ins, [], 0
        self.frame_ebp = any(i.mnemonic == "mov" and i.op_str == "ebp, esp" for i in self.ins.values())
        self.live = self.flag_live()

    def succ(self, a):
        i = self.ins[a]
        m = i.mnemonic
        if m in ("ret", "retn", "int3"):
            return []
        if m == "jmp":
            op = i.operands[0]
            if a in self.fn.tables:
                return [x for x in self.fn.tables[a] if x in self.ins]
            return [op.imm] if op.type == IMM and op.imm in self.ins else []
        s = [a + i.size] if a + i.size in self.ins else []
        if m.startswith("j"):
            s.append(i.operands[0].imm)
        return s

    def flag_live(self):
        live = {a: frozenset() for a in self.ins}
        order = sorted(self.ins, reverse=True)
        ch = True
        while ch:
            ch = False
            for a in order:
                lo = set()
                for s in self.succ(a):
                    lo |= live.get(s, frozenset())
                i = self.ins[a]
                li = frozenset((lo - flags_def(i)) | flags_used(i))
                if li != live[a]:
                    live[a] = li
                    ch = True
        out = {}
        for a in self.ins:
            lo = set()
            for s in self.succ(a):
                lo |= live.get(s, frozenset())
            out[a] = lo
        return out

    # ---- toan hang
    def addr(self, i, op):
        m = op.mem
        p = []
        if m.base:
            p.append(i.reg_name(m.base))
        if m.index:
            p.append(i.reg_name(m.index) + (f" * {m.scale}" if m.scale > 1 else ""))
        d = m.disp & 0xFFFFFFFF
        if d or not p:
            if p and -0x10000 < m.disp < 0:
                return " + ".join(p) + f" - {-m.disp:#x}u"
            p.append(f"{d:#x}u")
        return " + ".join(p)

    def seg(self, i, op):
        b = i.reg_name(op.mem.base) if op.mem.base else ""
        return "s" if b == "esp" or (b == "ebp" and self.frame_ebp) else ""

    def rd(self, i, op):
        if op.type == IMM:
            mask = {1: 0xFF, 2: 0xFFFF, 4: 0xFFFFFFFF}[op.size]
            return f"{op.imm & mask:#x}u"
        if op.type == REG:
            n = i.reg_name(op.reg)
            if n in R32:
                return n
            if n in R8L:
                return f"(u8){R8L[n]}"
            if n in R8H:
                return f"(u8)({R8H[n]} >> 8)"
            if n in R16:
                return f"(u16){R16[n]}"
            raise NotImplementedError(n)
        if "fs:" in i.op_str:
            return "0u"
        return f"e.{self.seg(i, op)}r{op.size * 8}({self.addr(i, op)})"

    def wr(self, i, op, v):
        if op.type == REG:
            n = i.reg_name(op.reg)
            if n in R32:
                return f"{n} = {v};"
            if n in R8L:
                return f"{R8L[n]} = ({R8L[n]} & 0xFFFFFF00u) | (u8)({v});"
            if n in R8H:
                return f"{R8H[n]} = ({R8H[n]} & 0xFFFF00FFu) | ((u32)(u8)({v}) << 8);"
            if n in R16:
                return f"{R16[n]} = ({R16[n]} & 0xFFFF0000u) | (u16)({v});"
            raise NotImplementedError(n)
        if "fs:" in i.op_str:
            return ";"
        return f"e.{self.seg(i, op)}w{op.size * 8}({self.addr(i, op)}, {v});"

    def xr(self, i, op):
        if op.type == REG:
            return f"{xn(i.reg_name(op.reg))}.u[0]"
        return f"e.{self.seg(i, op)}r32({self.addr(i, op)})"

    def flags(self, live, T, kind):
        sh = {"u8": 7, "u16": 15, "u32": 31}[T]
        s = ""
        if "z" in live:
            s += " zf = R == 0;"
        if "s" in live:
            s += f" sf = ((R >> {sh}) & 1) != 0;"
        if "p" in live:
            s += " pf = par8((u8)R);"
        if "c" in live:
            s += {"add": " cf = R < A;", "sub": " cf = A < B;", "log": " cf = false;",
                  "sbb": " cf = (u64)A < (u64)B + C;", "neg": " cf = A != 0;",
                  "adc": " cf = (u64)A + (u64)B + C > (u64)(" + T + ")~(" + T + ")0;"}[kind]
        if "o" in live:
            s += {"add": f" of = (((~(A ^ B) & (A ^ R)) >> {sh}) & 1) != 0;",
                  "sub": f" of = ((((A ^ B) & (A ^ R)) >> {sh}) & 1) != 0;",
                  "sbb": f" of = ((((A ^ B) & (A ^ R)) >> {sh}) & 1) != 0;",
                  "adc": f" of = (((~(A ^ B) & (A ^ R)) >> {sh}) & 1) != 0;",
                  "log": " of = false;", "neg": f" of = A == ({T})(({T})1 << {sh});"}[kind]
        return s

    def emit(self, a):
        i = self.ins[a]
        m = i.mnemonic
        ops = i.operands
        live = self.live[a]
        o = self.out.append
        if a not in self.fn.at:
            o(f"    return e.trap({a:#x}u);")
            return
        d = self.fn.at[a][1]
        if m in ("nop", "wait"):
            return
        if m.startswith("f"):
            self.x87(i, d, live)
        elif m == "mov":
            o("    " + self.wr(i, ops[0], self.rd(i, ops[1])))
        elif m == "push":
            v = f"{ops[0].imm & 0xFFFFFFFF:#x}u" if ops[0].type == IMM else self.rd(i, ops[0])
            o(f"    {{ u32 V = {v}; esp -= 4; e.sw32(esp, V); }}")
        elif m == "pop":
            if ops[0].type == REG:
                o(f"    {i.reg_name(ops[0].reg)} = e.sr32(esp); esp += 4;")
            else:
                o(f"    {{ u32 V = e.sr32(esp); esp += 4; {self.wr(i, ops[0], 'V')} }}")
        elif m == "leave":
            o("    esp = ebp; ebp = e.sr32(esp); esp += 4;")
        elif m == "lea":
            if i.op_str != "esp, [esp]":
                o("    " + self.wr(i, ops[0], self.addr(i, ops[1])))
        elif m in ("add", "sub", "cmp", "test", "and", "or", "xor", "sbb", "adc"):
            self.alu(i, m, ops, live)
        elif m == "neg":
            T = {1: "u8", 2: "u16", 4: "u32"}[ops[0].size]
            o(f"    {{ {T} A = {self.rd(i, ops[0])}; {T} R = ({T})(0u - A);" + self.flags(live, T, "neg") + " " +
              self.wr(i, ops[0], "R") + " }")
        elif m == "not":
            o("    " + self.wr(i, ops[0], f"~{self.rd(i, ops[0])}"))
        elif m in ("inc", "dec"):
            T = {1: "u8", 2: "u16", 4: "u32"}[ops[0].size]
            o(f"    {{ {T} A = {self.rd(i, ops[0])}, B = 1; {T} R = ({T})(A {'+' if m == 'inc' else '-'} B);" +
              self.flags(live - {"c"}, T, "add" if m == "inc" else "sub") + " " + self.wr(i, ops[0], "R") +
              " (void)B; }")
        elif m == "imul":
            if live & set("co"):
                raise NotImplementedError("imul flags")
            if len(ops) == 1:
                o(f"    {{ i64 P = (i64)(i32)eax * (i32)({self.rd(i, ops[0])}); eax = (u32)P; "
                  "edx = (u32)((u64)P >> 32); }")
            elif len(ops) == 2:
                o("    " + self.wr(i, ops[0], f"{self.rd(i, ops[0])} * {self.rd(i, ops[1])}"))
            else:
                o("    " + self.wr(i, ops[0], f"{self.rd(i, ops[1])} * {ops[2].imm & 0xFFFFFFFF:#x}u"))
        elif m == "mul":
            o(f"    {{ u64 P = (u64)eax * (u32)({self.rd(i, ops[0])}); eax = (u32)P; edx = (u32)(P >> 32); "
              "cf = of = edx != 0; }")
        elif m in ("div", "idiv"):
            o(f"    if (!{m}32(eax, edx, {self.rd(i, ops[0])})) return e.trap({a:#x}u);")
        elif m == "cdq":
            o("    edx = (u32)((i32)eax >> 31);")
        elif m in ("shl", "shr", "sar"):
            if ops[0].size != 4:
                raise NotImplementedError("shift nho")
            if ops[1].type == IMM:
                n = ops[1].imm & 31
                v = {"shl": f"A << {n}", "shr": f"A >> {n}", "sar": f"(u32)((i32)A >> {n})"}[m]
                s = f"    {{ u32 A = {self.rd(i, ops[0])}; u32 R = {v};"
                if "o" in live:
                    raise NotImplementedError("shift of")
                if "c" in live:
                    s += f" cf = ((A >> {32 - n if m == 'shl' else n - 1}) & 1) != 0;"
                o(s + self.flags(live - {"c"}, "u32", "log") + " " + self.wr(i, ops[0], "R") + " }")
            else:
                if live & ANYF:
                    raise NotImplementedError("shift cl flags")
                v = {"shl": "A << (ecx & 31)", "shr": "A >> (ecx & 31)", "sar": "(u32)((i32)A >> (ecx & 31))"}[m]
                o(f"    {{ u32 A = {self.rd(i, ops[0])}; " + self.wr(i, ops[0], v) + " }")
        elif m == "movzx":
            o("    " + self.wr(i, ops[0], f"(u32){self.rd(i, ops[1])}"))
        elif m == "movsx":
            T = {1: "int8_t", 2: "int16_t"}[ops[1].size]
            o("    " + self.wr(i, ops[0], f"(u32)(i32)({T}){self.rd(i, ops[1])}"))
        elif m == "xchg":
            o(f"    {{ u32 A = {self.rd(i, ops[0])}, B = {self.rd(i, ops[1])}; {self.wr(i, ops[0], 'B')} "
              f"{self.wr(i, ops[1], 'A')} }}")
        elif m.startswith("set"):
            o("    " + self.wr(i, ops[0], f"({COND[m[3:]]}) ? 1 : 0"))
        elif m.startswith("cmov"):    # render_rest 11/12: nguon luon duoc doc (CPU doc ca khi dieu kien sai)
            o(f"    {{ u32 V = {self.rd(i, ops[1])}; if ({COND[m[4:]]}) {self.wr(i, ops[0], 'V')} }}")
        elif m == "lahf":
            o("    eax = (eax & 0xFFFF00FFu) | ((0x02u | (cf ? 1u : 0u) | (pf ? 4u : 0u) | (zf ? 0x40u : 0u) | "
              "(sf ? 0x80u : 0u)) << 8);")
        elif m == "rep movsd":
            o("    for (; ecx; --ecx, esi += 4, edi += 4) e.w32(edi, e.r32(esi));")
        elif m == "movss":
            if ops[0].type == REG and ops[1].type == MEM:
                o(f"    {xn(i.reg_name(ops[0].reg))} = X{{{{{self.xr(i, ops[1])}, 0u, 0u, 0u}}}};")
            elif ops[0].type == REG:
                o(f"    {xn(i.reg_name(ops[0].reg))}.u[0] = {self.xr(i, ops[1])};")
            else:
                o(f"    e.{self.seg(i, ops[0])}w32({self.addr(i, ops[0])}, {self.xr(i, ops[1])});")
        elif m in ("movaps", "movups", "movdqa", "movdqu") and ops[1].type == REG and ops[0].type == REG:
            o(f"    {xn(i.reg_name(ops[0].reg))} = {xn(i.reg_name(ops[1].reg))};")
        elif m in ("movaps", "movups", "movdqa", "movdqu"):
            # render_rest 11/12: 128 bit = 4 dword (movaps/movdqa: loi can 16 byte khong mo phong - exe can dung)
            if ops[0].type == REG:
                ad = self.addr(i, ops[1]); sg = self.seg(i, ops[1])
                o(f"    {{ const u32 A_ = {ad}; {xn(i.reg_name(ops[0].reg))} = X{{{{e.{sg}r32(A_), e.{sg}r32(A_ + 4u), "
                  f"e.{sg}r32(A_ + 8u), e.{sg}r32(A_ + 12u)}}}}; }}")
            else:
                ad = self.addr(i, ops[0]); sg = self.seg(i, ops[0]); x = xn(i.reg_name(ops[1].reg))
                o(f"    {{ const u32 A_ = {ad}; " + " ".join(f"e.{sg}w32(A_ + {4 * k}u, {x}.u[{k}]);" for k in range(4)) + " }")
        elif m == "xorps" and ops[1].type == REG and ops[0].reg == ops[1].reg:
            o(f"    {xn(i.reg_name(ops[0].reg))} = X{{{{0u, 0u, 0u, 0u}}}};")
        elif m in ("addss", "subss", "mulss", "divss"):
            c = {"addss": "+", "subss": "-", "mulss": "*", "divss": "/"}[m]
            k = f"{xn(i.reg_name(ops[0].reg))}.u[0]"
            o(f"    {k} = bitsf(fbits({k}) {c} fbits({self.xr(i, ops[1])}));")
        elif m == "cvtsi2ss":
            o(f"    {xn(i.reg_name(ops[0].reg))}.u[0] = bitsf((float)(i32)({self.rd(i, ops[1])}));")
        elif m == "cvttss2si":
            o("    " + self.wr(i, ops[0], f"(u32)ftol_sse(ld(fbits({self.xr(i, ops[1])})))"))
        elif m in ("comiss", "ucomiss"):
            o(f"    {{ float A = fbits({self.xr(i, ops[0])}), B = fbits({self.xr(i, ops[1])}); "
              "bool U = A != A || B != B;" + self.cmpfl(live) + " (void)U; }")
        elif m == "jmp" and a in self.fn.tables:
            # render_rest 11/12: bang nhay - doc o bang trong bo nho (anh exe) nhu CPU, roi re nhanh theo dich
            tg = sorted(set(self.fn.tables[a]))
            tick = "e.tick(); " if any(x <= a for x in tg) else ""
            cs = " ".join(f"case {x:#x}u: {tick}goto L_{x:x};" for x in tg)
            o(f"    switch (e.r32({self.addr(i, ops[0])})) {{ {cs} default: return e.trap({a:#x}u); }}")
        elif m == "jmp":
            if ops[0].type == IMM and ops[0].imm in self.ins:
                o(f"    {'e.tick(); ' if ops[0].imm <= a else ''}goto L_{ops[0].imm:x};")
            else:
                self.call(i, a, tail=True)
        elif m.startswith("j"):
            if ops[0].imm <= a:   # canh nguoc (vong lap): e.tick() - harness dem buoc, game: rong
                o(f"    if ({COND[m[1:]]}) {{ e.tick(); goto L_{ops[0].imm:x}; }}")
            else:
                o(f"    if ({COND[m[1:]]}) goto L_{ops[0].imm:x};")
        elif m == "call":
            self.call(i, a)
        elif m in ("ret", "retn"):
            n = ops[0].imm if ops else 0
            o(f"    e.ret_esp(esp + {4 + n}u); return CallRet{{eax, {'s0' if d == 1 else '0.0'}, edx}};")
        elif m == "int3":
            o(f"    return e.trap({a:#x}u);")
        else:
            raise NotImplementedError(f"{m} {i.op_str} @ {a:#x}")

    def alu(self, i, m, ops, live):
        o = self.out.append
        T = {1: "u8", 2: "u16", 4: "u32"}[ops[0].size]
        same = ops[1].type == REG and ops[0].type == REG and ops[0].reg == ops[1].reg
        A, B = self.rd(i, ops[0]), self.rd(i, ops[1])
        if not live & ANYF:
            if m in ("cmp", "test"):
                return
            c = {"add": "+", "sub": "-", "and": "&", "or": "|", "xor": "^"}.get(m)
            if m == "xor" and same:
                o("    " + self.wr(i, ops[0], "0u"))
            elif c:
                o("    " + self.wr(i, ops[0], f"({T})({A} {c} {B})"))
            elif m == "adc":   # render_rest 11/12
                o("    " + self.wr(i, ops[0], f"({T})({A} + {B} + (cf ? 1u : 0u))"))
            elif same:
                o("    " + self.wr(i, ops[0], f"({T})(cf ? 0xFFFFFFFFu : 0u)"))
            else:
                o("    " + self.wr(i, ops[0], f"({T})({A} - {B} - (cf ? 1u : 0u))"))
            return
        s = f"    {{ {T} A = {A}, B = ({T})({B});"
        if m == "add":
            s += f" {T} R = ({T})(A + B);" + self.flags(live, T, "add")
        elif m in ("sub", "cmp"):
            s += f" {T} R = ({T})(A - B);" + self.flags(live, T, "sub")
        elif m in ("test", "and"):
            s += f" {T} R = ({T})(A & B);" + self.flags(live, T, "log")
        elif m in ("or", "xor"):
            s += f" {T} R = ({T})(A {'|' if m == 'or' else '^'} B);" + self.flags(live, T, "log")
        elif m == "adc":   # render_rest 11/12
            s += f" u32 C = cf ? 1 : 0; {T} R = ({T})(A + B + C);" + self.flags(live, T, "adc")
        else:
            s += f" u32 C = cf ? 1 : 0; {T} R = ({T})(A - B - C);" + self.flags(live, T, "sbb")
        if m not in ("cmp", "test"):
            s += " " + self.wr(i, ops[0], "R")
        o(s + " (void)R; }")

    def cmpfl(self, live):
        s = ""
        if "z" in live:
            s += " zf = U || A == B;"
        if "c" in live:
            s += " cf = U || A < B;"
        if "p" in live:
            s += " pf = U;"
        if "s" in live:
            s += " sf = false;"
        if "o" in live:
            s += " of = false;"
        return s

    def call(self, i, a, tail=False):
        o = self.out.append
        op = i.operands[0]
        d = self.fn.at[a][1]
        t = op.imm & 0xFFFFFFFF if op.type == IMM else None
        if t in X87CRT:   # render_rest 11/12: ca jmp duoi toi CRT x87 (vd 0xBC3008 jmp _ftol2_sse) -> dich inline + ret
            if t == FTOL:
                o(f"    eax = (u32)ftol_sse(s{d - 1});")
            elif t == 0xBFEB10:   # render_rest: _CIpow ST1 = x, ST0 = y -> x^y
                o(f"    s{d - 2} = std::pow(s{d - 2}, s{d - 1});")
            elif t == 0xBF7456:   # render_rest: _ftol2 x87 -> int64 edx:eax (cat ve 0)
                o(f"    {{ const u64 Q = (u64)ftol64_x87(s{d - 1}); eax = (u32)Q; edx = (u32)(Q >> 32); }}")
            elif t == FLOOR:
                o(f"    s{d} = std::floor(e.sr64f(esp));")
            elif t == FMOD:
                o(f"    s{d - 2} = std::fmod(s{d - 2}, s{d - 1});")
            elif t == CISQRT:
                o(f"    s{d - 1} = std::sqrt(s{d - 1});")
            elif t == 0xBF701A:   # fix6: _CIatan2 (fxan.ATAN2): ST1 = y, ST0 = x -> pop 2, push atan2(y, x)
                o(f"    s{d - 2} = std::atan2(s{d - 2}, s{d - 1});")
            else:
                o(f"    s{d - 1} = e.x87crt({t:#x}u, s{d - 1});")
            if tail:
                o(f"    e.ret_esp(esp + {4 + self.fn.pop}u); return CallRet{{eax, {'s0' if self.fn.ret_d == 1 else '0.0'}, edx}};")
            return
        edx = "edx"   # L 12/12 (A17 crash 0x43C130): the callee always sees the caller's edx (register args, e.g. push edx)
        xr = False
        if t is not None:
            ri = regs_in(t)
            if "edx" in ri:
                edx = "edx"
            bad = ri - {"ecx", "edx", "esp"}
            if bad:
                self.fn.warn.append(f"call {a:#x} -> {t:#x} doc thanh ghi {sorted(bad)} (callx)")
                xr = True
            tgt = f"{t:#x}u"
        else:
            tgt = self.rd(i, op)
        nm = NM.get(t, "") if t else ""
        stub = pushal_stub(t) if (HYB and not tail) else None
        if stub:
            # hyb: call vao cave 'pushfd; pushal; call X; popal; popfd; mov ...; ret' -> X nhan moi thanh ghi cua noi
            # goi (callx + edx), moi thanh ghi/co giu nguyen, roi cac lenh mov thay lenh bi de (vd ecx = [esi+0xb8])
            x, xa, tl = stub
            # L 12/12 (A19h crash, write 0xF4 in callx): call the STUB t like the exe does - its pushal/popal protects every
            # register (ebp included); calling the body x directly let the cave clobber the host's ebp. Its trailing movs re-run below.
            o(f"    {{ e.retslot(esp - 4, {a + i.size:#x}u); e.callx({t:#x}u, ecx, nullptr, 0, RET_EAX, edx, eax, ebx, "
              f"esi, edi); }}   // cave stub {t:#x} (pushfd/pushal; call {x:#x} @{xa:#x}; popal/popfd; movs; ret)")
            for j in tl:
                o("    " + self.wr(j, j.operands[0], self.rd(j, j.operands[1])) + f"   // cave {j.address:#x} {j.mnemonic} {j.op_str}")
            self.ncalls += 1
            return
        if tail:
            p = n = self.fn.pop // 4
            if t is not None and n == 0:
                n = callee_nargs(t, 2) or 0
            st0, base = self.fn.ret_d == 1, 4
        else:
            p, n, st0 = self.fn.ncall[a]
            base = 0
        ar = ", ".join(f"e.sr32(esp + {base + 4 * k})" for k in range(n))
        arr = f"const u32 A[] = {{{ar}}}; " if n else ""
        c = f"e.call({tgt}, ecx, {'A' if n else 'nullptr'}, {n}, {'RET_ST0' if st0 else 'RET_EAX'}, {edx})"
        if xr:   # ham con doc them eax/ebx/esi/edi (quy uoc rieng): truyen ca 4 thanh ghi
            c = (f"e.callx({tgt}, ecx, {'A' if n else 'nullptr'}, {n}, {'RET_ST0' if st0 else 'RET_EAX'}, {edx}, "
                 "eax, ebx, esi, edi)")
        if tail:
            o(f"    {{ {arr}e.ret_esp(esp + {4 + self.fn.pop}u); return {c}; }}   // jmp {nm}")
            return
        _cw = callee_writes(t) if (t is not None and not stub) else {"eax", "edx"}   # L 12/12: keep eax/edx the callee never writes
        # L 12/12 (A19 crash 0xCE18C0 cave -> [renderer+0x1990] stale): callx loads every register, so r.eax is the exe's
        # eax after the call whatever the callee does; every call passes the lifted edx, so r.edx is always right too
        _post = (" eax = r.eax;" if ("eax" in _cw or xr) else "") + " edx = r.edx;"
        s = f"    {{ {arr}e.retslot(esp - 4, {a + i.size:#x}u); CallRet r = {c};{_post}"
        if st0:
            s += f" s{d} = r.st0;"
        if p:
            s += f" esp += {4 * p};"
        o(s + f" }}   // {nm}")
        self.ncalls += 1

    def x87(self, i, d, live):
        o = self.out.append
        n, f, r = x87dec(i)
        mem = None
        if f in ("m32", "m64", "mi32", "mi16", "mi64", "m80", "cw"):
            mo = next(x for x in i.operands if x.type == MEM)
            mem = (self.seg(i, mo), self.addr(i, mo))

        def S(k):
            return f"s{d - 1 - k}"

        def rdm():
            sg, ad = mem
            return {"m32": f"ld(e.{sg}rf({ad}))", "m64": f"e.{sg}r64f({ad})", "mi32": f"(double)(i32)e.{sg}r32({ad})",
                    "mi16": f"(double)(int16_t)e.{sg}r16({ad})", "mi64": f"(double)(i64)e.{sg}r64({ad})"}[f]
        if n == "ld":
            o(f"    s{d} = {S(r) if f == 'r' else rdm()};")
        elif n in ("st", "stp"):
            if f == "r":
                if r:
                    o(f"    {S(r)} = {S(0)};")
            else:
                sg, ad = mem
                o("    " + {"m32": f"e.{sg}wf({ad}, st32({S(0)}));", "m64": f"e.{sg}w64f({ad}, {S(0)});",
                            "mi32": f"e.{sg}w32({ad}, (u32)fist32rc({S(0)}, cw));",
                            "mi64": f"e.{sg}w64({ad}, (u64)fist64rc({S(0)}, cw));"}[f])
        elif n == "ldcw":
            o(f"    cw = e.{mem[0]}r16({mem[1]});")
        elif n == "stcw":
            o(f"    e.{mem[0]}w16({mem[1]}, cw);")
        elif n == "1":
            o(f"    s{d} = 1.0;")
        elif n == "z":
            o(f"    s{d} = 0.0;")
        elif n == "xch":
            o(f"    {{ double T = {S(0)}; {S(0)} = {S(r)}; {S(r)} = T; }}")
        elif n in ("add", "mul", "sub", "subr", "div", "divr"):
            if f == "r0":
                x, y, dst = S(0), S(r), S(0)
            elif f in ("ri", "rip"):
                x, y, dst = S(r), S(0), S(r)
            else:
                x, y, dst = S(0), rdm(), S(0)
            fn = n
            if n in ("subr", "divr"):
                x, y, fn = y, x, n[:3]
            o(f"    {dst} = x{fn}<PC>({x}, {y});")
        elif n in ("comi", "comip"):
            o(f"    {{ double A = {S(0)}, B = {S(r)}; bool U = A != A || B != B;" + self.cmpfl(live) + " (void)U; }")
        else:
            v = {"chs": f"-{S(0)}", "abs": f"std::fabs({S(0)})", "sin": f"e.x87op(X87_FSIN, {S(0)}, 0.0)",
                 "cos": f"e.x87op(X87_FCOS, {S(0)}, 0.0)", "rndint": f"rnd_rc({S(0)}, cw)",
                 "f2xm1": f"e.x87op(X87_F2XM1, {S(0)}, 0.0)", "scale": f"e.x87op(X87_FSCALE, {S(0)}, {S(1) if d > 1 else 0})",
                 "sqrt": f"xsqrt<PC>({S(0)})"}
            if n == "yl2x":
                o(f"    {S(1)} = e.x87op(X87_FYL2X, {S(1)}, {S(0)});")
            elif n in v:
                o(f"    {S(0)} = {v[n]};")
            else:
                raise NotImplementedError(f"x87 {n}")

    def gen(self):
        fn = self.fn
        targets = {i.operands[0].imm for i in self.ins.values()
                   if i.mnemonic.startswith("j") and i.operands[0].type == IMM and i.operands[0].imm in self.ins}
        for tg in fn.tables.values():
            targets.update(x for x in tg if x in self.ins)
        addrs = fn.addrs
        if addrs[0] != fn.va:
            self.out.append(f"    goto L_{fn.va:x};")
            targets.add(fn.va)
        prev = None
        for a in addrs:
            if prev is not None and a != prev[0] and not prev[1]:
                if prev[0] in self.ins:
                    targets.add(prev[0])
                    self.out.append(f"    goto L_{prev[0]:x};")
                else:
                    self.out.append(f"    return e.trap({prev[0]:#x}u);")
            self.out.append(("@", a))
            self.emit(a)
            i = self.ins[a]
            prev = (a + i.size, i.mnemonic in ("ret", "retn", "jmp", "int3"))
        body = []
        for x in self.out:
            if isinstance(x, tuple):
                if x[1] in targets:
                    body.append(f"L_{x[1]:x}:;")
            else:
                body.append(x)
        txt = "\n".join(body)
        used_x = sorted({int(x) for x in re.findall(r"\bx(\d)\b", txt)})
        used_s = sorted({int(x) for x in re.findall(r"\bs(\d)\b", txt)})
        head = [f"// {fn.va:#x} {NM.get(fn.va, '')}: {len(addrs)} lenh exe, ret {fn.pop:#x}" +
                (" -> st0" if fn.ret_d == 1 else ""),
                f"template <int PC, class E> CallRet {PFX}{fn.va:x}(E& e, u32 ecx, u32 edx, u32 esp) {{",
                "    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);"]
        if used_x:
            head.append("    X " + ", ".join(f"x{k}{{}}" for k in used_x) + ";")
        if used_s:
            head.append("    double " + ", ".join(f"s{k} = 0.0" for k in used_s) + ";")
        fl = [f for f in ("cf", "zf", "sf", "of", "pf") if re.search(rf"\b{f}\b", txt)]
        if fl:
            head.append("    bool " + ", ".join(f"{f} = false" for f in fl) + ";")
        if re.search(r"\bcw\b", txt):
            head.append("    u16 cw = PC == PC24 ? 0x007F : 0x027F;")
        head.append("    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;")
        tail = "" if fn.ins[addrs[-1]].mnemonic in ("ret", "retn", "jmp") else f"\n    return e.trap({addrs[-1]:#x}u);"
        return "\n".join(head) + "\n" + txt + tail + "\n}\n"


def main():
    out, js = sys.argv[1], sys.argv[2]
    vas = [int(x, 16) for x in sys.argv[3:]]
    info, txt, nfail = {}, [], 0
    # L 12/12: icn_hints.txt = so doi so call gian tiep da doi chieu vtable (bo giai can bang stack khong tach duoc)
    hints = {}
    _hp = Path(__file__).with_name("icn_hints.txt")
    if _hp.exists():
        for _l in _hp.read_text(encoding="utf-8").splitlines():
            _l = _l.split("#")[0].split()
            if len(_l) == 2:
                hints[int(_l[0], 16)] = int(_l[1])
    for va in vas:
        try:
            fn = Fn(va, hint=hints)
            g = Gen(fn)
            txt.append(g.gen())
            info[f"{va:x}"] = dict(name=NM.get(va, ""), pop=fn.pop, st0=fn.ret_d == 1, frame=frame_need(fn),
                                   insns=len(fn.addrs), ncalls=g.ncalls, warn=fn.warn, clobber=clobber_check(fn),
                                   args={str(k): "".join(sorted(v)) for k, v in fn.argread.items()},
                                   regs_in=sorted(regs_in(va)),
                                   ncall={f"{k:x}": list(v) for k, v in fn.ncall.items()})
            if HYB:
                hy = info[f"{va:x}"]
                rets = sorted({i.operands[0].imm if i.operands else 0 for i in fn.ins.values()
                               if i.mnemonic in ("ret", "retn")})
                hy["rets"] = rets            # moi ret N trong ban hybrid (ca trong cave)
                hy["cave"] = sorted({f"{a:#x}" for a in fn.addrs if PE.in_cave(a)})[:1] + \
                    [f"{len([a for a in fn.addrs if PE.in_cave(a)])} lenh cave"]
                stubs = {}
                for a in fn.addrs:
                    i = fn.ins[a]
                    if i.mnemonic == "call" and i.operands[0].type == IMM:
                        st = pushal_stub(i.operands[0].imm & 0xFFFFFFFF)
                        if st:
                            # lenh call X ben trong cave (harness: site phia exe), 0 doi so, khong st0
                            hy["ncall"][f"{st[1]:x}"] = [0, 0, False]
                            stubs[f"{a:x}"] = [f"{i.operands[0].imm & 0xFFFFFFFF:x}", f"{st[0]:x}", f"{st[1]:x}"]
                hy["stubs"] = stubs          # noi goi -> [cave, X, dia chi call X]
        except Exception as ex:
            nfail += 1
            print(f"FAIL {va:#x} {NM.get(va, '')}: {type(ex).__name__} {ex}")
    src = "--hyb, tu bsp_hybrid.exe (theo code cave) " if HYB else ""
    Path(out).write_text(f"#pragma once\n// SINH TU DONG boi tools\\fxlift.py {src}- khong sua tay\n"
                         "#include \"rr_lift.h\"\nnamespace rr {\n\n" + "\n".join(txt) + "\n}  // namespace rr\n",
                         encoding="utf-8")
    Path(js).write_text(json.dumps(info, indent=1), encoding="utf-8")
    mac = os.environ.get("RR_LIFT_MACRO") or ("RR_LIFT_HYB_TABLE" if HYB else "RR_LIFT_TABLE")   # render_rest: nhom
    tab = ["#pragma once", f"// SINH TU DONG boi tools\\fxlift.py{(' ' + src.strip()) if src else ''}: X(va, ham, pop, st0)", f"#define {mac}(X) \\"]
    tab += [f"    X({int(k, 16):#x}u, {PFX}{k}, {v['pop']}, {int(v['st0'])}) \\" for k, v in info.items()]
    tab.append("")
    tabp = Path(out).with_name(Path(out).stem + "_tab.h")    # render_rest: <out>_tab.h (ca ban vanilla, theo nhom)
    tabp.write_text("\n".join(tab) + "\n", encoding="utf-8")
    print(f"lift: {len(txt)} ok, {nfail} fail; ham con khong giai duoc: {len(UNSOLVED)}")  # noqa: F405


if __name__ == "__main__":
    main()
