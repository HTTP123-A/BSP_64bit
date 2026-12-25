// formation_test.cpp - test.ini formation=SECONDS (B20.11 deployzoom, own/menu/formation_view.cpp): a flight of the formation screen.
// SECONDS of game time after the player steers a ship, the screen
// opens as Orders > Formations does: HudOrder_OpenSubmenu 5F98B0 (screens 3Bh, 2Ah = HudFormationScreen, 49h on level 3; called by the
// order menu 5FC39B only when the unit is a ship with a group), the GUI cursor goes to the middle of the screen and the test driver stops
// pressing Enter (autostart.cpp) until the end. The screen counts as open only when its Enter (53A4D0) took the player's group (+138h);
// a ship with no group: Enter closes the screen again (CollapseOverlays) and the driver says FAIL after 10 s.
// train1 (24.12): the driver called InGameInterface virtual 4 (= 68ACA0 ApplyPendingInterface) with 42: that is the INTERFACE code 42
// (the no-unit spectator HUD: level 1 = 2Ch, 29h, 49h), not the screen 42; the formation screen was never entered ("group of -1") and
// formation_view never ran. formation=SECONDS:old = PLANT: the old call again; the driver must then say FAIL (screen not entered).
// The keys come from hidden_run.ps1 steps ('=' / '-' as a player presses them). The module's own lines ("formation_view: zoom ...") and these:
//   FORMTEST opened ...             the screen is up, its box at zoom 1 (the steps wait for this line)
//   FORMTEST seen zoom in / out     the box shrank / grew (read from the screen object, not from the module)
//   FORMTEST cursor on member ...   after zoom in, out and in again (2 s still): the cursor is put on a member ship (the steps then press,
//                                   move and release the left mouse button)
//   FORMTEST drop ... PASS / FAIL   after the release: the ship's new place, put through the game's own mapping of 53A8E0 (place / box + 0.5)
//                                   with the box as it is now, lands under the cursor (within 0.01 of the screen), and it moved
#include "../runtime/guest.h"
#define NOMINMAX
#include <windows.h>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <string>
namespace x32 {
void (**after_replace_slot())();   // api.cpp
namespace {
float g_after = -1; bool g_plant_old;   // formation=S:old = PLANT (the train1 call: interface 42)
bool ok(u32 p) { return p >= 0x10000 && p < 0xE0000000; }
u32 bits(float f) { u32 u; memcpy(&u, &f, 4); return u; }
constexpr u32 kScreen = 0xE18B60 + 4 * 42;                 // the table of screens (var::screens::table) at the formation screen's number
constexpr u32 kOpenFormations = 0x5F98B0;   // HudOrder_OpenSubmenu (cdecl, no arguments)
constexpr u32 kIface = 0xE198C4, kGuiManagerOf = 0x4C12B0, kSetCursor = 0xAA1FA0, kMemberRecordAt = 0x70D070;
struct Member { s32 index = -1; float fx = 0, fz = 0; };
// the screen's updates (53A8E0, HudFormationScreen_Update: formation_view runs in it) counted by a wrap: the screen object and its +138h stay
// after the screen is closed, only the updates tell that it is up (train 2 FV_lg_H2: entered at 10.5 s, closed again by the mission's fade
// at once, the pictures show the ship view, the driver did not see it)
Fn g_update_body; void (*g_after_prev)(); volatile u32 g_updates;
void update_(Cpu& c) { ++g_updates; g_update_body(c); }
void update_install() { if (g_after_prev) g_after_prev(); g_update_body = wrap_fn(0x53A8E0, update_); glog("FORMTEST update of the formation screen wrapped at 0053A8E0: %s", g_update_body ? "ok" : "FAILED, no function there"); }
void cursorAt(Cpu& c, float x, float y) { const u32 m = gcall(c, kGuiManagerOf, {}, 0); if (ok(m)) gcall(c, kSetCursor, {bits(x), bits(y)}, m); }
void cursorOf(Cpu& c, float& x, float& y) { const u32 m = gcall(c, kGuiManagerOf, {}, 0); x = ok(m) ? *gp<float>(m + 0x5C) : -1; y = ok(m) ? *gp<float>(m + 0x60) : -1; }
// the game's own mapping of 53A8E0 before B20.11, with the box the screen has now (the view's centre stays on the leader: the zooms are
// made with the cursor in the middle, and the module keeps the point under the cursor)
void mapping(u32 s, float fx, float fz, float& sx, float& sy) { sx = 0.5f - fx / *gp<float>(s + 0x30); sy = 0.5f + fz / *gp<float>(s + 0x34); }
bool place(Cpu& c, u32 s, s32 i, Member& m) {
    const u32 group = m32(s + 0x138); if (!ok(group) || i >= (s32)m32(group + 0x4F8)) return false;
    const u32 r = gcall(c, kMemberRecordAt, {(u32)i}, group); if (!ok(r) || !ok(m32(r)) || m32(r) == m32(group + 0x14)) return false;
    m.index = i; m.fx = *gp<float>(r + 0x10); m.fz = *gp<float>(r + 0x20); return true;
}
}  // namespace
void formation_setup(const std::string& v) { if (!v.empty()) { g_after = (float)atof(v.c_str()); g_plant_old = v.find(":old") != std::string::npos; void (**slot)() = after_replace_slot(); g_after_prev = *slot; *slot = update_install; } }
// true while the test runs: autostart.cpp then leaves the frame alone (no Enter for a still clock: the screen may hold the game)
bool formation_tick(Cpu& c, float t) {
    if (g_after < 0) return false;
    static int phase; static float since = -1, h1, hmin, hmax, nogroup = -1; static DWORD at, upAt; static Member mem; static bool dragged; static u32 ups, ups0;
    const u32 s = m32(kScreen); const DWORD now = GetTickCount();
    if (phase == 9) return true;
    if (g_updates != ups) { ups = g_updates; upAt = now; }
    const bool up = !g_update_body || now - upAt < 500;               // updated within the last 0.5 s (no wrap: not judged)
    if (phase >= 2 && g_update_body && now - upAt > 2000) { glog("FORMTEST FAIL: the formation screen closed (no update for 2 s, %u updates since the open) in phase %d", ups - ups0, phase); phase = 9; return true; }
    if (phase == 0) {
        const u32 u = m32(0xE188D8); if (!ok(u) || m8(u + 0x5D)) return false;
        if (since < 0 || t < since) since = t; if (t - since < g_after) return false;
        // a ship (virtual 5Ch IsKind 6), as the order menu (5FC36D) asks. Its group is NOT read from the guest word +284h: the group lives in the
        // native RoleState (own/ships/role_state.cpp roleOf, the C++ of UnitGroup_InitWithLeader / AddMember writes it there), +284h of the
        // guest object stays 0 (train 2 flight FV_lg_P1, USN13: Enterprise +284h = 0 for 120 s). The screen's Enter (53A4D0, C++) takes the
        // native group into +138h: that is the proof below (phase 1).
        const bool ship = (gcall(c, m32(m32(u) + 0x5C), {6}, u) & 0xFF) != 0;
        if (!ship) { if (nogroup < 0) { nogroup = t; glog("FORMTEST waits: the player's unit %08X is no ship", u); }
            if (t - nogroup > 120) { glog("FORMTEST FAIL: the player's unit was no ship for 120 s (wrong mission for this test?)"); phase = 9; } return false; }
        if (g_plant_old) { const u32 iface = m32(kIface); if (!ok(iface)) return false;
            gcall(c, m32(m32(iface) + 4 * 4), {42, 0}, iface); glog("FORMTEST PLANT asked the old way: InGameInterface virtual 4 (68ACA0) with interface 42 at %.1f s", t); }
        else { gcall(c, kOpenFormations, {}, 0); glog("FORMTEST asked for the formation screen (HudOrder_OpenSubmenu 5F98B0, as Orders > Formations) at %.1f s: ship %08X (guest +284h %08X)", t, u, m32(u + 0x284)); }
        phase = 1; at = now; ups0 = g_updates; return true;
    }
    if (!ok(s)) { if (now - at > 10000 && phase == 1) { glog("FORMTEST FAIL: no formation screen after 10 s"); phase = 9; } return true; }
    const float w = *gp<float>(s + 0x30), h = *gp<float>(s + 0x34);
    if (phase == 1) {
        // open = its Enter (53A4D0) took the player's group: the screen object alone exists from the start (screens table), it proves nothing
        const u32 group = m32(s + 0x138);
        if (!ok(group) || now - at < 1500 || !(h > 1) || !up || (g_update_body && ups - ups0 < 10)) {
            if (now - at > 10000) { glog("FORMTEST FAIL: the formation screen was not up in 10 s (screen %08X group %08X, %u updates%s: no Enter, the player's ship has no unit group, or it closed again)", s, group, ups - ups0, up ? "" : ", none in the last 0.5 s"); phase = 9; }
            return true; }
        cursorAt(c, 0.5f, 0.5f); h1 = hmin = hmax = h; phase = 2; at = now;
        glog("FORMTEST opened screen %08X: box %.0f x %.0f m, circle radius %.0f m (%.0f %% of the box height), group of %d, cursor centred", s, w, h, *gp<float>(s + 0x90),
             200 * *gp<float>(s + 0x90) / h, (s32)m32(group + 0x4F8));
        return true;
    }
    if (phase >= 2 && phase <= 4) {   // zoom in, then out, then in again
        if (phase == 2 && h < h1 / 1.5f) { phase = 3; glog("FORMTEST seen zoom in: box %.0f x %.0f m (x%.2f)", w, h, h1 / h); }
        else if (phase == 3 && h > h1 / 0.75f) { phase = 4; glog("FORMTEST seen zoom out: box %.0f x %.0f m (x%.2f)", w, h, h1 / h); }
        else if (phase == 4 && h < h1 / 1.6f) { phase = 5; at = now; glog("FORMTEST seen zoom in again: box %.0f x %.0f m (x%.2f)", w, h, h1 / h); }
        if (h < hmin) hmin = h; if (h > hmax) hmax = h;
        // the keys of the steps take ~31 s: without all three zooms after 45 s say so and go on to the drag (its own verdict)
        if (phase <= 4 && now - at > 45000) { glog("FORMTEST FAIL: zoom in / out / in not all seen in 45 s (phase %d, range x%.2f .. x%.2f): on to the drag", phase, h1 / hmax, h1 / hmin); phase = 5; at = now; }
        return true;
    }
    if (phase == 5) {
        static float last; if (h != last) { last = h; at = now; } if (now - at < 2000) return true;
        // the member farthest from the middle that is still well inside the screen
        float best = -1; Member m;
        for (s32 i = 0; i < 64; ++i) if (place(c, s, i, m)) { float sx, sy; mapping(s, m.fx, m.fz, sx, sy); const float d = std::hypot(sx - 0.5f, sy - 0.5f);
            if (sx > 0.2f && sx < 0.8f && sy > 0.2f && sy < 0.8f && d > best) { best = d; mem = m; } }
        if (best < 0) { glog("FORMTEST FAIL: no member on the screen at x%.2f", h1 / h); phase = 9; return true; }
        float sx, sy; mapping(s, mem.fx, mem.fz, sx, sy); cursorAt(c, sx, sy); phase = 6; at = now;
        glog("FORMTEST cursor on member %d: place %.1f %.1f m, screen %.4f %.4f, zoom x%.2f (range seen x%.2f .. x%.2f)", mem.index, mem.fx, mem.fz, sx, sy, h1 / h, h1 / hmax, h1 / hmin);
        return true;
    }
    if (phase == 6) {
        const bool drag = m8(s + 0x7C) != 0;
        if (drag && !dragged) { dragged = true; glog("FORMTEST drag started: selected %d", (s32)m32(s + 0x8C)); }
        if (dragged && !drag) {
            Member after; float cx, cy, sx, sy; cursorOf(c, cx, cy);
            if (!place(c, s, mem.index, after)) { glog("FORMTEST FAIL: member %d gone after the drop", mem.index); phase = 9; return true; }
            mapping(s, after.fx, after.fz, sx, sy); const float off = std::hypot(sx - cx, sy - cy), moved = std::hypot(after.fx - mem.fx, after.fz - mem.fz);
            glog("FORMTEST drop %s: member %d place %.1f %.1f -> %.1f %.1f m (moved %.1f m) at zoom x%.2f: the game's mapping puts it at %.4f %.4f, cursor %.4f %.4f, off %.4f",
                 off < 0.01f && moved > 1.0f ? "PASS" : "FAIL", mem.index, mem.fx, mem.fz, after.fx, after.fz, moved, h1 / h, sx, sy, cx, cy, off);
            phase = 9;
        }
        if (!dragged && now - at > 30000) { glog("FORMTEST FAIL: no drag within 30 s of the cursor on the member"); phase = 9; }
    }
    return true;
}
}  // namespace x32
