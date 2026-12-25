# subst_own.py : single lines of my modules (runs after subst_guestfn.py)
def own_post(rel,s):
    if rel.endswith('driven_gate.h'): return s.replace('x32::GuestFn<x32::CC_CDECL, int(uint32_t self)>','int(*)(uint32_t self)')          # our own host function
    if rel.endswith('fast_lists.h'):
        s,k=re.subn(r'(?:typedef\s+u32\s*\(\s*(?:__cdecl)?\s*\*\s*Getter\s*\)\s*\(\s*(?:void)?\s*\)|using\s+Getter\s*=\s*u32\s*\(\s*(?:__cdecl)?\s*\*\s*\)\s*\(\s*(?:void)?\s*\))\s*;','using Getter = x32::GuestFn<x32::CC_CDECL, u32()>;',s); return re.sub(r'u32\s*\(__cdecl\*\s*(\w+)\)\(\)',r'x32::GuestFn<x32::CC_CDECL, u32()> \1',s)
    if rel.endswith('fast_lists.cpp'): return s.replace('reinterpret_cast<Getter>(static_cast<uintptr_t>(va))','Getter(va)')
    return s
POST+=[own_post]
_asm=lambda first,last:r'__asm \{[^{}]*?'+first+r'[^{}]*?'+last+r'[^{}]*?\}'
SUBST += [
 # last functions of the exe (modules/b8): the few asm calls with arguments in unusual registers
 ('b8\\b8_entry.cpp',_asm('mov esi, tm','call eax'),'{ const u32 a_[1] = {0}; u32 e_, d_; double s_; int l_; x32::asm_call(0xC37690, 0, 0, x32::Regs{0xC37690, 0, tm}, a_, 1, 1, e_, d_, s_, l_); }'),
 ('b8\\b8_entry.cpp',_asm('mov ebx, out','call eax'),'{ u32 e_, d_; double s_; int l_; x32::asm_call(0x8C9350, arg, 0, x32::Regs{0x8C9350, A(out)}, nullptr, 0, 1, e_, d_, s_, l_); }'),
 ('b8\\b8_entry.cpp',r'__declspec\(naked\) void f403CE0\(\) \{.*?\n\}','void f403CE0() {}\nstatic void g403CE0(x32::Cpu& c) { const u32 cx = c.ecx, dx = c.edx, sp = c.esp; c.eax = C403CE0(c.esi, M(sp + 4)); c.ecx = cx; c.edx = dx; c.esp = sp + 8; }\nstatic const bool r403CE0 = (x32::reg_fn("b8", 0x403CE0, g403CE0, "DYN_Shape_UpdateWorldAabb"), true);'),
 ('b8\\b8_entry2.cpp',r'__declspec\(naked\) double __cdecl ExeLog\(double\) \{ __asm \{.*?\n\} \}','double ExeLog(double v) { return x32::asm_crt(0xBFA910, v); }'),
 ('b8\\b8_patched.cpp',_asm('mov eax, cmd','call ecx'),'{ u32 e_, d_; double s_; int l_; x32::asm_call(0x12519E0, 0, 0, x32::Regs{cmd}, nullptr, 0, 1, e_, d_, s_, l_); }'),
 ('b8\\b8_ported.cpp',r'__declspec\(naked\) void fC38F90\(\) \{.*?\n\}','void fC38F90() {}\nstatic void gC38F90(x32::Cpu& c) { const u32 ax = c.eax, cx = c.ecx, dx = c.edx, sp = c.esp; C38F90Body(c.ebx, M(sp + 4)); c.eax = ax; c.ecx = cx; c.edx = dx; c.esp = sp + 8; }\nstatic const bool rC38F90 = (x32::reg_fn("b8", 0xC38F90, gC38F90, "ConvexHull_SpliceBackToBack"), true);'),
]

# ---- dll\features and single hooks: call sites become whole functions, trampolines become core_va, vtables have 4-byte slots
VOWN=('features\\gunbot.cpp','features\\coord.cpp','features\\actuator.cpp','features\\subai.cpp','hook\\sensorshadow.cpp','hook\\shipdrive.cpp','adapter32\\gun_choice.cpp')
def own_vt(rel,s):
    if not rel.endswith(VOWN): return s
    s=re.sub(r'\(\*reinterpret_cast<void\s*(?:\*\*\*|\* const\* const\*)>\((\*?\w+)\)\)\[',r'x32::vtab(\1)[',s)
    s=re.sub(r'void\s*\*\*\s*(\w+) = \*reinterpret_cast<void\*\*\*>\((\w+)\);',r'const x32::P4* \1 = x32::vtab(\2);',s)
    s=re.sub(r'\*reinterpret_cast<(?:void\* const\*|uint8_t\*\*|uint8_t\* const\*|void\*\*)>\(',r'*reinterpret_cast<const x32::P4*>(',s)
    return s
def own_core(rel,s):                                                      # the function we stand in front of: the translated one
    if not rel.endswith(VOWN): return s
    return re.sub(r'(const auto (?:ScoreOrig|BetterOrig|TriggerOrig|EngageOrig|AttackOrig|AirOrig|CrushOrig|Gate) = x32::fn_cast<\w+>)\((\w+)\)',r'\1(x32::core_va(static_cast<x32::u32>(\2)))',s)
POST+=[own_vt,own_core]
_HF='namespace ultra { bool HookFn(const char* name, uintptr_t at, const uint8_t* orig, size_t len, x32::Fn fn); }\n'
def _ret(w): return (r'bool Retarget\(uintptr_t site, (?:uintptr_t expect, )?const void\* hook\) \{.*?\n\}','bool Retarget(uintptr_t%s, const void* hook) { HookJmp("%s", %s, nullptr, 0, hook); return true; }'%((', uintptr_t expect' if w!='actuator' else ''),w,'expect' if w!='actuator' else 'kChanStep'))
SUBST += [
 ('features\\gunbot.cpp',*_ret('gunbot')),('features\\coord.cpp',*_ret('coord')),('features\\actuator.cpp',*_ret('actuator')),('features\\subai.cpp',*_ret('subai')),
 ('features\\gunbot.cpp',r'(?m)^    n \+= Retarget\((?:0x9F5BB4|0x9F5BC1|0x9F5CDE|0x9F5CF9)[^\n]*',''),                 # only the shadow mode watches these calls
 ('features\\coord.cpp',r'(?m)^    n \+= Retarget\((?:0xA2CAED|0xA2CC56)[^\n]*',''),
 ('features\\coord.cpp',r'if \(\*slot == kTick\)','if (false)'),                                                        # counts calls only
 ('features\\subai.cpp',r'if \(IniInt\("subai", "dive", 1\)\)','if (false)   /* x64: its way back to the exe needs a wrapper inside 936DC0 (HydroSnap); the translated 936DC0 runs */\n    '),
 ('camera_input\\src\\ci_input.h',r'const i32 v = e\.ri\(e\.r32\(j \+ 0x298\) \+ i \* 4\);','const i32 v = kind - 1u < 8u ? e.ri(e.r32(j + 0x298) + i * 4) : 0;   // the exe reads nothing for an empty binding'),
 ('features\\subai.cpp',r'using SettingsFn = uint8_t\* \(\*\)\(\);','using SettingsFn = x32::GuestFn<x32::CC_CDECL, uint8_t*()>;'),
 ('features\\subai.cpp',r'reinterpret_cast<SettingsFn>\(kSettings\)','x32::fn_cast<SettingsFn>(static_cast<x32::u32>(kSettings))'),
 ('features\\actuator.cpp',r'reinterpret_cast<StepFn>\(kChanStep\)','reinterpret_cast<StepFn>(x32::core_va(kChanStep))'),
 ('features\\actuator.cpp',r'__declspec\(naked\) void ChanThunk\(\) \{.*?\n\}',"""void ChanThunk() {}
void ChanGuest(x32::Cpu& c) {
    ChanCtx x{}; const x32::u32 sp = c.esp, ax = c.eax, cx = c.ecx, dx = c.edx; float dt; memcpy(&dt, x32::gp(sp + 4), 4);
    const int k = ChanDecide(reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(cx)), &x, dt, ax);
    c.ecx = cx; c.edx = dx;
    if (!k) { c.eax = x.eaxOut; c.esp = sp + 8; return; }
    c.eax = ax;
    if (k == 1) { stock_007DE1E0(c); return; }                               // a number the quick sum does not take
    x32::core_fn(kChanStep)(c);                                              // check_every: the exe, to compare with
    const x32::Cpu keep = c; ChanCheck(&x, c.eax); c.eax = keep.eax; c.ecx = keep.ecx; c.edx = keep.edx;
}"""),
 ('features\\actuator.cpp',r'for \(uintptr_t s : sites\) n \+= Retarget\(s, hook\) \? 1 : 0;','if (g_replace) n = HookFn("actuator", kChanStep, nullptr, 0, &ChanGuest) ? 3 : 0; else for (uintptr_t s : sites) n += Retarget(s, hook) ? 1 : 0;'),
 ('features\\actuator.cpp',r'^','#include "clean.h"\n#include "own/shared/stock.h"\n'+_HF),
 ('features\\coord.cpp',r'__declspec\(naked\) bool __fastcall BalancePositive\(.*?\n\}','bool BalancePositive(const float* mid, int flag) { x32::u32 e, d; double s; x32::s32 l; x32::asm_call(0xA01230, (x32::u32)(uintptr_t)mid, (x32::u32)flag, x32::Regs{0xA01230}, nullptr, 0, 2, e, d, s, l); return !(0.0 >= s); }'),
 ('features\\coord.cpp',r'__declspec\(naked\) bool __fastcall RollAbove\(.*?\n\}','bool RollAbove(const float* thr) { x32::u32 e, d; double s; x32::s32 l; x32::asm_call(0xBD2F40, 1, 0, x32::Regs{0xBD2F40}, nullptr, 0, 2, e, d, s, l); return s > static_cast<double>(*thr); }'),
 ('hook\\sensorshadow.cpp',r'static_assert\(sizeof\(void\*\) == 4[^\n]*',''),('hook\\sensorshadow.cpp',r'static_assert\(sizeof\(SensCtx\) <= 64[^\n]*',''),
 ('hook\\sensorshadow.cpp',r'__asm \{\s*fld y\s*fld x\s*mov eax, kAtan2Crt.*?\}','{ x32::u32 e = 0; r = static_cast<float>(x32::asm_call_x87(static_cast<x32::u32>(kAtan2Crt), y, x)); (void)e; }'),
 ('hook\\sensorshadow.cpp',r'__declspec\(naked\) void EvalThunk\(\) \{.*?\n\}',"""void EvalGuest(x32::Cpu& c) {
    SensCtx x{}; const x32::u32 sp = c.esp, ax = c.eax, cx = c.ecx, dx = c.edx; float scale; memcpy(&scale, x32::gp(sp + 8), 4);
    const int k = SensDecide((uint8_t*)(uintptr_t)cx, (uint8_t*)(uintptr_t)dx, x32::m32(sp + 4), scale, (float*)(uintptr_t)x32::m32(sp + 12), &x);
    if (!k) { c.eax = x.eax; c.ecx = x.ecx; c.edx = x.edx; c.esp = sp + 16; return; }
    c.eax = ax; c.ecx = cx; c.edx = dx; x32::core_fn(static_cast<x32::u32>(kEval))(c);
    if (k == 2) { const uint32_t regs[3] = {c.edx, c.ecx, c.eax}; SensCheck(&x, regs); c.eax = regs[2]; c.ecx = regs[1]; c.edx = regs[0]; }
}"""),
 ('hook\\sensorshadow.cpp',r'HookJmp\("sensor", kEval, kOrig, sizeof kOrig, reinterpret_cast<const void\*>\(&EvalThunk\)\)','HookFn("sensor", kEval, kOrig, sizeof kOrig, &EvalGuest)'),
 ('hook\\sensorshadow.cpp',r'g_tramp = reinterpret_cast<EvalFn>\(t\);','g_tramp = reinterpret_cast<EvalFn>(x32::core_va(static_cast<x32::u32>(kEval)));'),
 ('hook\\sensorshadow.cpp',r'^','#include "clean.h"\n'+_HF),
 ('hook\\shipdrive.cpp',r'static_assert\(sizeof\(void\*\) == 4[^\n]*',''),
 ('hook\\shipdrive.cpp',r'g_tramp = reinterpret_cast<DriveFn>\(t\);','g_tramp = reinterpret_cast<DriveFn>(x32::core_va(static_cast<x32::u32>(kDrive)));'),
]

SUBST += [
 # last46 / last3: no shim entries, no trampolines of x86 bytes: the body itself, and the translated function as the way back
 ('features\\last46_g3.h',r'using UploadFn = void\(__fastcall\*\)\(u32, u32, u32, u32, u32\);','using UploadFn = void(*)(u32, u32, u32, u32, u32);'),
 ('features\\last46_g3.h',r'else reinterpret_cast<UploadFn>\(static_cast<uintptr_t>\(t\)\)\(ren, data, 0, data, n\);','else x32::fn_cast<x32::GuestFn<x32::CC_FASTCALL, void(u32, u32, u32, u32, u32)>>(t)(ren, data, 0, data, n);'),
]
for _f in ('features\\last46.cpp','features\\last3.cpp'):
    SUBST += [(_f,r'u32 MakeTramp\(const Row& r\) \{.*?\n\}','u32 MakeTramp(const Row& r) { return x32::core_va(r.va); }'),
              (_f,r'uint8_t\* MakeShim\(int i\) \{.*?\n\}','uint8_t* MakeShim(int) { return nullptr; }'),
              (_f,r'const void\* target = m == 2 \? static_cast<const void\*>\(MakeShim\(i\)\) : r\.body;','const void* target = r.body;   // x64: no compare entries, the oracle does that')]

SUBST += [('hook\\shipdrive.cpp',r'reinterpret_cast<uintptr_t>\(vt\[0x50 / 4\]\)','vt[0x50 / 4].v')]

# the readable AI library (ai_clean.cpp, ai_clean_flight.cpp): every group on in x64, no older copy to look for, the translated function is what it replaces
def own_ai(rel,s):
    if not rel.endswith('features\\ai_clean.cpp'): return s
    def r(a,b):
        nonlocal s
        s,k=re.subn(a,lambda m:b,s,flags=re.S); assert k==1,(rel,a,k)
    r(r'bool replaceOlderCopy\(uintptr_t va, const char\* name, const void\* function, unsigned stackBytes, volatile long\* calls\) \{.*?\n\}','bool replaceOlderCopy(uintptr_t va, const char* name, const void* function, unsigned, volatile long* calls) {\n    return HookRetarget(name, va, function, calls) || HookJmp(name, va, nullptr, 0, function);\n}')
    r(r'ai64::InstallSwitch\(\);[^\n]*','')
    r(r'IniInt\("ai_clean", s->key, 0\) != 0','true')
    return s
POST+=[own_ai]
# the return address / stack arguments of the caller are on the GUEST stack (the adapter leaves esp at the entry value while ours runs)
def own_ret(rel,s):
    if not rel.startswith('modules\\'): return s
    s=s.replace('(const u32*)_AddressOfReturnAddress() + 1','(const u32*)x32::gp(x32::cur()->esp) + 1')
    return re.sub(r'\(u32\)\(uintptr_t\)_ReturnAddress\(\)','x32::m32(x32::cur()->esp)',s)
POST+=[own_ret]
# the Lua table Ultra: a C function given to the game's Lua must be a guest function pointer (lua_fn makes one), and luaL_Reg has 4-byte slots
_LF=r'''using HostC = int(*)(State*);   // our own function
CFunction lua_fn(HostC f);      // luabridge.cpp: guest function pointer for it
struct Reg { x32::Ptr4<const char> name; CFunction func; };   // luaL_Reg'''
SUBST += [
 ('features\\lua51.h',r'struct Reg \{ const char\* name; CFunction func; \};[^\n]*',_LF),
 ('features\\luabridge.h',r'void Add\(const char\* name, lua::CFunction fn\);','void Add(const char* name, lua::HostC fn);'),
 ('features\\luabridge.cpp',r'void Add\(const char\* name, lua::CFunction fn\) \{','void Add(const char* name, lua::HostC fn) {'),
 ('features\\luabridge.cpp',r'g_regs\[g_n\+\+\] = \{name, fn\};\s*g_regs\[g_n\] = \{nullptr, nullptr\};','g_regs[g_n++] = {name, lua::lua_fn(fn)};\n    g_regs[g_n] = {nullptr, nullptr};'),
 ('features\\luabridge.cpp',r'const char\* name, lua::CFunction fn\) \{   // library table','const char* name, lua::HostC fn) {   // library table'),
 ('features\\luabridge.cpp',r'lua::pushcclosure\(L, fn, 0\)','lua::pushcclosure(L, lua::lua_fn(fn), 0)'),
 ('features\\luabridge.cpp',r'\nnamespace ultra::luab \{\r?\nnamespace \{','''
namespace ultra::lua {
static HostC g_host[96]; static CFunction g_guest[96]; static int g_hosts;
template <int K> static void Entry(x32::Cpu& c) { const x32::u32 sp = c.esp; const int r = g_host[K](reinterpret_cast<State*>(static_cast<uintptr_t>(c.ecx))); c.eax = static_cast<x32::u32>(r); c.esp = sp + 4; }
template <int... K> static x32::Fn Pick(int k, std::integer_sequence<int, K...>) { static const x32::Fn all[] = {&Entry<K>...}; return all[k]; }
CFunction lua_fn(HostC f) {
    for (int i = 0; i < g_hosts; ++i) if (g_host[i] == f) return g_guest[i];
    if (g_hosts == 96) { Log("luab: no room for another Lua function"); return g_guest[0]; }
    g_host[g_hosts] = f; return g_guest[g_hosts++] = CFunction(x32::host_fn("lua function", Pick(g_hosts, std::make_integer_sequence<int, 96>())));
}
}
namespace ultra::luab {
namespace {'''),
 ('adapter32\\lua_exe_adapter.h',r'reinterpret_cast<size_t\(__fastcall\*\)','reinterpret_cast<uint32_t(__fastcall*)'),
]
# 17/12 the Lua bridge in the 64-bit game: the luaopen_* reach own/lua64.cpp's luaL_register straight (K3 direct calls), so the 32-bit hook on 0xA6AA00
# never ran: no table Ultra, no sandbox. lua64.cpp now hands every luaL_register to RegisterHook through lua64_register_hook (one path, set at start;
# the sandbox switch is read at the first library, as main.cpp line 149 did: an install line of this module cannot be made, luab::Install returns bool).
SUBST += [
 ('features\\luabridge.cpp',r'#include "luabridge\.h"','#include "luabridge.h"\nextern "C" void (*lua64_register_hook)(void* L, const char* libname, const void* l);   // own/lua64.cpp: called for every luaL_register'),
 ('features\\luabridge.cpp',r'ok = HookJmp\("luab luaL_register", lua::kLuaLRegister, lua::kLuaLRegisterOrig, sizeof lua::kLuaLRegisterOrig,\s*reinterpret_cast<const void\*>\(&RegisterHook\)\);',
  'ok = lua64_register_hook != nullptr;   // x64: set at start (Hook64 below)'),
 ('features\\luabridge.cpp',r'void Sandbox\(\) \{ g_sandbox = true; \}','''void Sandbox() { g_sandbox = true; }
namespace {
void Hook64(void* L, const char* libname, const void* l) {   // x64: own/lua64.cpp calls this for every luaL_register of the game's Lua
    static const bool once = [] {
        if (IniInt("lua", "sandbox", 1)) g_sandbox = true;
        Log("luab: every luaL_register of the 64-bit Lua goes through the bridge (%d Ultra functions); lua sandbox: %s", g_n,
            g_sandbox ? "ON (os.execute, os.exit, io.popen, package.loadlib blocked)" : "off ([lua] sandbox=0)");
        return true;
    }();
    (void)once;
    RegisterHook(static_cast<lua::State*>(L), libname, static_cast<const lua::Reg*>(l));
}
const bool g_hook64 = (lua64_register_hook = &Hook64, true);
}  // namespace'''),
]
# Vehicle teardown releases the wake lock inline.
SUBST += [
 ('unit_entity\\src\\ue_game32.cpp', r'#include "ue_unit.h"', '#include "own/ships/repair_orders.h"\n#include "own/ships/wake.h"\n#include "own/ships/estimate.h"\n#include "own/ships/lever_rates.h"\n#include "ue_unit.h"'),
 ('unit_entity\\src\\ue_game32.cpp', r'l3c_vehicle_base_destruct_81f3a0\(e, s\);', 'l3c_vehicle_base_destruct_81f3a0(e, s); ::ships::endHelm(reinterpret_cast<void*>(static_cast<uintptr_t>(s))); ::ships::endEstimate(reinterpret_cast<void*>(static_cast<uintptr_t>(s))); ::ships::endWake(reinterpret_cast<void*>(static_cast<uintptr_t>(s + 0xBD0)));'),
]

SUBST += [
 ('unit_entity\\src\\ue_l3_c.h', r'f\(0xFD0, 0\);.*?f\(0xFF0, ::game::exe::floatBits\(3.0f\)\);', '::ships::beginEstimate(reinterpret_cast<void*>(static_cast<uintptr_t>(s)));'),
]

SUBST += [
 ('unit_entity\\src\\ue_l3_c.h', r'b0\(0xA74\); b0\(0xA84\); b0\(0xA94\);', '::ships::clearRepairSpots(reinterpret_cast<void*>(static_cast<uintptr_t>(s)));'),
]

SUBST += [
 ('gui\\hud_frame\\unit_row.h', r'#include "../gui_common.h"', '#include "own/ships/repair_orders.h"\n#include "../gui_common.h"'),
 ('gui\\hud_frame\\unit_row.h', r'ship->damageControlOrder', '::ships::vehicleRepair(ship).first'),
]

# Binoculars up or down: the flag of the camera goes to its owner.
SUBST += [
 ('camera_input\\src\\ci_camera.h', r'\{ e\.w8\(m \+ 0x3A0, on\); \}', '{ e.w8(m + 0x3A0, on); ::camera_input::setBinoculars(m, on != 0); }'),
 ('camera_input\\src\\ci_camera.h', r'#pragma once', '#pragma once\n#include "own/camera_input/binoculars.h"'),
]
