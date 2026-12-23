# subst_weapons.py : what the weapon / gun / physics / collision modules need for x64 besides the asm blocks. Registration: clean\x64\*.inc
_END=lambda f:(r'\Z(?!\n)','\n#include "x64/%s.inc"\n'%f)
SUBST += [
 # the permissions of a unit live in the 64-bit owner of its director
 ('physics_port\\src\\phy_port6_e9f1bc0.h',r'\A','#include "own/weapons/director/state/settings.h"\n'),
 ('physics_port\\src\\phy_port6_e9f1bc0.h',r'e\.r8\(WD\(\) \+ 0x220\)','::weapons::director::settingsOf(WD()).artillery'),
 ('physics_port\\src\\phy_port6_e9f1bc0.h',r'e\.r8\(WD\(\) \+ 0x221\)','::weapons::director::settingsOf(WD()).antiAir'),
 ('physics_port\\src\\phy_port6_e9f1bc0.h',r'e\.r8\(WD\(\) \+ 0x222\)','::weapons::director::settingsOf(WD()).torpedoes'),
 ('physics_port\\src\\phy_port6_e9f1bc0.h',r'e\.r8\(WD\(\) \+ 0x223\)','::weapons::director::settingsOf(WD()).depthCharges'),
 ('unit_entity\\src\\ue_l3_c.h',r'\A','#include "own/weapons/director/state/progress.h"\n'),
 ('unit_entity\\src\\ue_l3_c.h',r'e\.w32\(e\.r32\(s \+ 0x738\) \+ 0x40, ::game::exe::floatBits\(3\.0f\)\)','::weapons::director::progressOf(e.r32(s + 0x738)).overrideLock = 3.0f'),
 ('unit_entity\\src\\ue_l3_c.h',r'\A','#include "own/weapons/director/state/orders.h"\n'),
 ('unit_entity\\src\\ue_l3_c.h',r'l3c_ci\(e, kResolve, e\.r32\(s \+ 0x738\) \+ 0x18C, \{\}\)','::game::addressOf(::weapons::director::ordersOf(e.r32(s + 0x738)).override.target.resolve())'),
 ('unit_entity\\src\\ue_l3_c.h',r'e\.r32\(e\.r32\(s \+ 0x738\) \+ \(i \+ 3\) \* 28\)','::weapons::director::ordersOf(e.r32(s + 0x738)).slots[i].order.address'),
 ('unit_entity\\src\\ue_l3_c.h',r'l3c_ci\(e, kResolve, e\.r32\(s \+ 0x738\) \+ i \* 28 \+ 0x58, \{\}\)','::game::addressOf(::weapons::director::ordersOf(e.r32(s + 0x738)).slots[i].target.resolve())'),
 ('physics_port\\src\\phy_port4.h',r'\A','#include "own/weapons/director/state/settings.h"\n'),
 ('physics_port\\src\\phy_port4.h',r'e\.rf\(vc\(e, e\.r32\(s \+ 0x184\), 0x114\) \+ 0x1E4\)','::weapons::director::settingsOf(vc(e, e.r32(s + 0x184), 0x114)).lastShot[5]'),
 ('physics_port\\src\\phy_port4.h',r'e\.rf\(vc\(e, e\.r32\(s \+ 0x184\), 0x114\) \+ 0x1E8\)','::weapons::director::settingsOf(vc(e, e.r32(s + 0x184), 0x114)).lastShot[6]'),
 ('physics_port\\src\\phy_port4.h',r'e\.rf\(vc\(e, e\.r32\(s \+ 0x184\), 0x114\) \+ 0x1EC\)','::weapons::director::settingsOf(vc(e, e.r32(s + 0x184), 0x114)).lastShot[7]'),
 ('lua_cpp\\script_bindings.h',r'\A','#include "own/weapons/director/state/settings.h"\n'),
 ('lua_cpp\\script_bindings.h',r'director->stanceA != 0, b = director->stanceB != 0','::weapons::director::settingsOf(director).mayFire != 0, b = ::weapons::director::settingsOf(director).mayMove != 0'),
 ('lua_cpp\\script_bindings.h',r'director->lastShot\[group\]','::weapons::director::settingsOf(director).lastShot[group]'),
 # The existing destructor releases the shared parts before the native gun ends.
 ('weapon\\src\\weapon_game32.cpp', r'#include "weapon_thunks5.inc"', '#include "own/weapons/gun_owner/gun.h"\n#include "weapon_thunks5.inc"'),
 ('weapon\\src\\weapon_thunks5_g.inc', r'w5g::gun_destruct_72d950\(e, s\);', 'w5g::gun_destruct_72d950(e, s); ::weapons::gun::end(reinterpret_cast<void*>(static_cast<uintptr_t>(s)));'),
 ('guns\\fast\\gun_chain.h',r'static_assert\(sizeof\(Rec\) == 64, "one cache line"\);','static_assert(sizeof(Rec) <= 128);'),
 ('guns\\fast\\gun_chain.h',r'__readfsdword\(0x24\)','static_cast<u32>(__readgsdword(0x48))'),   # thread number in the 64-bit TEB
 # a pointer in guest memory has 4 bytes: At<T*> / Field<T*> give a slot that converts to the pointer
 ('dll\\ultra.h',r'template <class T> inline T& At\(uintptr_t a\) \{[^\n]*','''template <class T> struct Slot4 { uint32_t v;
#ifndef _MSC_VER                                         // g++: `cond ? slot : nullptr` needs nullptr -> Slot4 (MSVC takes it as is); still trivial
    Slot4() = default; Slot4(std::nullptr_t) : v(0) {}
#endif
    operator T() const { return (T)(uintptr_t)v; } T operator->() const { return (T)(uintptr_t)v; } Slot4& operator=(T p) { v = (uint32_t)(uintptr_t)p; return *this; } };
template <class T> inline decltype(auto) At(uintptr_t a) { if constexpr (std::is_pointer_v<T>) return (*reinterpret_cast<Slot4<T>*>(a)); else return (*reinterpret_cast<T*>(a)); }'''),
 ('dll\\ultra.h',r'template <class T> inline T& Field\(const void\* obj, uintptr_t off\) \{[^\n]*','template <class T> inline decltype(auto) Field(const void* obj, uintptr_t off) { return At<T>(reinterpret_cast<uintptr_t>(obj) + off); }'),
 # settings: the ini of the x64 program; the report of the 64-bit helper processes does not exist here
 ('dll\\settings.cpp',r'static const char\* IniPath\(\) \{.*?\n\}','const char* PortIniPath();\nstatic const char* IniPath() { return PortIniPath(); }'),
 ('dll\\settings.cpp',r'static const char\* UserIniPath\(\) \{.*?\n\}','const char* PortUserIniPath();\nstatic const char* UserIniPath() { return PortUserIniPath(); }'),   # 22.12: <home>\\boot\\bsp_user.ini (Options menu)
 ('dll\\settings.cpp',r'#include "lg_breaker_stats.h"[^\n]*','namespace lg { static long g_brTrips, g_brSkips; }'),
 ('dll\\settings.cpp',r'ultra::bspauto::GetSnapshot\(sn\);',''),
 ('dll\\settings.cpp',r'ultra::bspauto::ExceptionCount\(\)','0L'),
 ('dll\\features\\fast_guns.cpp',r'return \*reinterpret_cast<const uint8_t\*>\(va\) == 0xE9;','return ultra::HookIsOurs(va, nullptr);'),
 ('dll\\features\\guns.cpp',*_END('guns')),
 ('dll\\features\\weapon_install.cpp',*_END('weapon')),
 ('dll\\features\\mg_install.cpp',*_END('math_geom')),
 ('dll\\features\\lift_lab.cpp',*_END('lift_lab')),
 ('dll\\ultra.h',r'bool HookIsOurs\(','bool HookFn(const char* name, uintptr_t at, const uint8_t* orig, size_t len, x32::Fn fn);   // x64: f(Cpu&) made by hand\nbool HookIsOurs('),
 ('dll\\features\\weapon64.cpp',*_END('weapon64')),
 # ships
 ('physics\\hook\\shipphys.cpp',r'static_assert\(sizeof\(void\*\) == 4[^\n]*',''),
 ('physics\\hook\\shipphys.cpp',r'void\*\* vt = \*reinterpret_cast<void\*\*\*>\(unit\);','const uint32_t* vt = At<const uint32_t*>(reinterpret_cast<uintptr_t>(unit));'),
 ('physics\\hook\\shipphys.cpp',r'__asm \{\s*fld x\s*mov eax, kAtanCrt\s*call eax\s*fstp r\s*\}','r = static_cast<float>(x32::asm_crt(static_cast<x32::u32>(kAtanCrt), x));'),
 ('physics\\hook\\shipphys.cpp',r'uint8_t\* MakeTrampoline\(\) \{.*?\n\}','x32::u32 MakeTrampoline() { return x32::host_fn("original", x32::core_fn(static_cast<x32::u32>(kHydro))); }'),
 ('physics\\hook\\shipphys.cpp',r'MotionFn MakeTramp\(.*?\n\}','MotionFn MakeTramp(const uint8_t*, size_t, uintptr_t fn) { return MotionFn(x32::host_fn("original", x32::core_fn(static_cast<x32::u32>(fn)))); }'),
 ('physics\\hook\\shipphys.cpp',*_END('shipphys')),
 ('dll\\features\\phy_game32.cpp',r'HookJmpCounted\(nm, h\.va, h\.pro, h\.plen, s, &g_calls\[k\]\)','HookFn(nm, h.va, h.pro, h.plen, GuestOf(k))'),
 ('dll\\features\\phy_game32.cpp',r'void Install\(\) \{','x32::Fn GuestOf(size_t k);   // x64\\physics_port.inc\nvoid Install() {'),
 ('dll\\features\\phy_game32.cpp',*_END('physics_port')),
 ('dll\\features\\phy_game32.cpp',r'#define GEN_THUNK\(NAME, ENTRY, POP\).*?(?=GEN_THUNK\(GenI0)','#define GEN_THUNK(NAME, ENTRY, POP) inline void NAME() {}   // x64\\physics_port.inc does it\n'),
 # damage
 ('collide\\hook\\dmgq.cpp',r'#include "lg_client.h"','#include "x64/lg_client.h"'),
 ('collide\\hook\\dmgq.cpp',r'static_assert\(sizeof\(void\*\) == 4[^\n]*',''),
 ('collide\\hook\\dmgq.cpp',r'void Install\(\) \{\s*const bool shadow = [^\n]*','void GuestHit(x32::Cpu& c);   // x64\\dmgq.inc\nvoid Install() {\n    const bool shadow = false;   // its probes sit in the middle of exe functions'),
 ('collide\\hook\\dmgq.cpp',r'HookJmpCounted\(g_replace \? "dmgq handler replace".*?&g_h\.calls\)','HookFn("collide dmgq handler", kHandle, kOrigHandle, 8, &GuestHit)'),
 ('collide\\hook\\dmgq.cpp',r'h && IniInt\("dmgq64", "enabled", 0\)','false'),
 ('collide\\hook\\dmgq.cpp',*_END('dmgq')),
 # device classes
 ('vehicle_device\\replace\\vdclass_replace.cpp',r'static_assert\(sizeof\(void\*\) == 4[^\n]*',''),
 ('vehicle_device\\replace\\vdclass_replace.cpp',r'#include "vdc_r64.h"[^\n]*','#include "vdc_r64.h"\nnamespace ultra::vdclass { void GuestResolve(x32::Cpu& c); }   // x64\\vdclass.inc'),
 ('vehicle_device\\replace\\vdclass_replace.cpp',r'#define VDR_SAVE.*?__declspec\(naked\) void vdr_ExitThunk\(\) \{.*?\n\}','void vdr_Entry() {}\nvoid vdr_RetStub() {}\nvoid vdr_ExitThunk() {}'),
 ('vehicle_device\\replace\\vdclass_replace.cpp',r'HookJmpCounted\("vdclass replace 443090".*?&g_calls\)','HookFn("vdclass replace 443090", at, kOrigResolve, sizeof kOrigResolve, &::ultra::vdclass::GuestResolve)'),
 ('vehicle_device\\replace\\vdclass_replace.cpp',r'g_verifyEvery = IniInt\("vdclass", "verify_every", 0\);','g_verifyEvery = 0;   // its comparison hangs on the return address of the exe'),
 ('vehicle_device\\replace\\vdclass_replace.cpp',*_END('vdclass')),
 # the exe copies the strings of the plan through their address: they must lie in guest memory, a vector of ours lies above 4 GB
 ('vehicle_device\\replace\\vdr_exec.cpp',r'const uint8_t\* pool = plan \+ strAt;','struct GuestCopy { u32 at; GuestCopy(const uint8_t* p, u32 n) : at(x32::gmalloc(n + 1)) { memcpy(x32::gp(at), p, n); } ~GuestCopy() { x32::gfree(at); } } const copy(plan + strAt, strSize);\n    const uint8_t* const pool = x32::gp<const uint8_t>(copy.at);'),
 ('vehicle_device\\replace\\vdr_exec.cpp',r'typedef u32\(__fastcall\* F0\)\((.*?)\);(?=\s)','using F0 = x32::GuestFn<x32::CC_FASTCALL, u32(u32, u32)>;'),
 ('vehicle_device\\replace\\vdr_exec.cpp',r'typedef u32\(__fastcall\* F1\)\((.*?)\);(?=\s)','using F1 = x32::GuestFn<x32::CC_FASTCALL, u32(u32, u32, u32)>;'),
 ('vehicle_device\\replace\\vdr_exec.cpp',r'typedef u32\(__fastcall\* F2\)\((.*?)\);(?=\s)','using F2 = x32::GuestFn<x32::CC_FASTCALL, u32(u32, u32, u32, u32)>;'),
 ('vehicle_device\\replace\\vdr_exec.cpp',r'typedef u32\(__fastcall\* FFake\)\((.*?)\);(?=\s)','using FFake = x32::GuestFn<x32::CC_FASTCALL, u32(u32, u32, u32, Proto16)>;'),
 ('vehicle_device\\replace\\vdr_exec.cpp',r'typedef u32\(__cdecl\* FNew\)\((.*?)\);(?=\s)','using FNew = x32::GuestFn<x32::CC_CDECL, u32(u32)>;'),
 ('vehicle_device\\replace\\vdr_exec.cpp',r'typedef long\(__stdcall\* FIl\)\((.*?)\);(?=\s)','using FIl = x32::GuestFn<x32::CC_STDCALL, long(volatile long*)>;'),
]
def _vdx(rel,s): return re.sub(r'reinterpret_cast<(F0|F1|F2|FFake|FNew|FIl)>\(',r'x32::fn_cast<\1>(',s) if rel.endswith('vdr_exec.cpp') else s
POST+=[_vdx]
