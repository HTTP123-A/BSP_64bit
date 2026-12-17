// Shared declarations for bsp_ultra.dll.
#pragma once
#include <windows.h>
#include <cstdint>

namespace msl { struct GuideIn; struct GuideCfg; struct GuideOut; }   // src\shared\msl_core.h (for ultra::msl::GuideObserver)

namespace small_calls { void Install(); }   // [small_calls] regions / pads
namespace ultra {

// ---- log.cpp: bsp_ultra.log next to the exe (plain ASCII, CRLF)
void Log(const char* fmt, ...);
extern unsigned g_self_md5;   // first 8 hex of this DLL's MD5 (main.cpp), printed on the 'bsp_ultra loaded md5' line that starts each run
void LogExitMode();   // from now on Log writes with WriteFile and no lock (process exit: other threads are gone)

// ---- settings.cpp: bsp_ultra.ini next to the exe. Edit values there, restart the game: no rebuild.
int   IniInt(const char* section, const char* key, int def);
float IniFloat(const char* section, const char* key, float def);
void LogReplaceAll();   // [replace_all] enabled=1: one line + the keys the ini overrides (settings.cpp)
void IniString(const char* section, const char* key, const char* def, char* out, unsigned size);
void IniAudit();   // after all installers - WARNING for switched-on [sections]/keys nothing read
// where a dump goes and how big it may be: [crash] dump_dir (default <exe>\_ultra_tools\dumps), max_full_dumps
// (default 0 = no limit), min_free_gb (default 15). out = <dir>\<name>; returns true when the dump must be SMALL
// (no full memory): that many full dumps exist already, or the disk is short of space. Never deletes anything.
bool DumpPath(const char* name, char* out, unsigned size);
void LogSync();   // [log] async=1: write what the logger still buffers, now (crash logger / exit) (log.cpp)
void CrashFileOpen();                    // crash logger's own append handle to bsp_ultra.log (opened at install)
bool CrashWrite(const char* s, size_t n);   // WriteFile only: safe inside an exception handler (no lock, no CRT stream, no heap)
// [ultra] report_s (default 20) caps every
// IniInt(<section>, "report_s", def) whose section has no report_s of its own (a default of 60 becomes 20, 10 stays 10).
// ReportMs() = that period in ms for summaries with a fixed period; it returns 0 while FlushReports runs.
// AddFlush(fn): fn (a summary that prints when ReportMs() has passed) runs once more at process exit (status.cpp atexit).
DWORD ReportMs();
bool Flushing();   // true while FlushReports runs at process exit: a summary must not call exe code then, game singletons may be gone
void AddFlush(void (*fn)());
void FlushReports(const char* why);
//   COMP <id> mode=<shadow|replace|remote64|...> calls=N fallback=M bad=K
// printed for every registered component every [ultra] report_s seconds (one reporter thread) and once more by
// FlushReports at exit. fn runs on the reporter thread or at exit: it may only read counters (no exe calls, no locks).
//   calls    = calls the component handled (replace: run by C++; shadow: compared)
//   fallback = calls given back to the exe / DLL path (replace) - 0 for a pure shadow
//   bad      = differences, read errors, broken sessions: anything that must be 0
// mode may be set by fn (e.g. "off" when the component turned itself back to the exe).
struct CompStats { long long calls = 0, fallback = 0, bad = 0; const char* mode = nullptr; };
void CompRegister(const char* id, const char* mode, void (*fn)(CompStats& s));
void CompLine(const char* id, const char* mode, long long calls, long long fallback, long long bad);

// ---- hook.cpp: put "jmp target" (+ nops) at an exe address after checking the original bytes.
// Returns false (and logs) if the bytes differ, e.g. an asm patch of _ultra_tools already sits there.
namespace leaves { void Install(); bool Owns(uintptr_t va); }
bool HookExactLeaf(uintptr_t va, const uint8_t* original, const void* target);
bool HookFn(const char* name, uintptr_t at, const uint8_t* orig, size_t len, x32::Fn fn);   // x64: f(Cpu&) made by hand
bool HookIsOurs(uintptr_t at, uintptr_t* target);                                                    // [fast_leaves]: our own jump at `at`? (hook.cpp)
bool HookRetarget(const char* name, uintptr_t at, const void* target, volatile long* counter);
const char* HookOwner(uintptr_t at, uintptr_t* target);   // [gui_cpp]: name of whoever put our jump at `at` (nullptr: nobody), *target = where it led then
const void* HookKeepThunk(uintptr_t at, unsigned keep, unsigned pop, unsigned xmm, const void* target);
namespace aiclean { void Install(); }   // [ai_clean] the clean AI library over its older copies
namespace geom2inst { void Install(); }   // [math_geom] geom2: clean mgf_geom2.h functions over rest_lift's translation
namespace guicpp { void Install(); }   // [gui_cpp] readable menu / HUD functions over their translations
namespace effectcpp { void Install(); }   // [effect_cpp] readable effect / sound control functions over their translations (features/effect_cpp_install.cpp, modules/effect/cpp)
namespace animcpp { void Install(); }  // [anim_cpp] readable animation / model functions over model_anim
namespace luacpp { void Install(); }   // [lua_cpp] readable Lua helpers / mission rules / script functions
bool HookLast46(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, bool eaxHandled, bool innerHandled);   // [last46] direct entry (hook.cpp)
namespace last46 { void Install(); }   // [last46] g1..g5
namespace shiplaw { void Install(); }    // [world_motion] ships
namespace dyngjk { void Install(); }  // [dyn_physics] gjk
namespace planelaw { void Install(); }   // [world_motion] planes
namespace last3 { void Install(); uint32_t FlightLawExe(); }    // [last3] menu_page / lua_bind / flight_law
namespace framecost { void Install(); }   // [frame_cost] calls_p1
bool HookJmp(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target);
bool HookJmpCounted(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, volatile long* counter);
bool HookB8(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target, volatile long* counter);   // only b8_install.cpp
using CallReader = bool (*)(unsigned long long&);
void RegisterCalls(const char* module, uintptr_t va, const char* name, volatile long* counter, CallReader reader = nullptr);
volatile long* CheckedLiftCounter(volatile long* counter);
void WriteCallList();
bool PatchIat(const char* dll, void* real, void* hook, HMODULE mod = nullptr);   // import slot holding `real` -> hook (hook.cpp)

// ---- engine access. Every address here must have evidence (exe disassembly or the decompile repo ledger).
template <class T> struct Slot4 { uint32_t v;
#ifndef _MSC_VER                                         // g++: `cond ? slot : nullptr` needs nullptr -> Slot4 (MSVC takes it as is); still trivial
    Slot4() = default; Slot4(std::nullptr_t) : v(0) {}
#endif
    operator T() const { return (T)(uintptr_t)v; } T operator->() const { return (T)(uintptr_t)v; } Slot4& operator=(T p) { v = (uint32_t)(uintptr_t)p; return *this; } };
template <class T> inline decltype(auto) At(uintptr_t a) { if constexpr (std::is_pointer_v<T>) return (*reinterpret_cast<Slot4<T>*>(a)); else return (*reinterpret_cast<T*>(a)); }
template <class T> inline decltype(auto) Field(const void* obj, uintptr_t off) { return At<T>(reinterpret_cast<uintptr_t>(obj) + off); }
inline bool Ptr(const void* p) { return reinterpret_cast<uintptr_t>(p) >= 0x10000; }

namespace r4null { void WriteFullDump(const char* tag); void OnProcessDetach(); void InstallCrashLog(); }

// features (each has Install(); called from main.cpp)
namespace wingsweep { void Install(); }
namespace many_loops { void InstallHudSupportWalk(); }   // [many_loops] hud_support_walk=1 (default 0): modules\many_loops\src\hud_support_walk.cpp
namespace speed {                                  // [speed] enabled=1: game clock x factor (tests, MIGRATE_MAP 6.10)
void Install(); bool Installed(); double Factor(); int Mode(); double FrameSeconds();   // Mode: 0 fixed, 1 auto, 2 max
bool Command(const char* arg); void Event(const char* what, double seconds); void Tick(double realFrameSeconds);
}
namespace msl {                                    // [msl] enabled=1: Lua table Ultra (luabridge) + Ultra.MslGuide (features\msl.cpp)
void Install();
// LOGIC64 hook: called after every Ultra.MslGuide step with its key and the msl_core.h structs. `out` may be
// replaced by the 64-bit worker's answer
using GuideObserver = void (*)(double key, const ::msl::GuideIn& in, const ::msl::GuideCfg& cfg, ::msl::GuideOut& out);
extern GuideObserver g_guideObserver;
}
namespace bspauto { void Install(); }               // [autostart]/[status] enabled=1: test automation (features\bspauto.h)
namespace ocean { void Install(); void SetReplace(bool on); }   // [ocean] enabled=1 mode=shadow|replace: Advance 0xB95D30 in C++
namespace exitfix { void Install(); long Skipped(); }   // [exitfix] enabled=1: exit-time RemoveListener null guard (features\exitfix.cpp)
namespace wpn { void Install(); }                   // [wpn] enabled=1: C++ weapon selection replaces asm WPNCYCLE6+AAMAIM (features\wpn.h)
namespace jetland { void Install(); long Clamped(); }      // [jetland] enabled=1: AI landing speed cap, takes over asm JETLAND (features\jetland.cpp)
namespace shipstuck { void Install(); long Restored(); }   // [shipstuck] enabled=1 mode=log|fix: AI ship ahead/astern pumping (features\shipstuck.cpp)
namespace scalecb { void Install(); }   // [scale] enabled=1 binoc_offset binoc_zoom: ship binoculars
namespace d3dcensus { void Install(); void Flush(); }   // [r4] d3d_census=1 (default 0): D3D9 call census -> d3d_census.tsv
namespace docspath { void Install(); }   // [exefix] docs_path (default 1): docs_path.cpp
namespace loadcache { void Install(); void TestGame(uintptr_t slot); }   // [loading] exists_cache / read_ahead (default 0): load_cache.cpp
namespace luaunwind { void Install(); }   // [exefix] lua_unwind (default 1): lua_unwind.cpp
namespace fadewatch { void Install(); }   // [exefix] fade_keep / fade_watch (default 1): fade_watch.cpp
namespace fxguard { void Install(); long Refused(); void OnPresent(); }   // [exefix] fx_guard (default 1): AFTERBURN2 call site 0x122FC05 only (effect_guard.cpp)
namespace heapcheck { void Install(); void Check(const char* phase); void DrawListCap(); }   // [heapcheck] enabled=1 (default 0): A9ECB8 heap corruption detector - lockit table + HeapValidate after load phases
namespace binkdiag { void Install(); }    // [bink] stall_fix (default 1, BinkWait watchdog) + [binkdiag] enabled=1 (default 0): cutscene sound diag - binkw32 IAT (BinkOpen/SetSoundTrack/SetVolume/SetSoundSystem) + dsound create/coop/buffer
namespace mouseclip { void Install(); }   // [input] clip=1 (default 0): features\mouseclip.cpp
namespace safepos { void Install(); long Faults(); }    // [safepos] enabled=1: Lua GetPosition on a freed entity returns nil instead of crashing (features\safepos.cpp)
namespace ailand {                                      // [ailand] enabled=1: shadow of the AI plane land task rule 0x9B3CF0 (features\ailand.cpp, A3)
void Install(); long Diffs();
using PreRuleFn = void (*)(uint8_t* task);              // arrestor_hybrid_p1: called before every land task rule (same hook 0x9B3F21)
bool CanAddPreRule();                                   // the call site is stock or already ours (checked before any arrestor patch)
bool AddPreRule(PreRuleFn fn);                          // installs the 0x9B3F21 patch if [ailand] did not; one callback
}
namespace arrestor { void Install(); }                  // [arrestor] enable=1: carrier arresting wires, src\arrestor
namespace subai { void Install(); }                     // [subai] enabled=1: submarine air / crush shadow vs sub_core (features\subai.cpp, A2)
namespace coord { void Install(); }                     // [coord] enabled=1: AI decision shadow vs coord_core (features\coord.cpp, A4)
namespace gunbot { void Install(); }                    // [gunbot] enabled=1: AI target selector score / bot trigger shadow vs gunbot_core (features\gunbot.cpp, B8)
namespace a4s2rep { void Install(); }   // [a4s2] replace=1: C++ compose 0xA2E720 / party think 0xA181A0, check_every
namespace camshadow { void Install(); }   // [camshadow] enabled=1: camera port shadow ids 1-6, 21-28
namespace vfshook { void Install(); void Report(); }   // [vfshook] enabled=1: shadow of PhysicalStream Read 0xBF5030 vs bspvfs
namespace fxshadow { void Install(); }    // [fxshadow] enabled=1: particle port shadow ids 1-6
namespace flight { void Install(); }      // [flight] shadow=1: 0x7D8470 PlaneDynamics_IntegrateStep C++ shadow on a copy
namespace flightfast { void Install(); void ExeBody(bool on); }   // [flight] fast=1 / fast_batch64=1: fast integrate at 0x7D8470; not with [flight] shadow
namespace allochook { void Install(); }   // [alloc] enabled=1: sized pools 0xBD1120/0xBD1510 + 0xBD11F0/0xBD1620 in C++
namespace dmgq { void Install(); }   // [dmgq] enabled=1: shadow 0x926700 + 0x8777D0 vs dmg_core
namespace shipdrive { void Install(); }   // [shipdrive] enabled=1 mode=shadow: DriveOrderRing 0x9F3F80 vs ship_drive; [shipstuck] must be 0
namespace guns { void Install(); }    // [guns] enabled=1 replace_mask=0: gun functions shadow
namespace luasys_exe { void Install(); }   // [luasys] enabled=1: Ultra.SmokeV2Think/ReloadCueThink/LibertyBreakThink/CIWSControl
namespace luabindhot { void Install(); }   // [luabindhot] enabled=1 mode=shadow|native|time: 19 read-only Lua bindings
namespace actuator { void Install(); }                  // [actuator] enabled=1: actuator channel step shadow vs actuator_core (features\actuator.cpp, B9)
namespace sensor { void Install(); }                    // [sensor] enabled=1: shadow of 0x8048A0 EvaluateSensors
namespace dyncap { void Install(); }   // [dyncap] enabled=1: records Dyn P0/P1/P2 around the substep 0xC5BB30 -> dyncap.bin
namespace dyn64 { void Install(); }   // [dyn64] shadow=1 or replace=1: Dyn substep on the 64-bit worker bsp_logic64.exe
namespace animdrive { void Install(); }   // [animdrive] enabled=1: shadow of anim drive/pose/block
namespace anim64 { void Install(); }   // [anim64] enabled=1: actuator block steps of one phase-B list pass on the 64-bit worker
namespace luabinding { void Install(); void Restore(); }   // [luabinding] enabled=1 (reads) replace=1 (writes): 14 slots of luaL_Reg 0xE0B7B8
namespace aiplanner { void Install(); }
namespace vfsaport { void Install(); }
namespace aupport { void Install(); }    // [audio_port] replace=1: audio port, 29 sites
namespace appcport { void Install(); }
namespace wgeoport { void Install(); }
namespace uimenu { void Install(); }
namespace mgport { void Install(); }
namespace mrport { void Install(); }     // [mission_rules] replace=1 (+seh=1): 34 sites
namespace pcoreport { void Install(); }  // [platform_core] replace=1 (+seh=1, frame=1): 35 sites
namespace scdport { void Install(); }    // [scene_data] replace=1 (+seh=1): 43 sites
namespace scdlift { void Install(); }    // [scene_data] lift=1 + lift_only=/lift_all=1: 17 x32-lifted scene_data functions
namespace ueport { void Install(); }     // [unit_entity] replace=1 (+seh, props)
namespace botaiport { void Install(); }   // [bot_ai] replace=1
namespace dynphysport { void Install(); }   // [dyn_physics] replace=1
namespace manyloops { void InstallTickWalk(); }   // [many_loops] tick_walk=1 (default 0): tick-group walks of 0x875BB0 in C++ with prefetch, patches 0x875CAA / 0x875F55
namespace modelanim { void Install(); }  // [model_anim] replace=1 (+groups/sites/seh): 184 hookable
namespace netlift { void Install(); }   // [net_lift] replace=1: 161 hookable, only with our xlive stub
namespace verified_lifts { void Install(); }   // [hard_lift] / [rest_lift2]
namespace restlift3 { void Install(); }   // [rest_lift3]
namespace lualiftport { void Install(); }   // [lua_lift]
namespace restlift { void Install(); }   // [rest_lift] replace=1: machine lift, 100 sites
namespace renderrest { void Install(); }  // [render_rest] replace=1 (+groups/sites/exclude/seh)
namespace aclift { void Install(); }   // [app_core_lift] replace=1 (+groups/sites/exclude/seh): machine lift, 49 hookable
namespace fulift { void Install(); }   // [frontend_ui_lift] replace=1 (+groups/sites/exclude/seh)
namespace objtab { void Install(); }     // [objtab] enabled=1: diag of the front-end screen table 0xE18B60 (reg/unreg log, stale scan, crash dump)
namespace effectport { void Install(); } // [effect] replace=1 (+groups/sites/seh): effect port, 259 hookable
namespace gwport { void Install(); }     // [game_world] replace=1: 21 sites; installs LAST
namespace rendercore { void Install(); void Restore(); }   // [render_core] enabled=1 replace=1: Dispatch 0xBE3150 via vtable slots CE755C/D68658
namespace camport { void Install(); }   // [camera_input] replace=1: camera/input port, 73 of 85 sites
namespace slodport { void Install(); }   // [scene_lod] replace=1: scene/LOD port, 34 sites
}  namespace fast_scene { void Install(); }  namespace ultra {   // [fast_scene] enabled=1 (2 = compare): scene walk in plain C++
namespace weaponport { void Install(); }   // [weapon] replace_mask=0x..: weapon port, 42 sites
namespace phylift { void Install(); }
namespace physport { void Install(); }   // [physics_port] replace=1: physics/flight/ship port, 50 functions
namespace r4null { void ReserveCrashStack(); }   // 64 KB of stack kept for the crash handlers of the calling thread
namespace viewcull { void Install(); }   // [view_cull] enabled=1: meshes too small to see are skipped in the shadow / reflection views
namespace listenerfix { void Install(); }   // [fix] remove_listener=1: RemoveListener for a missing listener no longer ends the game
namespace crtparam { void Install(); }   // [crash] crt_param=1: names the caller when the exe's C runtime ends the game (0xC000000D)
namespace b8port { void Install(); }   // [lift_lab] b8_*=1 (default 0): the last functions of the exe, before every port
namespace liftlab { void Load(); }   // lift_lab.txt (test copies only): hook machine lifts the offline harness could not decide
namespace argchk { void Install(); }   // [argchk] log=1 (default): argument count of every call from the hand ports
namespace hitch { void Install(); }       // [hitch] enabled=1: per-frame self-time by kind on the game thread, HITCH lines
namespace ballistic { void Install(); }   // [ballistic] enabled=1: shadow of bullet/bomb/torpedo/sweep
namespace a3tasks { void Install(); }       // [a3tasks] enabled=1: A3 pilot task shadow, 40 functions
namespace mmodload { void Install(); }      // [mmodload] shadow=1: .mmod parse 0xB80720 vs mmodlib, replace=1: root dispatch 0xB7F430 from mmodlib
namespace missionload { void Install(); }   // [missionload] enabled=1: mission load capture -> missionload_cap.bin, ml_compare.exe offline
namespace missionreplace { void Install(); }   // [missionload] replace=1: 9 readers of 0x4F1D70 from missions_game.bspd, exclusive with capture
namespace vdclass { void Install(); void InstallReplace(); }       // [vdclass] enabled=1: DeviceClass capture -> vdclass_cap.bin, vd_capcmp.py offline
namespace shipphys { void Install(); void SetReplace(bool on); }   // [shipphys] enabled=1 mode=shadow|replace: 0x9329C0 hydro forces in C++
namespace r4shadow {
void Install();                                    // [r4] enabled=1: record D3D9 calls for the 64-bit host
void SetRealCreate9(void* fn);                     // test harness: real Direct3DCreate9 (the game goes through the exe's IAT)
void* __stdcall Create9Hook(unsigned sdkVersion);  // returns IDirect3D9*
void Note(const char* text);                       // text for the host ("capture <png path>" = save the next frame)
bool SendOp(uint16_t op, const void* a, uint32_t na, const void* b = nullptr, uint32_t nb = 0);   // raw record (ocean ops 0x180..0x182); false when r4 is off
uint32_t TexIdIn(const void* gameObj, uint32_t* offset = nullptr);  // r4 id of the D3D9 texture found in the first 64 dwords of a game object, 0 = none
const void* HeaderPtr();                           // the mapped r4::R4Header (read it through volatile), nullptr when r4 is off
void SetSkipD3D9(bool on);                         // R5 test harness: override [r4] skip_d3d9 at run time
}

}  // namespace ultra

namespace gw::spf { void Install(); }   // spatial refresh of moved units (modules/game_world/src/gw_spatial_fast.h)
namespace fast_lists { void Install(); extern void(__cdecl* step_ahead)(); }   // [fast_lists] tick / world
