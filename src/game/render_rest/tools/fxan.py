"""fxan.py - phan tich tinh mot ham exe cho fxlift.py (port_effect_1211):
do cao stack (-> so doi so cua vcall), do sau x87 (-> ham con tra st0), ret N, doi so doc."""
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import fxdis  # noqa: E402
import capstone  # noqa: E402
from capstone import x86 as cx  # noqa: E402

sys.setrecursionlimit(10000)
# hyb 11/12: RR_LIFT_EXE=hybrid -> phan tich/dich tu bsp_hybrid.exe (theo code cave, xem fxdis.walk + pushal_stub)
HYB = os.environ.get("RR_LIFT_EXE", "").lower() in ("hybrid", "hyb")
PE = fxdis.Pe(fxdis.HYBRID if HYB else fxdis.VANILLA)
NM = fxdis.names()
IMM, REG, MEM = cx.X86_OP_IMM, cx.X86_OP_REG, cx.X86_OP_MEM

# import (stdcall): so doi so
# L 12/12: so doi so THAT (stdcall, dword) cua import, theo SDK header / ten trang tri (@N, FMOD QAG = this + tham so).
# Truoc day thunk `jmp [IAT]` duoc DOAN tu can bang stack -> D3DXCreateTextureFromFileInMemoryEx lift 3/15 doi so (atlas NULL A19).
# Import chua co o day: lift FAIL (iat_thunk), khong doan. Them dong moi chi khi da doi chieu chu ky.
IAT_ARGS = {
    0xCE221C: 1,   # InterlockedIncrement
    0xCE2220: 1,   # InterlockedDecrement
    0xCE2218: 1,   # EnterCriticalSection
    0xCE2210: 1,   # LeaveCriticalSection
    0xCE2214: 1,   # DeleteCriticalSection
    0xCE23E4: 3,   # D3DXFloat16To32Array
    0xCE23E8: 7,   # D3DXAssembleShader
    0xCE23EC: 10,   # D3DXCompileShader
    0xCE23F0: 4,   # D3DXDisassembleShader
    0xCE23F4: 5,   # D3DXSaveSurfaceToFileA
    0xCE23F8: 2,   # D3DXGetShaderConstantTable
    0xCE23FC: 3,   # D3DXGetImageInfoFromFileInMemory
    0xCE2400: 15,   # D3DXCreateTextureFromFileInMemoryEx
    0xCE2404: 4,   # D3DXCreateCubeTextureFromFileInMemory
    0xCE2408: 4,   # D3DXCreateVolumeTextureFromFileInMemory
    0xCE240C: 8,   # D3DXLoadSurfaceFromSurface
    0xCE2410: 3,   # D3DXFloat32To16Array
    0xCE2414: 4,   # D3DXMatrixRotationYawPitchRoll
    0xCE2418: 4,   # D3DXSaveTextureToFileA
    0xCE23DC: 1,   # Direct3DCreate9
    0xCE2050: 5,   # DirectInput8Create
    0xCE22E8: 3,   # SetActivePwrScheme
    0xCE22E4: 2,   # ReadPwrScheme
    0xCE22E0: 1,   # GetActivePwrScheme
    0xCE23D0: 2,   # _BinkSetSoundSystem@8
    0xCE2510: 5,   # ?getCPUUsage@System@FMOD@@QAG?AW4FMOD_RESULT@@PAM000@Z
    0xCE2568: 2,   # ?getChannelsPlaying@System@FMOD@@QAG?AW4FMOD_RESULT@@PAH@Z
    0xCE2540: 3,   # ?getPosition@Channel@FMOD@@QAG?AW4FMOD_RESULT@@PAII@Z
    0xCE24F4: 2,   # ?getMasterChannelGroup@System@FMOD@@QAG?AW4FMOD_RESULT@@PAPAVChannelGroup@2@@Z
    0xCE24FC: 2,   # ?setAdvancedSettings@System@FMOD@@QAG?AW4FMOD_RESULT@@PAUFMOD_ADVANCEDSETTINGS@@@Z
    0xCE24F8: 2,   # ?getAdvancedSettings@System@FMOD@@QAG?AW4FMOD_RESULT@@PAUFMOD_ADVANCEDSETTINGS@@@Z
    # g5_vet_imports_1212 (12/12): xlive = stub signature + Microsoft xlive.dll ret N + every exe call site balanced
    # (VET.tsv); fmodex FMOD_Memory_GetStats = ret 8 of the game's fmodex.dll 4.18.4 (UPX, unpacked in Unicorn)
    0xCE255C: 2,   # FMOD_Memory_GetStats
    0xCE2588: 2,   # xlive.dll!#5332 XSessionEnd
    0xCE258C: 3,   # xlive.dll!#5318 XSessionStart
    0xCE2594: 2,   # xlive.dll!#53 XNetRandom
    0xCE2598: 1,   # xlive.dll!#40 XSocketHTONS
    0xCE25D8: 0,   # xlive.dll!#5002 XLiveRender
    0xCE25E0: 7,   # xlive.dll!#5333 XSessionArbitrationRegister
    0xCE25F4: 0,   # xlive.dll!#27 XSocketWSAGetLastError
    0xCE2604: 1,   # xlive.dll!#73 XNetGetTitleXnAddr
    0xCE2614: 4,   # xlive.dll!#5325 XSessionLeaveLocal
    0xCE2628: 3,   # xlive.dll!#60 XNetInAddrToXnAddr
    0xCE262C: 1,   # xlive.dll!#38 XSocketNTOHS
    0xCE2630: 3,   # xlive.dll!#57 XNetXnAddrToInAddr
    0xCE2634: 1,   # xlive.dll!#56 XNetUnregisterKey
    0xCE2640: 0,   # xlive.dll!#5003 XLiveUninitialize
    0xCE2644: 3,   # xlive.dll!#5214 XShowPlayerReviewUI
    0xCE2650: 1,   # xlive.dll!#72 XNetQosRelease
    0xCE2664: 3,   # xlive.dll!#5252 XShowGamerCardUI
    0xCE266C: 2,   # xlive.dll!#82 XNetGetXnAddrPlatform
    0xCE2670: 3,   # xlive.dll!#1083 XGetOverlappedResult
    0xCE2674: 6,   # xlive.dll!#5317 XSessionWriteStats
    0xCE2678: 1,   # xlive.dll!#1082 XGetOverlappedExtendedError
    0xCE267C: 4,   # xlive.dll!#5292 XUserSetContextEx
    0xCE2698: 3,   # xlive.dll!#5277 XUserSetContext
    0xCE26A8: 5,   # xlive.dll!#5327 XSessionJoinLocal
    0xCE26AC: 8,   # xlive.dll!#5300 XSessionCreate
    0xCE26B0: 2,   # xlive.dll!#5330 XSessionDelete
    0xCE26BC: 3,   # xlive.dll!#5267 XUserGetSigninInfo
    0xCE26D0: 4,   # xlive.dll!#5307 XStorageDownloadToMemoryGetProgress
    0xCE26D4: 7,   # xlive.dll!#5345 XStorageDownloadToMemory
    0xCE26D8: 4,   # xlive.dll!#5304 XStorageUploadFromMemoryGetProgress
    0xCE26DC: 5,   # xlive.dll!#5305 XStorageUploadFromMemory
    0xCE26E0: 3,   # xlive.dll!#5278 XUserWriteAchievements
    0xCE26E4: 1,   # xlive.dll!#5022 XLiveGetUpdateInformation
    0xCE26F4: 2,   # xlive.dll!#5270 XNotifyCreateListener
    0xCE26F8: 2,   # xlive.dll!#5260 XShowSigninUI
    0xCE26FC: 9,   # xlive.dll!#5266 XShowMessageBoxUI
    0xCE2700: 1,   # xlive.dll!#84 XNetSetSystemLinkPort
    0xCE2704: 0,   # xlive.dll!#2 XWSACleanup
    0xCE2708: 2,   # xlive.dll!#1 XWSAStartup
    0xCE270C: 0,   # xlive.dll!#5310 XOnlineStartup
    0xCE2710: 2,   # xlive.dll!#5297 XLiveInitializeEx
    0xCE2724: 12,   # xlive.dll!#70 XNetQosLookup
}
# ham CRT dac biet (doi so tren ngan x87 / doi chieu bang C++)
FTOL, FLOOR, FMOD, CISQRT, CIEXP, CIBFA, CILOG = 0xBF7420, 0xBF85B0, 0xBF857A, 0xBF7030, 0xBFEEEC, 0xBFA020, 0xBFA910   # CILOG (_CIlog, ST0 -> ST0): L 12/12, was missing (USN21 OceanBeams)
# fix6: _CIatan2 = 0xBF701A "mov edx, 0xe15c20; jmp 0xc07ee0" - cung bo dieu phoi 2 toan hang voi fmod (0xBF857A:
# "mov edx, ..; jmp 0xc07ee0"); 0xc07f0f..0xc07f19 doc ca ST0 va ST1 (fxch st(1); fst; fxch st(1); fst) -> 2 vao, 1 ra.
ATAN2 = 0xBF701A
FTOL64 = 0xBF7456   # render_rest 11/12: _ftol2 ban x87 (goi thang): ST0 -> edx:eax (cat ve 0), pop ST0
POW = 0xBFEB10      # render_rest 11/12: _CIpow (ST1 = x, ST0 = y -> pop 2, push x^y)
X87CRT = {0xBF9940, 0xBF8490, 0xBFE5E0, 0xBFE740, 0xBFE870, 0xBFEDA0, FTOL, FLOOR, FMOD, CISQRT, CIEXP, CIBFA, CILOG, ATAN2, FTOL64, POW}   # + the rest of the _CI* family, _CIacos = 0xBF9940 (L 12/12)
X87CRT_NEED = {FMOD: 2, ATAN2: 2, FLOOR: 0, POW: 2}           # do sau x87 toi thieu (mac dinh 1)
X87CRT_DD = {FTOL: -1, FMOD: -1, ATAN2: -1, FLOOR: 1, FTOL64: -1, POW: -1}  # thay doi do sau (mac dinh 0)

R32 = ["eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"]
R8L = {"al": "eax", "cl": "ecx", "dl": "edx", "bl": "ebx"}
R8H = {"ah": "eax", "ch": "ecx", "dh": "edx", "bh": "ebx"}
R16 = {"ax": "eax", "cx": "ecx", "dx": "edx", "bx": "ebx", "si": "esi", "di": "edi", "bp": "ebp", "sp": "esp"}


def full_reg(name):
    if name in R32:
        return name
    return R8L.get(name) or R8H.get(name) or R16.get(name)


class Conflict(Exception):
    def __init__(self, what, at, delta=0, path=None, path2=None, kind="sp"):
        super().__init__(f"{what} @ {at:#x} delta {delta}")
        self.what, self.at, self.delta, self.path, self.path2, self.kind = what, at, delta, path, path2, kind
        self.und = None   # fix6: do sau x87 cao hon neu merge @at la duoi "ret voi ST0 khong xac dinh"


_walk_cache = {}
_stub_cache = {}


def pushal_stub(t):
    """hyb: cave 'pushfd; pushal; call X; popal; popfd; <mov ...>; ret' (vd 0x1251000, 0x122f940: hybrid thay 1 lenh
    mov cua ham bang call vao day). Ham con X chay voi moi thanh ghi cua noi goi, moi thanh ghi + co duoc khoi phuc,
    roi cac lenh mov sau popfd thay cho lenh bi de. -> (X, dia chi lenh call X, [lenh mov]) hoac None.
    Chi xet dich trong section cave (exe vanilla: khong co -> luon None)."""
    if t is None or not PE.cave or not PE.in_cave(t):
        return None
    if t not in _stub_cache:
        r = None
        code = PE.read(t, 64)
        ins = list(fxdis.MD.disasm(code, t))[:10] if code else []
        if len(ins) >= 7 and [i.mnemonic for i in ins[:5]] == ["pushfd", "pushal", "call", "popal", "popfd"] \
                and ins[2].operands[0].type == IMM:
            tl = []
            for i in ins[5:]:
                if i.mnemonic in ("ret", "retn") and not i.operands:
                    if tl:
                        r = (ins[2].operands[0].imm & 0xFFFFFFFF, ins[2].address, tl)
                    break
                ok = i.mnemonic == "mov" and "esp" not in i.op_str and "ebp" not in i.op_str and \
                    i.operands[0].type == REG and i.reg_name(i.operands[0].reg) in ("eax", "ecx", "edx")
                if not ok:
                    break
                tl.append(i)
        _stub_cache[t] = r
    return _stub_cache[t]


_tab_cache = {}


def walk(va):
    if va not in _walk_cache:
        ins, tabs = fxdis.walk(PE, va)
        _walk_cache[va] = ins
        # render_rest 11/12: bang nhay (jmp [idx*4 + bang]) = luong noi bo cua ham: dia chi lenh jmp -> cac dich
        _tab_cache[va] = {a: list(tg) for (a, _, tg) in tabs if tg}
    return _walk_cache[va]


def tables(va):
    walk(va)
    return _tab_cache.get(va, {})


_pop = {}


def callee_pop(t, depth=0):
    """byte ham t tu don (ret N); theo jmp duoi."""
    if t in _pop:
        return _pop[t]
    _pop[t] = 0
    r = None
    for a, i in walk(t).items():
        if i.mnemonic in ("ret", "retn"):
            r = i.operands[0].imm if i.operands else 0
            break
    if r is None and depth < 4:
        for a, i in walk(t).items():
            if i.mnemonic == "jmp" and i.operands[0].type == IMM and i.operands[0].imm not in walk(t):
                r = callee_pop(i.operands[0].imm, depth + 1)
                break
            # fix6: duoi "jmp dword ptr [IAT]" toi import stdcall da biet (vd 0xb73c9e jmp [0xce221c] trong
            # BSP_Geometry_AppendDrawSection: ham ghi de o doi so roi nhay sang InterlockedIncrement, ret 4)
            op = i.operands[0] if i.operands else None
            if i.mnemonic == "jmp" and op.type == MEM and op.mem.base == 0 and op.mem.index == 0 \
                    and (op.mem.disp & 0xFFFFFFFF) in IAT_ARGS:
                r = 4 * IAT_ARGS[op.mem.disp & 0xFFFFFFFF]
                break
    _pop[t] = r or 0
    return _pop[t]


def iat_thunk(t):
    """render_rest 11/12: ham 1 lenh `jmp dword ptr [IAT]` (import chua co trong IAT_ARGS): so doi so do bo giai
    (icn) tim tu can bang stack, nhu 0xC2DFCE."""
    ins = walk(t)
    if len(ins) != 1:
        return False
    i = ins[t] if t in ins else None
    if i is None or i.mnemonic != "jmp" or not i.operands:
        return False
    op = i.operands[0]
    return op.type == MEM and op.mem.base == 0 and op.mem.index == 0 and         (op.mem.disp & 0xFFFFFFFF) not in IAT_ARGS and 0xCE2000 <= (op.mem.disp & 0xFFFFFFFF) < 0xCE2734   # IAT (data dir 12)


class State:
    __slots__ = ("stk", "d", "ebp", "clean", "path", "pro")

    def __init__(self, stk, d, ebp, clean, path, pro):
        self.stk, self.d, self.ebp, self.clean, self.path, self.pro = stk, d, ebp, clean, path, pro

    def copy(self):
        return State(list(self.stk), self.d, self.ebp, set(self.clean), self.path, self.pro)


# ---------------------------------------------------------------- x87: giai ma theo byte
def x87dec(i):
    """(ten, dang, tham so): dang 'm32','m64','mi32','mi16','mi64','m80','cw','r','r0','ri','rip'."""
    b = bytes(i.bytes)
    k = 0
    while b[k] in (0x26, 0x2E, 0x36, 0x3E, 0x64, 0x65, 0x66, 0x9B):
        k += 1
    op, m = b[k], b[k + 1]
    mod, reg, rm = m >> 6, (m >> 3) & 7, m & 7
    ar = ["add", "mul", "com", "comp", "sub", "subr", "div", "divr"]
    if mod != 3:
        if op in (0xD8, 0xDC):
            return ar[reg], "m32" if op == 0xD8 else "m64", 0
        if op in (0xDA, 0xDE):
            return ar[reg], "mi32" if op == 0xDA else "mi16", 0
        t = {(0xD9, 0): ("ld", "m32"), (0xD9, 2): ("st", "m32"), (0xD9, 3): ("stp", "m32"), (0xD9, 5): ("ldcw", "cw"),
             (0xD9, 7): ("stcw", "cw"), (0xDD, 0): ("ld", "m64"), (0xDD, 2): ("st", "m64"), (0xDD, 3): ("stp", "m64"),
             (0xDB, 0): ("ld", "mi32"), (0xDB, 2): ("st", "mi32"), (0xDB, 3): ("stp", "mi32"),
             (0xDF, 0): ("ld", "mi16"), (0xDF, 3): ("stp", "mi16"), (0xDF, 5): ("ld", "mi64"),
             (0xDF, 7): ("stp", "mi64"), (0xDB, 5): ("ld", "m80"), (0xDB, 7): ("stp", "m80"),
             (0xDD, 7): ("stsw", "cw")}[(op, reg)]
        return t[0], t[1], 0
    if op == 0xD8:
        return ar[reg], "r0", rm
    if op == 0xDC:
        return {0: "add", 1: "mul", 4: "subr", 5: "sub", 6: "divr", 7: "div"}[reg], "ri", rm
    if op == 0xDE:
        if m == 0xD9:
            return "compp", "r", 1
        return {0: "add", 1: "mul", 4: "subr", 5: "sub", 6: "divr", 7: "div"}[reg], "rip", rm
    if op == 0xD9:
        if reg == 0:
            return "ld", "r", rm
        if reg == 1:
            return "xch", "r", rm
        return {0xE0: "chs", 0xE1: "abs", 0xE4: "tst", 0xE8: "1", 0xEE: "z", 0xFC: "rndint", 0xFD: "scale",
                0xFE: "sin", 0xFF: "cos", 0xF0: "f2xm1", 0xF1: "yl2x", 0xFA: "sqrt", 0xF3: "patan",
                0xEB: "ldpi"}[m], "", 0
    if op == 0xDD:
        return {2: "st", 3: "stp", 4: "ucom", 5: "ucomp"}[reg], "r", rm
    if op == 0xDB:
        return {5: "comi", 6: "comi"}[reg], "r", rm
    if op == 0xDF:
        if m == 0xE0:
            return "stsw", "", 0
        return {5: "comip", 6: "comip"}[reg], "r", rm
    if op == 0xDA and m == 0xE9:
        return "compp", "r", 1
    raise NotImplementedError(f"x87 {i.mnemonic} {i.op_str} @ {i.address:#x}")


def x87_effect(i):
    """(do sau toi thieu can, thay doi do sau)"""
    n, f, r = x87dec(i)
    if n in ("ld", "1", "z", "ldpi"):
        return (r + 1 if f == "r" else 0), 1
    if n == "stp":
        return max(1, r + 1 if f == "r" else 1), -1
    if n == "st":
        return (r + 1 if f == "r" else 1), 0
    if n in ("ldcw", "stcw", "stsw"):
        return 0, 0
    if n == "xch":
        return r + 1, 0
    if n in ("add", "mul", "sub", "subr", "div", "divr"):
        if f in ("r0", "ri"):
            return r + 1, 0
        if f == "rip":
            return r + 1, -1
        return 1, 0
    if n in ("com", "ucom"):
        return (r + 1 if f in ("r", "r0") else 1), 0
    if n in ("comp", "ucomp", "comip"):
        return (r + 1 if f in ("r", "r0") else 1), -1
    if n == "compp":
        return 2, -2
    if n == "comi":
        return r + 1, 0
    if n in ("yl2x", "patan"):
        return 2, -1
    if n == "scale":
        return 2, 0
    return 1, 0


FLD_M = ("fld", "fadd", "fsub", "fmul", "fdiv", "fcomp", "fcom", "fdivr", "fsubr", "movss", "comiss", "ucomiss", "subss")


class Fn:
    """Phan tich mot ham. at[addr] = (do cao stack dword, do sau x87); ncall[addr] = (pop dword, n doi so, st0?)."""

    def __init__(self, va, rec=0, lim=600, hint=None):
        self.va, self.rec, self.lim = va, rec, lim
        self.hint = hint or {}
        self.ins = walk(va)
        self.tables = tables(va)
        self.addrs = sorted(self.ins)
        self.ret_d, self.argread, self.warn, self.at = None, {}, [], {}
        self.pop = callee_pop(va)
        self.solve()

    def solve(self):
        seen, tries, best = set(), 0, None
        stack = [(dict(self.hint), {}, {})]
        while stack and tries < self.lim:
            icn, st0, und = stack.pop()
            key = (tuple(sorted(icn.items())), tuple(sorted(st0.items())), tuple(sorted(und.items())))
            if key in seen:
                continue
            seen.add(key)
            tries += 1
            self.f_icn, self.f_st0, self.f_und = icn, st0, und
            try:
                self.sim()
                self.ok = True
                for a in sorted(und):
                    self.warn.append(f"{a:#x}: co duong toi ret voi x87 thieu 1 (ham khong dat ST0) -> st0 tra ve "
                                     "khong xac dinh tren duong do (exe: thanh ghi rong)")
                return
            except Conflict as c:
                best = best or c
                cands = []
                if c.kind == "sp":
                    for lst, sgn in ((c.path, 1), (c.path2, -1)):
                        for a in lst or []:
                            if a in self.icn:
                                n = self.icn[a] + sgn * c.delta
                                if 0 <= n <= 24 and n != self.icn[a]:
                                    cands.append(({**icn, a: n}, st0, und))
                else:
                    # render_rest 11/12: path2 (neu co) xet voi chieu nguoc lai
                    for lst, dl in ((c.path, c.delta), (c.path2 if c.what == "ret x87 khac" else None, 1 - c.delta)):
                        for a in lst or []:
                            if a in st0:
                                continue
                            if dl <= 0 and not self.st0.get(a):
                                cands.append((icn, {**st0, a: True}, und))
                            elif dl > 0 and self.st0.get(a):
                                cands.append((icn, {**st0, a: False}, und))
                cands = cands[:8]
                if c.und is not None and not cands:   # fix6: chi khi khong con ung vien nao khac (xem _undef_tail)
                    cands.append((icn, st0, {**und, c.at: c.und}))
                for x in reversed(cands):
                    stack.append(x)
        self.ok = False
        raise best

    def call_info(self, a, i, st):
        """(pop dword, n doi so, st0?, dich)"""
        op = i.operands[0]
        if op.type == IMM:
            t = op.imm & 0xFFFFFFFF
            if t in X87CRT:
                return 0, 0, None, t
            p = callee_pop(t) // 4
            if iat_thunk(t):   # L 12/12: import chua doi chieu so doi so -> khong doan
                raise RuntimeError(f"import thunk {t:#x}: so doi so chua co trong IAT_ARGS (doi chieu chu ky roi them)")
            if False:      # L 12/12: (cu) doan so doi so thunk IAT tu lenh push -> thay bang IAT_ARGS
                p = self.f_icn.get(a, self._guess(st))
                self.icn[a] = p
            n = p if p else self.cdecl_args(t, st)
            s = self.f_st0[a] if a in self.f_st0 else callee_st0(t, self.rec + 1)
            return p, n, s, t
        if op.type == MEM and op.mem.base == 0 and op.mem.index == 0 and (op.mem.disp & 0xFFFFFFFF) in IAT_ARGS:
            n = IAT_ARGS[op.mem.disp & 0xFFFFFFFF]
            return n, n, False, None
        n = self.f_icn.get(a)
        if n is None:
            n = self._guess(st)
        self.icn[a] = n
        return n, n, self.f_st0.get(a, False), None

    def _guess(self, st):
        n = 0
        for t in reversed(st.stk):
            if t[0] != "p":
                break
            n += 1
        return min(n, 16)

    def cdecl_args(self, t, st):
        avail = self._guess(st)
        if avail == 0:
            return 0
        # L 12/12 (heap root cause): cdecl -> pass EVERY pending push. callee_nargs is only a lower bound (a jmp thunk such
        # as operator_new 0xBF55BE analysed to 0 and min() dropped the size: operator_new / free got garbage from the real
        # stack). Extra copies are harmless: the call thunk restores ESP and the stack model pops by p, not n.
        return avail

    def sim(self):
        self.icn, self.st0, self.at, self.ncall, self.argread = {}, {}, {}, {}, {}
        self.ret_d = None
        work = [(self.va, State([], 0, None, {"ebx", "esi", "edi", "ebp"}, (), True))]
        first = {}

        def rp(p):
            return list(reversed(p))
        while work:
            a, st = work.pop()
            while a in self.ins:
                h = len(st.stk)
                if a in self.f_und and st.d == self.f_und[a] - 1:
                    st.d += 1        # fix6: o ST0 "khong xac dinh" (duong nay khong dat gia tri tra ve)
                if a in first:
                    f = first[a]
                    if f.d != st.d:
                        lo = st if st.d < f.d else f
                        c = Conflict("x87 merge", a, 0, rp(lo.path), None, "x87")
                        if max(f.d, st.d) == 1 and abs(f.d - st.d) == 1 and self._undef_tail(a):
                            c.und = 1
                        raise c
                    if len(f.stk) != h:
                        raise Conflict("stack merge", a, h - len(f.stk), rp(st.path), rp(f.path))
                    break
                first[a] = st.copy()
                self.at[a] = (h, st.d)
                i = self.ins[a]
                m = i.mnemonic
                nxt = a + i.size
                self._args(i, st)
                if m in ("ret", "retn"):
                    if st.stk:
                        raise Conflict("ret du stack", a, len(st.stk), rp(st.path))
                    if st.d not in (0, 1):
                        raise Conflict("ret x87", a, 1, rp(st.path), None, "x87")
                    if self.ret_d is None:
                        self.ret_d = st.d
                        self.ret_path = st.path
                    elif self.ret_d != st.d:
                        # render_rest 11/12: path2 = duong toi ret dau tien (vd ham con tra ST0 qua vcall chi nam o do)
                        raise Conflict("ret x87 khac", a, 1 if st.d > self.ret_d else 0, rp(st.path),
                                       rp(getattr(self, "ret_path", ())), "x87")
                    break
                if m == "jmp":
                    op = i.operands[0]
                    if op.type == IMM and op.imm in self.ins:
                        a = op.imm
                        continue
                    if a in self.tables:      # render_rest: bang nhay, moi dich cung trang thai stack/x87
                        for tg in self.tables[a]:
                            work.append((tg, st.copy()))
                        break
                    if st.stk:
                        raise Conflict("jmp du stack", a, len(st.stk), rp(st.path))
                    if op.type == IMM and self.ret_d is None:
                        self.ret_d = 1 if callee_st0(op.imm, self.rec + 1) else 0
                    break
                if m.startswith("j"):
                    st.pro = False
                    work.append((i.operands[0].imm, st.copy()))
                    a = nxt
                    continue
                if m == "int3":
                    break
                self._step(a, i, st)
                a = nxt

    def _undef_tail(self, a):
        """fix6: tu a chay thang toi ret, khong lenh x87/call/nhanh -> mot duong toi day voi x87 thieu 1 la ham
        tra float ma duong do khong dat ST0 (UB trong nguon; MSVC khong sinh gi). Vd 0xb0c8bd je 0xb0ca34
        (BSP_ParticleState_AdvanceTextureFrame): 0xb0ca34 pop esi; add esp, 0x10; ret - cac duong khac fld truoc ret;
        ca 3 noi goi (0xb06d83, 0xb08351, 0xb09884) deu 'fstp st(0)' bo ket qua."""
        for _ in range(16):
            i = self.ins.get(a)
            if i is None:
                return False
            m = i.mnemonic
            if m in ("ret", "retn"):
                return True
            if m.startswith("f") or m.startswith("j") or m in ("call", "int3"):
                return False
            a += i.size
        return False

    def _args(self, i, st):
        for op in i.operands:
            if op.type == MEM and op.mem.base and not op.mem.index:
                b = i.reg_name(op.mem.base)
                if b == "esp":
                    off = -4 * len(st.stk) + op.mem.disp
                elif b == "ebp" and st.ebp is not None and "ebp" in st.clean:
                    # fix6: chi khi ebp con la con tro khung (khung can 8 dung ebp lam thanh ghi thuong sau
                    # "push ebp", vd 0x80250f fstp [ebp+0x10] trong BSP_RainEmitter_Build la bo nho heap)
                    off = -4 * st.ebp + op.mem.disp
                else:
                    continue
                if 4 <= off < 0x80:
                    m = i.mnemonic
                    k = "f" if m in FLD_M else ("b" if op.size == 1 else ("a" if m == "lea" else "d"))
                    if m in ("fstp", "fst"):
                        k = "w"
                    self.argread.setdefault(off // 4 - 1, set()).add(k)
                    if m != 'lea':
                        for w8 in range(4, op.size, 4):   # L 12/12: an 8-byte double is two argument words (0xBFA7B0 lost its high half)
                            self.argread.setdefault((off + w8) // 4 - 1, set()).add(k)

    def _popn(self, st, n, a, what):
        for _ in range(n):
            if not st.stk or st.stk[-1][0] == "s":
                raise Conflict(what, a, -1, list(reversed(st.path)))
            st.stk.pop()

    def _step(self, a, i, st):
        m = i.mnemonic
        ops = i.operands
        rp = list(reversed(st.path))
        if m == "push":
            if ops[0].type == REG and i.reg_name(ops[0].reg) in st.clean:
                st.stk.append(("s", i.reg_name(ops[0].reg)))
            else:
                st.stk.append(("p", a))
            return
        if m == "pop":
            if not st.stk:
                raise Conflict("pop rong", a, -1, rp)
            r = i.reg_name(ops[0].reg) if ops[0].type == REG else None
            t = st.stk[-1]
            if r in ("ebx", "esi", "edi", "ebp"):
                pos = [k for k, x in enumerate(st.stk) if x == ("s", r)]
                if pos and pos[-1] != len(st.stk) - 1:
                    raise Conflict("pop lech", a, len(st.stk) - 1 - pos[-1], rp)
                if not pos and t[0] == "s":
                    raise Conflict("pop sai", a, -1, rp)
                if pos:
                    st.clean.add(r)
            elif t[0] == "s":
                raise Conflict("pop thanh ghi luu", a, -1, rp)
            st.stk.pop()
            return
        if m == "call":
            p, n, s, t = self.call_info(a, i, st)
            st.pro = False
            if t in X87CRT:
                need = X87CRT_NEED.get(t, 1)
                if st.d < need:
                    raise Conflict("x87 thieu", a, 0, rp, None, "x87")
                st.d += X87CRT_DD.get(t, 0)
                self.ncall[a] = (0, 0, False)
                return
            self._popn(st, p, a, "call")
            self.st0[a] = bool(s)
            if s:
                st.d += 1
            self.ncall[a] = (p, n, bool(s))
            st.path = st.path + (a,)
            return
        if ops and ops[0].type == REG and i.reg_name(ops[0].reg) == "esp":
            if m in ("add", "sub") and ops[1].type == IMM:
                n = ops[1].imm & 0xFFFFFFFF
                if n >= 0x80000000:
                    n -= 1 << 32
                if m == "sub":
                    n = -n
                if n >= 0:
                    self._popn(st, n // 4, a, "add esp")
                else:
                    st.stk.extend([("l" if st.pro else "p", a)] * (-n // 4))
                return
            if m == "and":
                return
            if m == "mov" and ops[1].type == REG and i.reg_name(ops[1].reg) == "ebp" and st.ebp is not None:
                del st.stk[st.ebp:]
                return
            if m == "lea":
                mm = ops[1].mem
                b = i.reg_name(mm.base)
                if b == "esp":
                    if mm.disp > 0:
                        self._popn(st, mm.disp // 4, a, "lea esp")
                    elif mm.disp < 0:
                        st.stk.extend([("p", a)] * (-mm.disp // 4))
                    return
                if b == "ebp" and st.ebp is not None:
                    del st.stk[st.ebp - mm.disp // 4:]
                    return
            raise NotImplementedError(f"esp: {m} {i.op_str} @ {a:#x}")
        if m == "mov" and ops[0].type == REG and i.reg_name(ops[0].reg) == "ebp" and ops[1].type == REG \
                and i.reg_name(ops[1].reg) == "esp":
            st.ebp = len(st.stk)
            # fix6: ebp = con tro khung -> "push ebp" ngay sau (khung can 8: push ebp; mov ebp, esp; and esp, -8;
            # ...; push ebx; push ebp; ...; pop ebp; pop ebx; mov esp, ebp; pop ebp - vd 0x8023d2/0x803316) la LUU
            # thanh ghi, khong phai doi so. Truoc: discard -> push ebp thanh "p" -> "pop lech".
            st.clean.add("ebp")
            return
        if m == "leave":
            del st.stk[st.ebp:]
            st.stk.pop()
            st.clean.add("ebp")
            return
        if m == "mov" and "fs:[0]" in i.op_str.replace(" ", "") and st.pro and ops[0].type == MEM:
            st.stk = [("l", x[1]) if x[0] == "p" else x for x in st.stk]
        if m.startswith("f"):
            need, dd = x87_effect(i)
            if st.d < need:
                raise Conflict("x87 thieu", a, 0, rp, None, "x87")
            st.d += dd
            if st.d > 8:
                raise Conflict("x87 tran", a, 1, rp, None, "x87")
            return
        try:
            _, w = i.regs_access()
            for r in w:
                fr = full_reg(i.reg_name(r))
                if fr:
                    st.clean.discard(fr)
        except capstone.CsError:
            pass


_fnq, _st0 = {}, {}
UNSOLVED = set()


def callee_fn(t, rec):
    if t not in _fnq:
        _fnq[t] = None
        if rec <= 5:
            try:
                _fnq[t] = Fn(t, rec=rec, lim=40)
            except Exception:
                UNSOLVED.add(t)
    return _fnq[t]


def callee_st0(t, rec):
    f = callee_fn(t, rec)
    return bool(f and f.ret_d == 1)


def jmp_thunk_target(t):
    """L 12/12: follow one-instruction `jmp rel32` thunks (operator_new 0xBF55BE -> 0xBF681B, ...) to the real body."""
    for _ in range(4):
        try:
            i = walk(t).get(t)
        except Exception:
            return t
        if i is None or i.mnemonic != "jmp" or not i.operands or i.operands[0].type != IMM:
            return t
        t = i.operands[0].imm & 0xFFFFFFFF
    return t


def callee_nargs(t, rec):
    t = jmp_thunk_target(t)
    f = callee_fn(t, rec)
    if not f:
        return None
    return max(f.argread) + 1 if f.argread else 0


def regs_in(t):
    """thanh ghi doc truoc khi ghi o dau ham t."""
    ins = walk(t)
    out, wr = set(), {"esp"}
    a = t
    for _ in range(40):
        i = ins.get(a)
        if i is None:
            break
        m = i.mnemonic
        try:
            rd, w = i.regs_access()
        except capstone.CsError:
            break
        ops = i.operands
        if m in ("xor", "sub", "sbb", "xorps") and len(ops) == 2 and ops[0].type == REG and \
                ops[1].type == REG and ops[0].reg == ops[1].reg:
            rd = []
        rs = {full_reg(i.reg_name(r)) or (i.reg_name(r) if i.reg_name(r).startswith("xmm") else None) for r in rd}
        if m == "push" and ops[0].type == REG:   # L 12/12: push ebx/esi/edi/ebp = save; push eax/ecx/edx = a real read (arg pass)
            rs = {r for r in rs if r in ("eax", "ecx", "edx")}
        if m == "or" and ops[1].type == IMM and ops[1].imm in (-1, 0xFFFFFFFF):
            rs = set()
        if m in ("cvtsi2ss", "movss") and ops[0].type == REG:
            rs -= {i.reg_name(ops[0].reg)}
        out |= {r for r in rs if r and r not in wr}
        for r in w:
            n = i.reg_name(r)
            wr.add(full_reg(n) or n)
        if m in ("call", "ret", "jmp") or m.startswith("j"):
            break
        a += i.size
    return out


def clobber_check(fn):
    """doc ecx/edx/xmm sau call ma chua ghi lai (dau hieu quy uoc rieng cua LTCG)."""
    bad = []
    ins = fn.ins
    for a in fn.addrs:
        i = ins[a]
        if i.mnemonic != "call":
            continue
        t = i.operands[0].imm if i.operands[0].type == IMM else None
        pend = {"ecx", "edx"} | {f"xmm{k}" for k in range(8)}
        b, steps = a + i.size, 0
        while b in ins and steps < 25 and pend:
            j = ins[b]
            m = j.mnemonic
            if m in ("call", "ret") or m.startswith("j"):
                break
            try:
                rd, w = j.regs_access()
            except capstone.CsError:
                break
            rs = {full_reg(j.reg_name(r)) or j.reg_name(r) for r in rd}
            o = j.operands
            if m == "push" and j.op_str in ("ecx", "edx"):
                rs = set()
            if m in ("xor", "xorps", "sbb") and len(o) == 2 and o[1].type == REG and o[0].reg == o[1].reg:
                rs = set()
            if m in ("movss", "cvtsi2ss") and o[0].type == REG:
                rs -= {j.reg_name(o[0].reg)}
            if m == "or" and o[1].type == IMM and o[1].imm in (-1, 0xFFFFFFFF):
                rs = set()
            for r in sorted(rs & pend):
                bad.append(f"{b:#x} doc {r} sau call {a:#x}->{hex(t) if t else '?'}")
            ws = {full_reg(j.reg_name(r)) or j.reg_name(r) for r in w}
            pend -= ws | rs
            b += j.size
            steps += 1
    return bad


def frame_need(fn):
    h = max((x[0] for x in fn.at.values()), default=0) * 4
    return h + 64


# L 12/12: our asm patch helpers in bsp_hybrid.exe .ultra/.ultra2 (not mapped by walk); read by hand from the exe:
# 0x1251940 pushal..popal; xor eax,eax; ret 8 -> eax.  0x12519E0 push/pop ecx,edx,flags -> none.
# 0x122F4BE push eax/pop eax -> none.  0x122F5E7 pushal..popal; ret 0xC -> none.  (Addresses exist only in the hybrid exe.)
_PATCH_WRITES = {0x1251940: {"eax"}, 0x12519E0: set(), 0x122F4BE: set(), 0x122F5E7: set()}
_cw_memo = {}


def callee_writes(t, depth=0, stack=()):
    """L 12/12 (2nd lifter bug): {'eax','edx'} the callee t may write, transitively (own instructions, direct callees, tail
    jumps); indirect / unknown = both. The lifter emits eax = r.eax / edx = r.edx after a call only for these: the call
    thunk enters with eax = target and edx = 0, and MSVC whole-program code keeps eax / edx live across callees that do not
    touch them (effect 0xB000A0 across 0xAFFCB0 -> wild write)."""
    full = {"al": "eax", "ah": "eax", "ax": "eax", "eax": "eax", "dl": "edx", "dh": "edx", "dx": "edx", "edx": "edx"}
    if t in _PATCH_WRITES:
        return set(_PATCH_WRITES[t])
    if t in _cw_memo:
        return _cw_memo[t]
    if t is None or depth > 12 or t in stack:
        return {"eax", "edx"}
    try:
        ins = walk(t)
    except Exception:
        return {"eax", "edx"}
    if not ins:
        return {"eax", "edx"}
    w = set()
    jt = globals().get("JT", {})
    for a, i in ins.items():
        m = i.mnemonic
        op0 = i.operands[0] if i.operands else None
        if m == "call":
            w |= {"eax", "edx"} if op0 is None or op0.type != IMM else callee_writes(op0.imm & 0xFFFFFFFF, depth + 1, stack + (t,))
            continue
        if m == "jmp" and op0 is not None:
            if op0.type == IMM and (op0.imm & 0xFFFFFFFF) not in ins:
                w |= callee_writes(op0.imm & 0xFFFFFFFF, depth + 1, stack + (t,))
                continue
            if op0.type != IMM and a not in jt:
                w |= {"eax", "edx"}
                continue
        if m.startswith("cmpxchg"):   # capstone reports no implicit write: cmpxchg loads eax on failure, 8b edx:eax
            w |= {"eax", "edx"} if m == "cmpxchg8b" else {"eax"}
        try:
            _, wr = i.regs_access()
        except Exception:
            w |= {"eax", "edx"}
            continue
        for r in wr:
            n = full.get(i.reg_name(r))
            if n:
                w.add(n)
        if w >= {"eax", "edx"}:
            break
    _cw_memo[t] = w
    return w
