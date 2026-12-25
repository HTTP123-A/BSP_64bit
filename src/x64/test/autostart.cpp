// autostart.cpp - starts a mission without a mouse, as src/dll/features/autostart.cpp of bsp_ultra.dll does: same thread, same point (behind the
// application frame 0x737A50), same game calls. boot/paths.txt:  mission=IJN11,IJN31  play=SECONDS of game time  end=1 (0 = run on until limit=, 2 = after the last mission leave as "Exit game" does, through WinMain)  dump=FRAMES
#include "../runtime/guest.h"
#include "../runtime/quit.h"
#include "test_api.h"
#define g_vtime (test_vtime())
#define NOMINMAX
#include <windows.h>
#include <cstdio>
#include <cmath>
#include <share.h>
namespace x32 {
void boot_report(const char*);
static std::string g_want; static double g_play = 60; static int g_end = 1; static u32 g_dump = 0; static bool g_fixed; static float g_speed = 1; static bool g_resume; static u32 g_load_delay;   // load_delay=S: PLANT only (runner test): the end of the first mission load is held S s
static bool ok(u32 p) { return p >= 0x10000 && p < 0xE0000000; }
static std::string str(u32 s) { const s32 n = (s32)m32(s); const u32 p = m32(s + 4); return n > 0 && n < 400 && ok(p) ? std::string(gp<char>(p), strnlen(gp<char>(p), n)) : std::string(); }
static u32 tree() { const u32 m = m32(0xE198AC); return ok(m) && ok(m32(m + 0x58)) && ok(m32(m + 0x5C)) && m32(m32(m + 0x5C) + 0x1C) > m32(m32(m + 0x5C) + 0x18) ? m32(m + 0x5C) : 0; }
static float clock_() { const u32 p = m32(0x1090AB0); return ok(p) ? *gp<float>(p + 4) : 0; }
static bool start(Cpu& c, const std::string& want) {
    const u32 s = tree(); std::string all;
    for (u32 g = m32(s + 0x18), gi = 0; g < m32(s + 0x1C); g += 0x34, ++gi) for (u32 r = m32(g + 0x28), ri = 0; r < m32(g + 0x2C); r += 0x434, ++ri) {
        const std::string id = str(r); all += id + " "; if (_stricmp(id.c_str(), want.c_str())) continue;
        m32(0xE194D8) = gi; m32(0xE194DC) = ri; glog("MISSION start %s (%u:%u) %s", id.c_str(), gi, ri, str(r + 0x20).c_str());
        const u32 menu = m32(m32(0xE198AC) + 0x58), game = m32(0xE188A8);
        // probe (savetrip, 20/12): does the profile list a checkpoint for this mission (0x7F8D60 = the test 58BDF0 makes before it clears one)? MainMenu+5Ch is the flag the menu's
        // "checkpoint available: continue?" prompt sets to 1 on Yes (MainMenu_OnPlayMissionPromptResult 0x592640); 58BDF0 clears the checkpoint only while it is 0.
        if (ok(menu) && ok(game)) glog("MISSION checkpoint probe %s: profile has a checkpoint %u, menu flag 5Ch %u, resume=%d", id.c_str(), gcall(c, 0x7F8D60, {r}, game + 0x650) & 0xFF, m8(menu + 0x5C), (int)g_resume);
        if (g_resume && ok(menu)) { m8(menu + 0x5C) = 1; glog("MISSION resume: menu flag 5Ch set to 1, as the prompt's Yes does (the checkpoint stays, the script loads it)"); }
        gcall(c, 0x58BDF0, {}, menu); return true;
    }
    glog("MISSION %s is not in the mission tree: %s", want.c_str(), all.c_str()); return false;
}
// the world at the end of the frame in which the fixed step counter passed a multiple of g_dump (with fixed=1: one step per frame): one line per live unit. Offsets: src/dll/features/world_exe.h
static void world(u32 step) {
    const u32 g = m32(0xE188A8), w = ok(g) ? m32(g + 0x19CC) : 0, ch = ok(w) ? m32(w + 4) : 0; if (!ok(ch)) return;
    static FILE* f = [] { char p[MAX_PATH]; GetModuleFileNameA(nullptr, p, MAX_PATH); if (char* q = strrchr(p, '\\')) strcpy_s(q + 1, 12, "world.txt"); return _fsopen(p, "w", 0x40); }();   // beside the exe: the game sets the current folder to the Steam folder
    static bool said = false; if (!said) { said = true; glog("MISSION world.txt %s, errno %d", f ? "open" : "NOT open", errno); } if (!f) return; static u32 first = step; u32 n = 0, hp = 0;
    if (step < first) first = step; fprintf(f, "STEP %u sim %.4f mission %s\n", step - first, *gp<float>(0xF876A4), str(g + 0x2198).c_str());
    for (u32 e = m32(ch); ok(e) && n < 65536; e = m32(e + 0x38), ++n) { const u32 k = m32(e + 0xC4); if (!m8(e + 0x5C)) continue;
        if (!((k >= 6 && k <= 0x17) || k == 0x19 || k == 0x1B || k == 0x1C || k == 0x45 || k == 0x46 || (k >= 0x29 && k <= 0x34))) continue; ++hp; const float* t = gp<float>(e + 0xFC); const bool shot = k >= 0x29 && k <= 0x34;
        fprintf(f, "%02X %u side %u dead %u pos %.9g %.9g %.9g hp %.9g\n", k, m32(e + 0x58), m32(e + 0x54), m8(e + 0x5D), t[0], t[1], t[2], shot ? 0 : *gp<float>(e + 0x370)); }
    fprintf(f, "END %u entities, %u written\n", n, hp); fflush(f);
}
static std::string next_() { const size_t k = g_want.find_first_not_of(", "); if (k == g_want.npos) return ""; size_t e = g_want.find_first_of(", ", k); if (e == g_want.npos) e = g_want.size(); const std::string r = g_want.substr(k, e - k); g_want.erase(0, e); return r; }
static bool g_enter; static u32 presses;
static Fn g_key_body, g_frame_body;                                      // what runs at 0x535EE0 and 0x737A50 without the driver (driver_install)
static void key_(Cpu& c) { if (g_enter && m32(c.esp + 4) == 0x4A) { g_enter = false; c.eax = 1; c.esp += 8; return; } g_key_body(c); }   // input action 4Ah (confirm) released this frame: bool, ret 4
// fixed=1, so that two runs can be compared: all clocks of the guest show 50 ms more per frame, and both number streams of every thread start again from the game's own seed (0xBD2E00)
static void same_start(Cpu& c, bool play) {
    g_vtime = 36000000000000ull; const u32 n = m32(0x1090AEC); for (u32 k = 0; k < 2 * n && k < 8; ++k) gcall(c, 0xBD2E00, {}, 0x1090AF0 + k * 0x9C8); gcall(c, 0xBD2E00, {}, 0xE14748);
    if (play) { const u32 p = m32(0x1090AB0), g = m32(0xE188A8); if (ok(p)) *gp<float>(p + 4) = 0.6f; *gp<float>(g + 0x64C) = 0.6f; } glog("MISSION same start: %u threads with number streams", n);
}
// for tests/phys: environment G64_ACT=break:15 or sink:15 = after 15 s with a unit a ship is chosen that can break in two (the player's own one if it can, else another of his side), 4 s later it breaks (0x814520, after the same two
// questions as BreakShip of the scripts) or takes deadly damage (its virtual 1ACh, as AddDamage of the scripts). No other unit is taken after that: the camera stays there
static bool breaks(Cpu& c, u32 u) { const u32 p = gcall(c, 0x80E490, {}, u); return ok(p) && gcall(c, 0x92BEA0, {}, p) && gcall(c, 0x92BE90, {}, p); }
// puts the other ship before the bow of the player's one, broadside on, the way PutTo of the scripts does it in single player (virtuals 118h position, 11Ch heading)
static void before_bow(Cpu& c, u32 u, u32 ship) {
    const float* m = gp<float>(u + 0xCC); float x = m[8], z = m[10]; const float l = sqrtf(x * x + z * z); if (l < 0.01f) return; x /= l; z /= l; const float h = atan2f(x, z) + 1.5708f;
    const u32 esp = c.esp, v = esp - 64; float* q = gp<float>(v); q[0] = m[12] + 380 * x + 90 * z; q[1] = gp<float>(ship + 0xFC)[1]; q[2] = m[14] + 380 * z - 90 * x;
    glog("MISSION player at %.0f %.0f ahead %.2f %.2f, the ship from %.0f %.0f to %.0f %.0f", m[12], m[14], x, z, gp<float>(ship + 0xFC)[0], gp<float>(ship + 0xFC)[2], q[0], q[2]);
    c.esp -= 128; gcall(c, m32(m32(ship) + 0x118), {v}, ship); gcall(c, m32(m32(ship) + 0x11C), {*(const u32*)&h}, ship); c.esp = esp;
}
bool formation_tick(Cpu& c, float t);   // formation_test.cpp (test.ini formation=): true while the formation screen test runs
static bool act(Cpu& c, float t) {
    static const char* what = getenv("G64_ACT"); if (!what) return false;
    static int step; static float since = -1; static u32 ship; const u32 u = m32(0xE188D8), g = m32(0xE188A8); if (step == 2) return true;
    if (!step) {
        if (!ok(u) || m8(u + 0x5D)) return false; if (since < 0 || t < since) since = t; const char* q = strchr(what, ':'); if (t - since < (q ? atof(q + 1) : 15)) return false;
        const u32 k = m32(u + 0xC4); if (k >= 6 && k <= 0xD && (*what != 'b' || breaks(c, u))) ship = u;
        const u32 w = m32(g + 0x19CC), ch = ok(w) ? m32(w + 4) : 0; float near_ = 1e18f;
        u32 ships = 0, can = 0; if (ok(ch)) for (u32 e = m32(ch), n = 0; ok(e) && n < 65536; e = m32(e + 0x38), ++n) { const u32 j = m32(e + 0xC4); if (j < 6 || j > 0xD || !m8(e + 0x5C)) continue; ++ships; const u32 q = gcall(c, 0x80E490, {}, e); const bool y = breaks(c, e); can += y; if (y || ships <= 12) glog("MISSION ship kind %X side %u dead %u hp %.0f break points %08X %08X", j, m32(e + 0x54), m8(e + 0x5D), *gp<float>(e + 0x370), ok(q) ? m32(q + 0x370) : 0, ok(q) ? m32(q + 0x374) : 0); } glog("MISSION %u ships, %u can break", ships, can);
        if (!ship && ok(ch) && *what == 'b') for (u32 pass = 0; pass < 2 && !ship; ++pass) for (u32 e = m32(ch), n = 0; ok(e) && n < 65536; e = m32(e + 0x38), ++n) { const u32 j = m32(e + 0xC4); if (!m8(e + 0x5C) || m8(e + 0x5D) || j < 6 || j > 0xD || (!pass && m32(e + 0x54) != m32(u + 0x54)) || !breaks(c, e)) continue;
            const float *a = gp<float>(e + 0xFC), *b = gp<float>(u + 0xFC), d = (a[0] - b[0]) * (a[0] - b[0]) + (a[2] - b[2]) * (a[2] - b[2]); if (d < near_) { near_ = d; ship = e; } }
        step = ship ? 1 : 2; since = t; glog("MISSION act %s: %s, kind %X, hp %.0f", what, !ship ? "no ship that can break" : ship == u ? "the player's own ship" : "another ship, the nearest", ship ? m32(ship + 0xC4) : 0, ship ? *gp<float>(ship + 0x370) : 0);
        if (ship && ship != u) before_bow(c, u, ship); return false;
    }
    if (t - since < 4) return false; step = 2; glog("MISSION act now, selected %s", u == ship ? "yes" : "no");
    if (*what == 'b') gcall(c, 0x814520, {}, ship); else { const float d = 1e7f; gcall(c, m32(m32(ship) + 0x1AC), {*(const u32*)&d}, ship); }
    return true;
}
static void tick(Cpu& c) {   // one mission after the other: start, "any key", play, leave, menu, next one
    static s32 last = -1; static u32 n, frames, still, w0, fshown, wshown, step0; static bool simulated, over, ended; static float t0, shown, seen; static int keys, count;
    if (g_vtime) g_vtime += 500000;
    const u32 g = m32(0xE188A8); const s32 st = ok(g) ? (s32)m32(g + 0x5D4) : -1; const float t = clock_(); const u32 now = GetTickCount();
    if (st != last) { glog("MISSION game state %d -> %d  (clock %.3f)", last, st, t); last = st; n = 0; keys = 0;
        if (st == 0x0D && g_fixed) same_start(c, true);
        if (st == 0x0D && g_load_delay) { const u32 d = g_load_delay; g_load_delay = 0; glog("PLANT load_delay: the end of the load held %u s (a slow load for the runner test)", d); Sleep(d * 1000); }
        if (st == 0x0D) { t0 = shown = clock_(); w0 = wshown = now; frames = fshown = still = 0; simulated = over = false; step0 = ~0u; glog("MISSION loaded: id %s", str(g + 0x2198).c_str()); }
        if (ended && (st == 4 || st == 5)) glog("MISSION back at the menu"); }
    ++n;
    if ((st == 4 || st == 5) && n >= (count ? 120u : 30u) && tree()) {
        static bool done; static std::string want = "?"; if (want == "?") { want = next_(); done = want.empty(); }
        if (!done) { if (want.empty()) { done = true; glog("MISSION all missions done, %u frames of the menu after the last one: end of the test", n); if (g_end == 3) { glog("MISSION end=3: the menu is the player's now, the input script ends the game"); return; } if (g_end == 2) { glog("MISSION real exit: the flag of both quit questions (0x57D3B0, 0x4BBC50)"); m8(0xE1AE75) = 1; return; } boot_report("end of the test"); quit_all(0, "end of the test"); } n = 0; ++count; ended = false; if (g_fixed) same_start(c, false); start(c, want); want = next_(); } }
    if (st == 0x0C && n >= 20 && keys < 3 && (n - 20) % 180 == 0) { ++keys; glog("MISSION any key (0x4DA6C0), try %d", keys); gcall(c, 0x4DA6C0, {}, g); }
    if (st != 0x0D) return;
    ++frames;
    if (formation_tick(c, t)) return;
    if (t != seen) { seen = t; still = 0; } else if (++still == 30) { still = 0; g_enter = true; if (++presses < 40) glog("MISSION the game waits at %.2f: Enter", t); }   // a tutorial text holds the game until the player presses Enter
    if (!simulated && t > t0) { simulated = true; glog("MISSION first simulated frame: clock %.4f -> %.4f, frame %u", t0, t, frames); }
    if (g_dump) { const u32 s = m32(0xF876B0); if (step0 == ~0u || s < step0) step0 = s; static u32 d = ~0u; const u32 k = (s - step0) / g_dump; if (s != step0 && k != d) { d = k; world(s); } }
    if (t - shown >= 10) { glog("MISSION played %.1f s game time, %u frames, %.1f s real, %.1f frames/s", t - t0, frames, (now - w0) / 1000.0, (frames - fshown) * 1000.0 / (now - wshown + 1)); shown = t; fshown = frames; wshown = now; }
    static LARGE_INTEGER q0, f; LARGE_INTEGER q; QueryPerformanceCounter(&q); if (!f.QuadPart) QueryPerformanceFrequency(&f); static double sum, wsum, worst, peak; static u32 cnt, wcnt; static u32 emax;
    if (frames <= 2) { sum = wsum = worst = peak = 0; cnt = wcnt = emax = 0; } else { const double ms = (q.QuadPart - q0.QuadPart) * 1000.0 / f.QuadPart; sum += ms; ++cnt; wsum += ms; ++wcnt; if (ms > peak) peak = ms; if (wsum >= 10000) { if (wsum / wcnt > worst) worst = wsum / wcnt; wsum = 0; wcnt = 0; } }
    q0 = q; const u32 w = m32(g + 0x19CC), ch = ok(w) ? m32(w + 4) : 0, ents = ok(ch) ? m32(ch + 8) : 0; if (ents > emax) emax = ents;
    static u32 upd, prm, eom; static u64 kinds; if (frames <= 1) { upd = prm = eom = 0; kinds = 0; } if (const u32 u = m32(0xE188D8); ok(u) && m8(u + 0x5C) && !m8(u + 0x5D)) { ++upd; const u32 k = m32(u + 0xC4); if (k < 64) kinds |= 1ull << k; }   // the player's unit over the whole mission
    static u32 none, sw; if (frames <= 1) none = sw = 0; if (act(c, t) || m32(0xE188D8)) none = 0; else if (upd && ++none % 60 == 0) { const u32 r = m32(0xE198C4), h = ok(r) ? m32(r + 0x40) : 0; if (ok(h)) { gcall(c, 0x6485A0, {}, h); if (++sw < 20) glog("MISSION no unit at %.1f s (it was lost): switched to the next one, now kind %X", t - t0, m32(0xE188D8) ? m32(m32(0xE188D8) + 0xC4) : 0); } }   // "Switch Unit To Continue": what 0x565D80 does on the key
    if (const u32 p = m32(0xE18E6C); ok(p) && m8(p + 4)) { if (!prm++) glog("MISSION prompt open at %.1f s (frame %u): the mission waits for an answer", t - t0, frames); } if (m32(g + 0x7188)) { if (!eom++) glog("MISSION ended by itself at %.1f s", t - t0); }
    if (!over && t - t0 >= g_play) { const u32 pu = m32(0xE188D8); glog("MISSION RESULT %s: %.0f s game time in %.0f s real, %u frames, frame time mean %.1f ms, worst 10 s %.1f ms, longest frame %.0f ms, entities now %u, most %u, player unit alive in %.0f %% of the frames, prompt open in %.0f %%, mission ended in %.0f %%, kinds %llX, now %s kind %X hp %.0f", str(g + 0x2198).c_str(), t - t0, (now - w0) / 1000.0, frames, sum / (cnt + !cnt), worst, peak, ents, emax, 100.0 * upd / frames, 100.0 * prm / frames, 100.0 * eom / frames, kinds, ok(pu) ? "yes" : "none", ok(pu) ? m32(pu + 0xC4) : 0, ok(pu) ? *gp<float>(pu + 0x370) : 0.0f); over = true; glog("MISSION %.0f s played", g_play); boot_report("played"); if (g_end) { ended = true; glog("MISSION quit, as the pause menu does (0x4D7970 EndScene(1))"); gcall(c, 0x4D7970, {1}, g); } }
}
// fixed=1: every mission frame lasts 0.05 s of game time (the game's own upper limit, 0x4C6E30), however fast the PC is = the same steps in every run
// 21/12: wrapped round what runs at 0x4C6E30 after replace_install (the C++ port Game_ScaleFrameDelta in b1106 builds, else the translation), no longer set_fn + core_fn:
// set_fn took the address from the port (boot.exe: "set_fn 004C6E30 by Game_ScaleFrameDelta refused: belongs to frame time", REFUSED in every speed / fixed flight) and ran the old code.
Fn wrap_fn(u32 va, Fn f); void (**after_replace_slot())();
static Fn g_dt_body; static void (*g_after_prev)();
static unsigned g_dt_n, g_dt_clamp; static double g_dt_sum, g_dt_max; static DWORD g_dt_t0;
static void dt_stats(float raw) {   // real frame time in battle (state 0Dh): every 60 s of wall time one line; clamped = frames over 0.05 s, where the game cuts the step (the speed factor then no longer holds)
    ++g_dt_n; g_dt_sum += raw; if (raw > g_dt_max) g_dt_max = raw; if (raw > 0.05f) ++g_dt_clamp;
    const DWORD now = GetTickCount(); if (!g_dt_t0) g_dt_t0 = now;
    if (now - g_dt_t0 >= 60000) { glog("FRAMES speed %.2f: %u frames in battle, mean %.1f ms (%.1f fps), max %.1f ms, clamped (>50 ms) %u", g_speed, g_dt_n, 1000 * g_dt_sum / g_dt_n, g_dt_n / g_dt_sum, 1000 * g_dt_max, g_dt_clamp); g_dt_n = g_dt_clamp = 0; g_dt_sum = g_dt_max = 0; g_dt_t0 = now; }
}
static void dt_(Cpu& c) { const u32 p = m32(c.esp + 4), g = m32(0xE188A8); const bool battle = ok(g) && m32(g + 0x5D4) == 0x0D; if (battle && ok(p)) dt_stats(*gp<float>(p)); if (g_fixed && ok(p) && battle) *gp<float>(p) = 1.0f; g_dt_body(c); if (g_speed != 1 && battle) *gp<float>(g + 0x21F0) *= g_speed; }   // speed=2: the result times 2, as the game's own key times 10 / 30 does
static void dt_install() { if (g_after_prev) g_after_prev(); g_dt_body = wrap_fn(0x4C6E30, dt_); glog("autostart: frame time wrapped at 004C6E30 (speed %.2f, fixed %d): %s", g_speed, (int)g_fixed, g_dt_body ? "ok" : "FAILED, no function there"); }
static void frame(Cpu& c) { g_frame_body(c); const Cpu k = c; c.esp -= 256; tick(c); const u16 cw = c.cw; c = k; c.cw = cw; }
// 24/12: both go round what runs after the rows (as dt_install). Before, set_fn took the two addresses, the C++ rows were refused and every flight of the driver ran the translation there
static void (*g_driver_prev)();
static void driver_install() {
    if (g_driver_prev) g_driver_prev();
    g_frame_body = wrap_fn(0x737A50, frame); g_key_body = wrap_fn(0x535EE0, key_);
    if (!g_frame_body || !g_key_body) gstop(nullptr, "autostart: no function at %s", g_frame_body ? "00535EE0" : "00737A50");
}
void load_delay_setup(const std::string& v) { if (!v.empty()) g_load_delay = (u32)atoi(v.c_str()); }
void autostart(const std::string& mission, const std::string& play, const std::string& end, const std::string& dump, const std::string& fixed, const std::string& speed, const std::string& resume) {
    if (!speed.empty()) g_speed = (float)atof(speed.c_str()); g_fixed = fixed == "1";
    if (g_fixed || !speed.empty()) { void (**slot)() = after_replace_slot(); g_after_prev = *slot; *slot = dt_install; }   // also in menu-driven flights (mission NONE: Duel, Siege): the battle clock runs N times faster; speed=1 only logs FRAMES
    if (mission.empty()) return;   // class 45: without mission= (the owner's own game) nothing of the test driver is installed; before 15/12 it left every mission after play= (60 s) of game time
    g_want = mission; if (!play.empty()) g_play = atof(play.c_str()); if (!end.empty()) g_end = atoi(end.c_str()); if (!dump.empty()) g_dump = (u32)atoi(dump.c_str());
    void (**slot)() = after_replace_slot(); g_driver_prev = *slot; *slot = driver_install; g_resume = resume == "1"; 
}
}
