// bsp_ultra.dll entry. UltraInit() is called once by the dinput8 proxy, before the game's own code runs.
#include "bsp_ckpt.h"
#include "lg_breaker_stats.h"
#include "ultra.h"
#include <cstring>
#include <cstdio>
#include <cmath>
#include "features/luabridge.h"
#include <bcrypt.h>
#pragma comment(lib, "bcrypt.lib")
namespace ultra {
// first 4 bytes of the MD5 of this DLL file (same "8 hex" id we use everywhere). The PE TimeDateStamp
// (/Brepro) is shared by many different builds, so a crash line could not say which DLL crashed.
unsigned g_self_md5 = 0;
static void ComputeSelfMd5(char* path, DWORD cap) {
    HMODULE self = nullptr; path[0] = 0; wchar_t wpath[MAX_PATH];   // W API, an accented path must not become "?"
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCSTR>(&ComputeSelfMd5), &self) || !GetModuleFileNameW(self, wpath, MAX_PATH)) return;
    WideCharToMultiByte(CP_UTF8, 0, wpath, -1, path, static_cast<int>(cap), nullptr, nullptr);   // log is printed as UTF-8
    HANDLE f = CreateFileW(wpath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    BCRYPT_ALG_HANDLE alg = nullptr; BCRYPT_HASH_HANDLE h = nullptr;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_MD5_ALGORITHM, nullptr, 0) == 0 &&
        BCryptCreateHash(alg, &h, nullptr, 0, nullptr, 0, 0) == 0) {
        static unsigned char buf[1 << 16]; DWORD got = 0; bool ok = true;
        while (ReadFile(f, buf, sizeof buf, &got, nullptr) && got) ok = ok && BCryptHashData(h, buf, got, 0) == 0;
        unsigned char d[16];
        if (ok && BCryptFinishHash(h, d, 16, 0) == 0) g_self_md5 = (unsigned(d[0]) << 24) | (unsigned(d[1]) << 16) | (unsigned(d[2]) << 8) | d[3];
    }
    if (h) BCryptDestroyHash(h);
    if (alg) BCryptCloseAlgorithmProvider(alg, 0);
    CloseHandle(f);
}
}
#include "features/entry_link.h"
#include "features/entry_pad.h"   // pads from BSP.exe (a real pad was never tried)
#include "features/load_prof.h"
#include "features/world_publish.h"   // C1 world mirror
#include "features/world_shots_publish.h"   // projectiles + guns (world_projectiles)
#include "features/camera64.h"              // [camera64] camera steps
#include "features/world_motion.h"          // motion of all physics bodies (world_motion)
#include "features/save_files.h"            // profile, options, checkpoints through BSP.exe
#include "features/world_reader.h"    // C1 readers (world_readers)
namespace ultra::ai64 { void Install(); }
namespace ultra::fxcam64 { void Install(); }
namespace ultra::d3dxhandles { void Install(); }
namespace ultra::sampler { void Install(); }
namespace ultra::frame64 { void Install(); }
namespace ultra::fastguns { void Install(); }   // features/fast_guns.cpp
namespace ultra::fastleaves { void Install(); }   // features/fast_leaves.cpp
namespace ultra::dcallinst { void Install(); }   // features/dcall_install.cpp
namespace ultra::fpk { void Install(); }   // features/frame_packet.cpp

extern "C" __declspec(dllexport) void __cdecl UltraInit() {
    static bool done;
    if (done) return;
    done = true;
    // every feature checks the original bytes at its own hook address before patching (HookJmp)
    {   char path[MAX_PATH]; ultra::ComputeSelfMd5(path, MAX_PATH);
        ultra::Log("bsp_ultra loaded md5 %08X (%s)", ultra::g_self_md5, path[0] ? path : "?");
    }
    {   // raw EIPs from the game's own crash box (photos) need the module bases of this run
        static const char* const kMods[] = {"bsp_ultra.dll", "bsp_hybrid.exe", "ntdll.dll", "KERNEL32.DLL", "KERNELBASE.dll",
                                            "ucrtbase.dll", "d3d9.dll", "dinput8.dll"};
        char line[512]; int n = 0;
        for (const char* m : kMods) {
            HMODULE h = GetModuleHandleA(m);
            if (h && n < 440) n += sprintf_s(line + n, sizeof line - n, " %s=%p", m, (void*)h);
        }
        ultra::Log("module bases:%s", n ? line : " (none)");
    }
    ultra::r4null::InstallCrashLog();   // before any hook, so startup crashes are logged
    ultra::entry::Attach();             // block shared with BSP.exe; nothing when bsp_hybrid.exe was started directly
    ultra::entrypad::Install();         // game pad from BSP.exe in mode s2 ([entry] pad, default 0 = no hook)
    ultra::world::reader::AttachEarly();   // C1 readers (world_readers): before Attach, which clears BSP_WORLD
    ultra::world::Attach();             // the world for BSP.exe (BSP_WORLD) + hp decided there; without BSP.exe hp by the same formula here
    ultra::wshots::Attach();            // projectiles + guns (world_projectiles): bullets placed by BSP.exe; without BSP_WORLD_SHOTS the same formula here
    ultra::wmotion::Attach();           // motion of all physics bodies by BSP.exe, or by the same kernel here without it (world_motion)
    ultra::liftlab::Load();   // the lab lists, before every installer
    ultra::leaves::Install();
    ultra::d3dcensus::Install();        // [r4] d3d_census=1 only
    ultra::crtparam::Install();
    ultra::listenerfix::Install();
    ultra::sampler::Install();       // [sampler] enabled=1, diagnosis only
    ultra::d3dxhandles::Install();   // [d3dx_handles] laa=1: shader constant tables above 2 GB
    ckpt::Install();   // [ckpt] mask (checkpoint rings, bsp_ckpt.h), before any hook that records
    ultra::LogReplaceAll();   // [replace_all]: defaults for every module's replace keys that the ini does not set
    lg::g_brEnable = ultra::IniInt("logic64", "breaker", 1) != 0;   // lg::Client breaker (lg_client.h)
    ultra::Log("logic64: breaker %s (lag spiral guard: a channel with > 50%% late answers over 2 s goes to the exe path for 2 s)", lg::g_brEnable ? "on" : "off");
    if (ultra::IniInt("alloc", "enabled", 0)) ultra::allochook::Install();   // sized pools, as early as possible
    // au_inproc: FMOD shim in the process, miniaudio x86.
    // Not together with [audio] mode (au_shim). AuInproc_Install only reads the ini and patches the IAT: loader-lock safe.
    // COMP audio_inproc: calls = FMOD imports redirected (54 expected), mode off when fewer.
    // also [audio] replace=1 (same DLL); COMP id = the section that turned it on.
    const bool auRep = ultra::IniInt("audio", "replace", 0) != 0;
    const bool au64 = ultra::IniInt("audio64", "enable", 0) != 0;   // audio64 takes the FMOD imports instead
    if ((auRep || ultra::IniInt("audio_inproc", "enable", 0)) && !ultra::IniInt("audio", "mode", 0) && !au64) {
        static int s_auN = -100;
        char p[MAX_PATH];
        GetModuleFileNameA(nullptr, p, MAX_PATH);
        if (char* sl = strrchr(p, '\\')) lstrcpyA(sl + 1, "au_inproc.dll");
        HMODULE h = LoadLibraryA(p);
        auto f = h ? reinterpret_cast<int(__cdecl*)(const char*)>(GetProcAddress(h, "AuInproc_Install")) : nullptr;
        s_auN = f ? f(nullptr) : -100;
        ultra::Log("audio_inproc: au_inproc.dll %s, %d / 54 FMOD imports redirected", h ? "loaded" : "MISSING", s_auN);
        // objective check: per COMP window the output RMS of the mix and plays requested / started.
        // bad += 1 for every window in which sounds started but the mix stayed silent (RMS < 1e-5): a broken mix fails
        // without ears. AuInproc_Meter only reads counters (no lock), safe on the reporter thread and at exit.
        using MeterFn = int(__cdecl*)(double*, unsigned long long*, float*, unsigned*, unsigned*);
        static MeterFn s_meter = h ? reinterpret_cast<MeterFn>(GetProcAddress(h, "AuInproc_Meter")) : nullptr;
        // [audio] replace=1 is a replace_all default . A package without
        // au_inproc.dll keeps FMOD and registers no COMP line, so a default does not show up as "mode=off" in other specs.
        if (h) ultra::CompRegister(auRep ? "audio" : "audio_inproc", "replace", [](ultra::CompStats& c) {
            static double ps; static unsigned long long pn; static unsigned pok; static long long silent;
            c.mode = s_auN == 54 ? "replace" : "off";
            double ss = 0; unsigned long long n = 0; float pk = 0; unsigned rq = 0, ok = 0;
            if (!s_meter || !s_meter(&ss, &n, &pk, &rq, &ok)) { c.calls = s_auN > 0 ? s_auN : 0; return; }
            const double wn = double(n - pn), rms = wn > 0 ? sqrt((ss - ps) / wn) : 0.0;
            // One silent window is normal while a mission loads (the game starts sounds paused or at volume 0 there):
            // a broken mix is silent window after window, so only the 2nd and later silent windows in a row count as bad.
            static int run;
            if (ok > pok && rms < 1e-5) { if (++run >= 2) ++silent; }
            else if (rms >= 1e-5) run = 0;
            ultra::Log("AUDIO meter: window rms %.5f (%.0f samples), peak %.4f, plays %u requested / %u started (+%u), silent windows %lld",
                       rms, wn, double(pk), rq, ok, ok - pok, silent);
            ps = ss; pn = n; pok = ok;
            c.calls = ok; c.fallback = rq > ok ? rq - ok : 0; c.bad = silent;
        });
    }
    // audio64: au_inproc wrappers, mixer in the 64-bit host bsp_au64.exe.
    // NOT with [audio_inproc] enable or [audio] mode; it wins over the [audio] replace=1 replace_all default (block above skipped).
    if (au64 && !ultra::IniInt("audio_inproc", "enable", 0) && !ultra::IniInt("audio", "mode", 0)) {
        char p[MAX_PATH];
        GetModuleFileNameA(nullptr, p, MAX_PATH);
        if (char* s = strrchr(p, '\\')) lstrcpyA(s + 1, "au_inproc64.dll");
        HMODULE h = LoadLibraryA(p);
        auto f = h ? reinterpret_cast<int(__cdecl*)(const char*)>(GetProcAddress(h, "AuInproc_Install")) : nullptr;
        const int n = f ? f(nullptr) : -100;
        ultra::Log("audio64: au_inproc64.dll %s, %d / 54 FMOD imports redirected (mixer: bsp_au64.exe x64) CHUA THU", h ? "loaded" : "MISSING", n);
        // COMP audio64: counters only (Au64_Comp reads plain integers; safe on the reporter thread)
        static auto comp = h ? reinterpret_cast<int(__cdecl*)(long long*, long long*, long long*)>(GetProcAddress(h, "Au64_Comp")) : nullptr;
        if (comp) ultra::CompRegister("audio64", "remote64", [](ultra::CompStats& s) { comp(&s.calls, &s.fallback, &s.bad); s.mode = "remote64"; });
    }
    if (ultra::IniInt("wingsweep", "enabled", 0)) ultra::wingsweep::Install();
    if (ultra::IniInt("r4", "enabled", 0)) ultra::r4shadow::Install();
    if (ultra::IniInt("speed", "enabled", 0)) ultra::speed::Install();
    if (ultra::IniInt("wpn", "enabled", 0)) ultra::wpn::Install();   // features\wpn.cpp: C++ weapon selection
    if (ultra::IniInt("autostart", "enabled", 0) || ultra::IniInt("status", "enabled", 0)) ultra::bspauto::Install();   // features\autostart.cpp + status.cpp: tests only
    if (ultra::IniInt("lua", "sandbox", 1)) {   // block os.execute/os.exit/io.popen/package.loadlib in game Lua
        ultra::luab::Sandbox();
        ultra::Log("lua sandbox: %s", ultra::luab::Install() ? "ON (os.execute, os.exit, io.popen, package.loadlib blocked)" : "FAILED (hook not installed)");
    }
    if (ultra::IniInt("luasys", "enabled", 0)) { ultra::luasys_exe::Install(); ultra::luab::Install(); }   // before msl, both add to Ultra
    if (ultra::IniInt("msl", "enabled", 0)) ultra::msl::Install();   // features\msl.cpp + luabridge.cpp: missile guidance
    if (ultra::IniInt("exitfix", "enabled", 0)) ultra::exitfix::Install();       // features\exitfix.cpp: RemoveListener on a null WarningManager at exit
    if (ultra::IniInt("jetland", "enabled", 0)) ultra::jetland::Install();       // features\jetland.cpp: AI landing speed cap incl. B-1B
    if (ultra::IniInt("shipstuck", "enabled", 0)) ultra::shipstuck::Install();   // features\shipstuck.cpp: AI ship throttle pumping
    if (ultra::IniInt("scale", "enabled", 0)) ultra::scalecb::Install();   // binoculars offset/zoom
    ultra::savefiles::Install();  // [save_files] read / write (default 0): its vtable slots 0xD68C38 / 3C are nobody else's
    ultra::docspath::Install();   // [exefix] docs_path (default 1): SHGetSpecialFolderPathA from the Unicode API (non-ANSI Documents)
    ultra::loadcache::Install();   // [loading] exists_cache, read_ahead (both default 0 = nothing touched): load_cache.cpp
    ultra::luaunwind::Install();   // [exefix] lua_unwind (default 1): lua_unwind.cpp, usn_19 exit(1)
    ultra::fadewatch::Install();   // [exefix] fade_keep / fade_watch (default 1): fade_watch.cpp, usn_19 black screen
    ultra::fxguard::Install();   // [exefix] fx_guard (default 1): AFTERBURN on a mission without Turbo_Jet_Flame -> no flame, not exit(1)
    ultra::heapcheck::DrawListCap();   // [exefix] drawlist_cap (default 40000): A9ECB8 root fix, see heapcheck.cpp
    ultra::argchk::Install();
    ultra::heapcheck::Install();   // [heapcheck] enabled (default 0): lockit/heap checks after load phases + every 2 s
    ultra::binkdiag::Install();    // [binkdiag] enabled (default 0): Bink/dsound logger for silent cutscenes
    ultra::mouseclip::Install();   // reads [input] clip itself (0 = logs "off" + BSPCHECK mouseclip_on=0)
    if (ultra::IniInt("safepos", "enabled", 0)) ultra::safepos::Install();       // features\safepos.cpp: GetPosition fault guard
    if (ultra::IniInt("ailand", "enabled", 0)) ultra::ailand::Install();         // features\ailand.cpp: land task rule shadow
    // carrier arresting wires, src\arrestor. After ailand: shares its 0x9B3F21 hook.
    if (ultra::IniInt("arrestor", "enable", ultra::IniInt("arrestor", "enabled", 0))) ultra::arrestor::Install();
    if (ultra::IniInt("subai", "enabled", 0)) ultra::subai::Install();           // features\subai.cpp: submarine air / crush shadow
    ultra::ai64::Install();                                                      // the bots' distances from BSP.exe's world (always on)
    if (ultra::IniInt("coord", "enabled", 0)) ultra::coord::Install();           // features\coord.cpp: AI decision shadow
    if (ultra::IniInt("gunbot", "enabled", 0)) ultra::gunbot::Install();         // features\gunbot.cpp: AI target selector / bot trigger shadow
    if (ultra::IniInt("actuator", "enabled", 0)) ultra::actuator::Install();     // features\actuator.cpp: actuator channel step shadow
    if (ultra::IniInt("sensor", "enabled", 0)) ultra::sensor::Install();         // sensor rule shadow
    if (ultra::IniInt("dyncap", "enabled", 0)) ultra::dyncap::Install();         // Dyn capture, read only
    if (ultra::IniInt("dyn64", "shadow", 0) || ultra::IniInt("dyn64", "replace", 0)) ultra::dyn64::Install();   // after dyncap: shares its 3 hooks (InstallHooks once)
    ultra::a4s2rep::Install();     // reads [a4s2] replace itself (0 = nothing)
    if (ultra::IniInt("camshadow", "enabled", 0)) ultra::camshadow::Install();   // camera shadow
    if (ultra::IniInt("vfshook", "enabled", 0)) ultra::vfshook::Install();       // file Read shadow vs bspvfs, vtable slots only
    if (ultra::IniInt("mmodload", "shadow", 0) || ultra::IniInt("mmodload", "replace", 0)) ultra::mmodload::Install();   // .mmod load shadow vs mmodlib, REPLACE draft (hierarchy)
    if (ultra::IniInt("fxshadow", "enabled", 0)) ultra::fxshadow::Install();     // particle shadow
    if (ultra::IniInt("fxcam64", "enabled", 0)) ultra::fxcam64::Install();       // after fx/camshadow, each half checks its bytes
    // lg_flight's Install reads [flight] replace itself, so replace=1 no longer
    // needs shadow=1 (preset=release forces shadow=0). Not when [flight] fast / fast_batch64 is on: lg_flight_fast.cpp owns
    // 0x7D8470 then, and lg_flight (installed first) would take the hook from it.
    if (ultra::IniInt("flight", "shadow", 0) ||
        (ultra::IniInt("flight", "replace", 0) && !ultra::IniInt("flight", "fast", 0) && !ultra::IniInt("flight", "fast_batch64", 0)))
        ultra::flight::Install();   // integrator C++ shadow / replace, PC24 + PC53
    if (ultra::IniInt("flight", "fast", 0) || ultra::IniInt("flight", "fast_batch64", 0)) ultra::flightfast::Install();   // exclusive with [flight] shadow
    if (ultra::IniInt("luabindhot", "enabled", 0)) ultra::luabindhot::Install();
    ultra::luabinding::Install();   // reads [luabinding] itself (default 0); no slot shared with luabindhot
    if (ultra::IniInt("animdrive", "enabled", 0)) ultra::animdrive::Install();
    if (ultra::IniInt("anim64", "enabled", 0)) ultra::anim64::Install();   // after animdrive, chains its job/block cells
    if (ultra::IniInt("ballistic", "enabled", 0)) ultra::ballistic::Install();   // [prof] hooks the same 4 entries: not both
    ultra::b8port::Install();      // [lift_lab] b8_* (default 0), before the ports: a b8 row owns its address
    ultra::weaponport::Install();   // before scene_lod: site 0x7297B0 is in both, weapon wins when both are on
    if (ultra::IniInt("scene_lod", "replace", 0)) ultra::slodport::Install();
    ultra::camport::Install();     // reads [camera_input] replace itself (default 0)
    ultra::rendercore::Install();  // reads [render_core] enabled + replace itself (default 0)
    ultra::fpk::Install();         // [frame_packet] shadow (default 0), after rendercore (needs its Bind hook)
    ultra::vfsaport::Install();
    ultra::aupport::Install();     // reads [audio_port] replace itself (default 0)
    ultra::appcport::Install();    // reads [app_core] replace itself (default 0)
    ultra::wgeoport::Install();    // reads [world_geo] replace itself (default 0)
    ultra::aiplanner::Install();   // reads [aiplanner] enabled + replace itself (default 0)
    if (ultra::IniInt("physics_port", "replace", 0)) ultra::physport::Install();
    ultra::phylift::Install();
    ultra::mgport::Install();      // reads [math_geom] replace itself (default 0); after camport/physport: theirs win shared VAs
    ultra::mrport::Install();      // reads [mission_rules] replace itself (default 0)
    ultra::pcoreport::Install();   // reads [platform_core] replace itself (default 0)
    ultra::scdport::Install();     // reads [scene_data] replace itself (default 0)
    ultra::scdlift::Install();     // reads [scene_data] lift itself (default 0); after scdport: the hand port owns shared VAs
    ultra::ueport::Install();      // reads [unit_entity] replace itself (default 0)
    ultra::effectport::Install();  // reads [effect] replace itself (default 0)
    ultra::modelanim::Install();   // reads [model_anim] replace itself (default 0); after the other ports (shared sites stay theirs)
    ultra::botaiport::Install();   // [bot_ai] (leaves 0x9C18C0 to [a3tasks] when enabled)
    ultra::dynphysport::Install(); // [dyn_physics]; after every other port: shared sites stay theirs
    ultra::netlift::Install();     // [net_lift] default 0; refuses everything unless xlive.dll is our offline stub
    ultra::renderrest::Install();  // reads [render_rest] replace itself (default 0)
    ultra::verified_lifts::Install();   // [hard_lift] / [rest_lift2] default 0, 1 proven function each
    ultra::restlift3::Install();   // [rest_lift3] default 0; a VA hooked by an earlier section is refused
    ultra::restlift::Install();    // [rest_lift] default 0; after renderrest; leaves 0x9AAFA0/0x9CC690 to [a3tasks]
    ultra::aclift::Install();      // [app_core_lift] default 0; after appcport: [app_core] keeps any shared VA (none today)
    ultra::fulift::Install();      // [frontend_ui_lift] default 0; no VA shared with another installer
    ultra::objtab::Install();      // [objtab] enabled=1 (default 0): owns 0x4F71D0 / 0x4F71A0 / 0x4F75E0 (no port hooks them)
    ultra::uimenu::Install();      // reads [ui_menu] itself (default 0); after camport: camera wins 51E7E0/51EF00/51F050/AA1FE0
    ultra::lualiftport::Install();   // [lua_lift] default 0; refuses a VA that is already hooked
    ultra::loadprof::Install();    // [loadprof] enabled (default 0), samples the game thread while a mission loads
    if (ultra::IniInt("hitch", "enabled", 0) || ultra::IniInt("hitch", "rec", 0)) ultra::hitch::Install();          // after every other Install
    if (ultra::IniInt("a3tasks", "enabled", 0)) ultra::a3tasks::Install();
    if (ultra::IniInt("missionload", "replace", 0)) ultra::missionreplace::Install();   // replace, same hooks as capture
    else if (ultra::IniInt("missionload", "enabled", 0)) ultra::missionload::Install();   // capture only, compare offline
    if (ultra::IniInt("vdclass", "enabled", 0)) { if (ultra::IniInt("vdclass", "replace", 0)) ultra::vdclass::InstallReplace(); else ultra::vdclass::Install(); }   // capture or replace
    if (ultra::IniInt("dmgq", "enabled", 0) || ultra::IniInt("dmgq", "replace", 0)) ultra::dmgq::Install();   // replace=1 runs 0x8777D0 in C++ without enabled
            // hit queue / handler shadow
    if (ultra::IniInt("shipdrive", "enabled", 0)) ultra::shipdrive::Install();   // DriveOrderRing shadow, excludes shipstuck
    small_calls::Install();        // [small_calls] regions / pads (default 0): cave 0xCE1C00, import slot 0xCE239C
    if (ultra::IniInt("guns", "enabled", 0)) ultra::guns::Install();             // features\guns.cpp + gun functions shadow
    ultra::fastguns::Install();    // reads [fast_guns] (default 0); AFTER guns (it owns 0x85A270), weapon, math_geom, model_anim: works only over their hooks
    if (ultra::IniInt("shipphys", "enabled", 0)) ultra::shipphys::Install();     // ship hydro forces 0x9329C0
    if (ultra::IniInt("ocean", "enabled", 0)) ultra::ocean::Install();           // features\ocean.cpp: ocean spectrum step
    if (ultra::IniInt("frame64", "enabled", 0)) ultra::frame64::Install();   // clock plan by the 64-bit worker
    fast_scene::Install();         // [fast_scene] enabled (default 0); after every port of its 8 addresses, before view_cull (goes in front)
    ultra::manyloops::InstallTickWalk();   // reads [many_loops] tick_walk itself (default 0); after frame/rest_lift3 (logs when 0x875BB0 itself is hooked), its bytes 0x875CAA..0x875DF9 / 0x875F55..0x875FC0 are no other installer's
    ultra::many_loops::InstallHudSupportWalk();   // [many_loops] hud_support_walk (default 0); refuses if any byte differs
    ultra::gwport::Install();      // LAST: reads [game_world] replace itself (default 0); frame hooks above win shared addresses
    fast_lists::Install();         // [fast_lists] tick / world (default 0); after rest_lift3 and game_world, hooks nothing itself
    if (ultra::wmotion::PlanesReady()) fast_lists::step_ahead = &ultra::wmotion::WakeHost;   // its thread sleeps between two steps: awake before the first batch
    gw::spf::Install();            // counters of the spatial refresh in the game_world entries; hooks nothing itself
    ultra::viewcull::Install();    // after all hooks; checks its four call sites, installs nothing if one differs
    ultra::last46::Install();      // [last46] g1..g5 (default 0); after every hook, before fast_leaves: hooks only addresses whose bytes are still vanilla
    ultra::last3::Install();       // [last3] menu_page / lua_bind / flight_law (default 1); after last46, same rule: only vanilla first bytes and body (the exe patch CEILJET in 7DB680 is followed)
    ultra::planelaw::Install();    // [world_motion] planes (default 0): takes over the body of [last3] flight_law; hooks nothing itself
    ultra::shiplaw::Install();     // [world_motion] ships (default 0): the motion step of all ships; after physics_port, shipphys, subai, fast_lists
    ultra::dyngjk::Install();      // [dyn_physics] gjk (default 0): collision search of two convex shapes 0xC53010; after dyn_physics
    ultra::camera64::Install();    // [camera64] mode (default 0): the step slots of the camera vtables; after every hook of the steps themselves
    ultra::aiclean::Install();     // stage 11 lane E: [ai_clean] avoid / pilot / target (default 0); after EVERY hook: takes over jumps of ours only
    ultra::framecost::Install();   // [frame_cost] calls_p1 (default 0); after every hook, before fast_leaves / dcallinst: takes over our own jumps (or vanilla bytes) of its 20 rows
    ultra::geom2inst::Install();   // [math_geom] geom2 (default 0); after rest_lift and every installer that may take over its jumps (frame_cost), before gui_cpp / fast_leaves / dcallinst: takes over only jumps owned by rest_lift
    ultra::guicpp::Install();      // [gui_cpp] enabled (default 0); after EVERY hook: takes over the jumps of the translated menu / HUD functions only
    ultra::effectcpp::Install();   // [effect_cpp] enabled (default 0): takes over jumps of the modules effect and audio_port only; before dcallinst
    ultra::animcpp::Install();     // [anim_cpp] enabled (default 0); takes over the jumps of the translated animation / model functions (model_anim) only
    ultra::luacpp::Install();      // [lua_cpp] enabled (default 0): after every hook; takes over the jumps of lua_lift and entries of the script function table only
    ultra::fastleaves::Install();  // [fast_leaves] enabled (default 0): after EVERY hook (replaces our own jumps), before dcallinst
    ultra::dcallinst::Install();   // [direct_calls] enabled (default 0); after EVERY hook: registers only VAs whose E9 is really ours
    ultra::entry::InstallDriven(); // after EVERY hook (the owner of 0xBEC1A0 is final): BSP.exe drives the frame when bsp_entry.ini driven=1 offers it
    ultra::IniAudit();             // after every installer: sections/keys switched on that nothing read
}

BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(self);
    // process exit (reserved != null): record who called ExitProcess
    if (reason == DLL_PROCESS_DETACH && reserved) ultra::r4null::OnProcessDetach();
    return TRUE;
}
