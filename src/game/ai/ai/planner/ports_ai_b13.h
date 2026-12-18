// port_ai_1211 lượt 4B (claude3, 11/12/2026): AI cluster ports, batch 13 (HUD/camera).
// Translated from bsp_vanilla.exe machine code (work/asm11/<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b12.h"

namespace aip {

static const uint32_t B13_PLAYER = ::game::exe::var::playerObject, B13_SESSION = ::game::exe::var::theGame;

// signed (end - begin) / 24 as the exe computes it (imul 2AAAAAABh, sar 2, + sign): vector of 18h-byte records
inline int32_t b13_div24(uint32_t diff) { return (int32_t)diff / 24; }
template <class M> inline int32_t b13_count24(M& m, uint32_t v) {
    uint32_t b = m.u32(v);
    return b ? b13_div24(m.u32(v + 4) - b) : 0;
}

// player command-applies test shared by 523130 / 526720: picks the command object (E08F78 when the session flag
// +19C4h is set and vt+5Ch(6) and vt+16Ch(CECCA8, unit) accept, else E08EF8), then vt+16Ch(cmd->vt+4(unit)).
template <class M> inline bool b13_cmd_ok(M& m, uint32_t u, uint32_t& cmd) {
    uint32_t c = m.u32(B13_PLAYER);
    cmd = ::game::exe::var::orders;
    if (m.u8(m.u32(B13_SESSION) + 0x19C4)) {
        if ((uint8_t)m.call(m.u32(m.u32(c) + 0x5C), c, {6}) &&
            (uint8_t)m.call(m.u32(m.u32(c) + 0x16C), c, {::game::exe::var::strings::attackMove, u}))
            cmd = ::game::exe::var::attackMoveOrder;
        c = m.u32(B13_PLAYER);
    }
    uint32_t vf = m.u32(m.u32(c) + 0x16C);
    uint32_t r = m.call(m.u32(m.u32(cmd) + 4), cmd);   // 526892: u is pushed before this getter but is argument 2 of vf +16Ch (L 13/12, user crash 02:31)
    c = m.u32(B13_PLAYER);
    return (uint8_t)m.call(vf, c, {r, u}) != 0;
}

// player unit the pick screens measure from: vt+5Ch(5) ? player : vt+5Ch(18h) ? [player+3D0h] : 0
template <class M> inline uint32_t b13_pick_self(M& m) {
    uint32_t c = m.u32(B13_PLAYER);
    if ((uint8_t)m.call(m.u32(m.u32(c) + 0x5C), c, {5})) return c;
    if ((uint8_t)m.call(m.u32(m.u32(c) + 0x5C), c, {0x18})) return m.u32(c + 0x3D0);
    return 0;
}

// 00523020 BSP_HudUnitPickScreen_FindMemberTarget: thiscall(screen, a), RET 4 -> EAX (best unit, written by
// ConsiderUnit 522F10 into the local; best distance starts at [CE4970]). Walks the session unit list
// [[E188A8]+19BCh] (+4 next, +8 unit); a squadron (vt+5Ch(18h)) is expanded into its members +3D0h (<= 5).
template <class M> uint32_t hud_findmember_523020(M& m, uint32_t t, const uint32_t* a) {
    uint32_t L = m.local(8);              // +0 best unit, +4 best distance
    m.w32(L, 0);
    m.w32(L + 4, m.u32(::game::exe::var::rdata::rdata_CE4970));
    uint32_t sel = b13_pick_self(m);
    uint32_t node = m.u32(m.u32(B13_SESSION) + 0x19BC);
    if (!node) return 0;
    do {
        uint32_t e = m.u32(node + 8);
        if ((uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {0x18})) {
            for (uint32_t i = 0; (int32_t)i < (int32_t)m.u32(e + 0x3CC); ++i) {
                uint32_t u = i <= 4 ? m.u32(e + 0x3D0 + 4 * i) : 0;
                m.call(::game::exe::fn::menu::HudUnitPickScreen_ConsiderUnit, t, {u, a[0], L + 4, 5, sel, L});
            }
        } else {
            m.call(::game::exe::fn::menu::HudUnitPickScreen_ConsiderUnit, t, {e, a[0], L + 4, 5, sel, L});
        }
        node = m.u32(node + 4);
    } while (node);
    return m.u32(L);
}

// pose refresh as the HUD inlines it (byte +C8h clear): parent +3Ch refreshed, world = parent * local (413920)
// or the local +74h, copied into +CCh (4134F0); +C8h = 1, +10Ch = 0
template <class M> inline void b13_pose_refresh(M& m, uint32_t e) {
    if (m.u8(e + 0xC8)) return;
    uint32_t p = m.u32(e + 0x3C);
    if (p) m.call(::game::exe::fn::entity::refreshWorld, p);
    p = m.u32(e + 0x3C);
    uint32_t src;
    if (p) { uint32_t mt = m.local(0x40); src = m.call(::game::exe::fn::ship::multiplied, e + 0x74, {mt, p + 0xCC}); }
    else src = e + 0x74;
    m.call(::game::exe::fn::other::BSP_Matrix_Copy4x4X87, e + 0xCC, {src});
    m.w8(e + 0xC8, 1);
    m.w8(e + 0x10C, 0);
}

// 005224C0 BSP_Squadron_MemberNearestScreenCentre: thiscall (ECX unused)(squadron), RET 4 -> EAX = index of the
// member whose projected screen point (638E50, fastcall ECX = pos +FCh, EDX = out x,y) has the smallest
// |x - c| + |y - c| (c = double [D7A280]; |v| as v > 0 ? v : K - v with K = [D7A208]); 0 when none is below [CE3930].
template <class M> uint32_t hud_nearestcentre_5224c0(M& m, uint32_t, const uint32_t* a) {
    uint32_t s = a[0];
    float best = a3::bitsf(m.u32(::game::exe::var::rdata::rdata_CE3930));
    uint32_t res = 0;
    if ((int32_t)m.u32(s + 0x3CC) <= 0) return 0;
    uint32_t P = m.local(8);
    for (uint32_t i = 0; (int32_t)i < (int32_t)m.u32(s + 0x3CC); ++i) {
        uint32_t e = i <= 4 ? m.u32(s + 0x3D0 + 4 * i) : 0;
        b13_pose_refresh(m, e);
        m.callr(::game::exe::fn::hud::project, e + 0xFC, P, {});
        double c = m.f64(::game::exe::var::rdata::rdata_D7A280);
        float K = a3::bitsf(m.u32(::game::exe::var::rdata::rdata_D7A208));
        float dx = (float)xr_sub(m, (double)q(m.u32(P)), c);
        float dy = (float)xr_sub(m, (double)q(m.u32(P + 4)), c);
        float adx = dx > 0.0f ? dx : K - dx;
        float ady = dy > 0.0f ? dy : K - dy;
        double sum = xm_add(m, (double)ady, adx);
        if ((double)q(a3::fbits(best)) > sum) {
            best = (float)xm_add(m, (double)ady, adx);
            res = i;
        }
    }
    return res;
}

// 00535F50 BSP_HudFormationScreen_DragPickNearestMember: thiscall(screen), RET 0 -> AL (1 when a member was picked).
// Member screen point = (-x / w + c, -(-z) / h + c) (rec +10h / +20h, w/h = screen +30h / +34h, c = [D7A280]);
// distance to the GUI cursor (gui +5Ch/+60h) below [CE3DB8] picks it: index -> +8Ch and listbox +ACh, +7Ch = 1,
// cursor moved onto the member.
template <class M> uint32_t hud_dragpick_535f50(M& m, uint32_t t, const uint32_t*) {
    float best = a3::bitsf(m.u32(::game::exe::var::rdata::rdata_CE3DB8));
    uint32_t res = 0;
    uint32_t g = m.u32(t + 0x138);
    uint32_t lead = m.u32(g + 0x14);
    if (!m.u8(lead + 0xC8)) m.call(::game::exe::fn::entity::refreshWorld, lead);
    g = m.u32(t + 0x138);
    int32_t n = (int32_t)m.u32(g + 0x4F8);
    uint32_t gui = m.call(::game::exe::fn::gui::managerOf, g);
    uint32_t cx = m.u32(gui + 0x5C), cy = m.u32(gui + 0x60);
    if (n <= 0) return 0;
    for (int32_t i = 0; i < n; ++i) {
        uint32_t rec = m.call(::game::exe::fn::unitGroup::memberRecordAt, m.u32(t + 0x138), {(uint32_t)i});
        uint32_t e = m.u32(rec);
        if (!e) continue;
        uint32_t grp = m.u32(t + 0x138);
        if (e == m.u32(grp + 0x14)) continue;
        uint32_t ax = a3::fbits(-q(m.u32(rec + 0x10)));
        uint32_t az = a3::fbits(-q(m.u32(rec + 0x20)));
        double c = m.f64(::game::exe::var::rdata::rdata_D7A280);
        double vx = xm_div(m, (double)q(ax), m.f32(t + 0x30));
        float sx = (float)xr_add(m, vx, c);
        double vy = xm_div(m, (double)-q(az), m.f32(t + 0x34));
        float sy = (float)xr_add(m, c, vy);
        float dx = (float)xm_sub(m, (double)q(a3::fbits(sx)), a3::bitsf(cx));
        float dy = (float)xm_sub(m, (double)q(a3::fbits(sy)), a3::bitsf(cy));
        double xx = xr_mul(m, (double)q(a3::fbits(dx)), (double)q(a3::fbits(dx)));
        double yy = xr_mul(m, (double)q(a3::fbits(dy)), (double)q(a3::fbits(dy)));
        float d2 = (float)xr_add(m, yy, xx);
        float dist;
        if ((double)q(a3::fbits(d2)) > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
            m.call(::game::exe::fn::libcrt::sqrt, 0);
            dist = (float)std::sqrt((double)d2);
        } else {
            dist = 0.0f;
        }
        if (!((double)q(a3::fbits(best)) > (double)q(a3::fbits(dist)))) continue;
        uint32_t idx = m.call(::game::exe::fn::other::BSP_UnitGroup_IndexOfMember, grp, {e});
        m.w32(t + 0x8C, idx);
        m.call(::game::exe::fn::listbox::selectRow, m.u32(t + 0xAC), {idx});
        best = dist;
        m.w8(t + 0x7C, 1);
        res = 1;
        uint32_t gm = m.call(::game::exe::fn::gui::managerOf, 0);
        m.call(::game::exe::fn::hud::BSP_GuiManager_SetCursorPosition, gm, {a3::fbits(sx), a3::fbits(sy)});
    }
    return res;
}

// 00523130 BSP_HudUnitPickScreen_FindCommandTarget: thiscall(screen, uint32_t* out_cmd), RET 4 -> EAX (best unit).
// Session units of class rank >= 2 (record +1E8h + 34h * class, +10h ? +8 : +4), detected by the picker
// (804350, EDX = unit), accepted by the player command, nearest to the screen centre (522050 ST0 < best,
// start [CE4970]) and in line of sight (5220C0): *out_cmd = command object.
template <class M> uint32_t hud_findcmd_523130(M& m, uint32_t t, const uint32_t* a) {
    float best = a3::bitsf(m.u32(::game::exe::var::rdata::rdata_CE4970));
    uint32_t res = 0;
    uint32_t sel = b13_pick_self(m);
    uint32_t node = m.u32(m.u32(B13_SESSION) + 0x19BC);
    if (!node) return 0;
    do {
        uint32_t s = m.u32(B13_SESSION);
        uint32_t cls = m.u32(m.u32(s + m.u32(s + 0x18EC) * 4 + 0x18CC) + 0x28);
        uint32_t u = m.u32(node + 8);
        uint32_t rec = cls * 0x34 + u + 0x1E8;
        int32_t rank = (int32_t)(m.u8(rec + 0x10) ? m.u32(rec + 8) : m.u32(rec + 4));
        uint32_t cmd;
        if (rank >= 2 && (uint8_t)m.callr(::game::exe::fn::other::BSP_Unit_SensorsDetectUnit, sel, u, {5}) && b13_cmd_ok(m, u, cmd)) {
            if (!m.u8(u + 0xC8)) m.call(::game::exe::fn::entity::refreshWorld, u);
            float d = m.callf(::game::exe::fn::hud::BSP_HudUnitPickScreen_ScreenCentreDistanceSq, t, {u + 0xFC});
            if ((double)q(a3::fbits(best)) > (double)q(a3::fbits(d)) && (uint8_t)m.call(::game::exe::fn::entity::isInSight, t, {u})) {
                res = u;
                m.w32(a[0], cmd);
                best = d;
            }
        }
        node = m.u32(node + 4);
    } while (node);
    return res;
}

// 00526720 BSP_HudUnitPickScreen_CycleTarget: thiscall(screen), RET 0. Candidate vector +C8h/+CCh (18h-byte
// records, unit at +14h), cursor +D4h. Refreshes the list (526180 when the owner +C0h is still the player and it
// controls a target, else 525170 / owner = player / 525F80), steps the cursor until a unit accepts the player
// command (IssueCommand 77D600 with a 18h command struct; +D8h = 1); nothing found: owner 0, list erased, cursor -1.
// Always ends with the debug print 4254B0("...", cursor, count, name).
template <class M> uint32_t hud_cycle_526720(M& m, uint32_t t, const uint32_t*) {
    uint32_t v = t + 0xC8;
    if ((uint8_t)m.callr(::game::exe::fn::unit::directorAllows, 2, m.u32(B13_PLAYER), {})) {
        uint32_t c = m.u32(B13_PLAYER);
        if (m.u32(t + 0xC0) == c && m.call(::game::exe::fn::ai::BSP_ControlledTarget, c)) {
            m.call(::game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList, t);
        } else {
            m.call(::game::exe::fn::menu::fn_525170, t + 0xC0);
            m.w32(t + 0xC0, m.u32(B13_PLAYER));
            m.call(::game::exe::fn::hud::BSP_HudUnitPickScreen_CollectCandidates, t);
        }
        int32_t cnt = b13_count24(m, v);
        int32_t i = 0;
        bool found = false;
        for (; i < cnt; ++i) {
            uint32_t n = (uint32_t)b13_count24(m, v);
            uint32_t idx = (m.u32(t + 0xD4) + 1) % n;
            m.w32(t + 0xD4, idx);
            if (!m.u32(v) || !(idx < (uint32_t)b13_count24(m, v))) m.call(::game::exe::fn::crt::invalidParameter, 0);
            uint32_t u = m.u32(m.u32(v) + idx * 24 + 0x14);
            if (!u) continue;
            uint32_t cmd;
            if (!b13_cmd_ok(m, u, cmd)) continue;
            uint32_t S = m.local(0x18);
            m.w32(S + 8, m.u32(::game::exe::var::nowhere));
            m.w32(S + 0xC, m.u32(::game::exe::var::data::data_F87578));
            w16(m, S, 0);
            m.w32(S + 0x10, m.u32(::game::exe::var::data::data_F8757C));
            m.w32(S + 4, u);
            m.w8(S, 1);
            w16(m, S + 2, m.u16(u + 0x174));
            m.w32(S + 0x14, 0);
            uint32_t c2 = m.u32(B13_PLAYER);
            uint32_t r = m.call(m.u32(m.u32(c2) + 0x5C), c2, {0x18});
            m.call(::game::exe::fn::unit::orderGiven, m.u32(B13_PLAYER), {cmd, S, r});
            m.w8(t + 0xD8, 1);
            found = true;
            break;
        }
        if (!found && i == cnt) {
            uint32_t w = t + 0xC4;
            m.w32(t + 0xC0, 0);
            uint32_t last = m.u32(w + 8);
            if (m.u32(w + 4) > last) m.call(::game::exe::fn::crt::invalidParameter, 0);
            uint32_t first = m.u32(w + 4);
            if (first > m.u32(w + 8)) m.call(::game::exe::fn::crt::invalidParameter, 0);
            uint32_t it = m.local(4);
            m.call(::game::exe::fn::menu::fn_524DC0, w, {it, w, first, w, last});
            m.w32(t + 0xD4, 0xFFFFFFFFu);
        }
    }
    uint32_t name = ::game::exe::var::text::N_A;
    if (m.u32(v) && b13_count24(m, v)) {
        uint32_t k = m.u32(t + 0xD4);
        if (!m.u32(v) || !(k < (uint32_t)b13_count24(m, v))) m.call(::game::exe::fn::crt::invalidParameter, 0);
        uint32_t u = m.u32(m.u32(v) + k * 24 + 0x14);
        name = m.call(m.u32(m.u32(u) + 0x10), u);
    }
    uint32_t cnt2 = m.u32(v) ? (uint32_t)b13_count24(m, v) : 0;
    uint32_t cur = m.u32(t + 0xD4);
    m.call(::game::exe::fn::planes::complain, cur, {::game::exe::var::text::target_cycle_d_d_s, cur, cnt2, name});
    return 0;
}

// 00538D20 BSP_HudFormationScreen_CollectChildren: thiscall(screen, list), RET 4: list->add (4D6790) of the
// three child widgets +98h, +A0h, +A8h
template <class M> uint32_t hud_children_538d20(M& m, uint32_t t, const uint32_t* a) {
    m.call(::game::exe::fn::gui::addPage, a[0], {t + 0x98});
    m.call(::game::exe::fn::gui::addPage, a[0], {t + 0xA0});
    m.call(::game::exe::fn::gui::addPage, a[0], {t + 0xA8});
    return 0;
}

// 00538E30 BSP_HudFormationScreen_Construct: thiscall(screen), RET 0 -> EAX = screen. Base FrontEndScreen +
// Simple3dScene at +8, vtables CED6FC / +8 CED6F8 / +64h CED6E0 / +78h CED6CC, two std::map heads (+110h, +11Ch:
// node from 5359A0 with the nil flag +15h, links to itself, size 0), vector +12Ch, two lists (+194h 535720,
// +1A0h 5356C0), bytes +142h / +95h / +94h = 0.
template <class M> uint32_t hud_ctor_538e30(M& m, uint32_t t, const uint32_t*) {
    m.call(::game::exe::fn::other::BSP_FrontEndScreen_Construct, t);
    m.call(::game::exe::fn::other::BSP_Simple3dScene_Construct, t + 8);
    m.w32(t + 0x64, ::game::exe::vtable::Observer);
    m.w32(t + 0x68, 0);
    m.w32(t + 0x6C, 0);
    m.w32(t + 0x70, 0);
    m.w8(t + 0x74, 0);
    m.w32(t + 0x78, ::game::exe::vtable::ListListener);
    m.w32(t + 8, ::game::exe::var::rdata::rdata_CED6F8);
    m.w32(t, ::game::exe::var::rdata::rdata_CED6FC);
    m.w32(t + 0x64, ::game::exe::var::rdata::rdata_CED6E0);
    m.w32(t + 0x78, ::game::exe::var::rdata::rdata_CED6CC);
    for (uint32_t mp : {t + 0x110, t + 0x11C}) {
        uint32_t h = m.call(::game::exe::fn::other::fn_5359A0, mp);
        m.w32(mp + 4, h);
        m.w8(h + 0x15, 1);
        m.w32(m.u32(mp + 4) + 4, m.u32(mp + 4));
        m.w32(m.u32(mp + 4), m.u32(mp + 4));
        m.w32(m.u32(mp + 4) + 8, m.u32(mp + 4));
        m.w32(mp + 8, 0);
    }
    m.w32(t + 0x12C, 0);
    m.w32(t + 0x130, 0);
    m.w32(t + 0x134, 0);
    uint32_t h = m.call(::game::exe::fn::other::fn_535720, t + 0x194);
    m.w32(t + 0x198, h);
    m.w32(t + 0x19C, 0);
    h = m.call(::game::exe::fn::other::fn_5356C0, t + 0x1A0);
    m.w32(t + 0x1A4, h);
    m.w32(t + 0x1A8, 0);
    m.w8(t + 0x142, 0);
    m.w8(t + 0x95, 0);
    m.w8(t + 0x94, 0);
    return t;
}

// 00642960 BSP_InGameHudMarkers_AddSquadronMemberMarkers: thiscall(markers, squadron, u8 all, a2, a3, a4), RET 14h.
// Only when the squadron leader +3D0h is farther than sqrt-threshold [CE3820] from the player and the distance
// is not exactly [D7A218]: a marker (642040) per member (<= 5): with `all` the flight leaders (7B8AD0) get
// (1, a2, a3, a4 != 0, 2), else only the member nearest the screen centre (5224C0) gets (0, a2, a3, a4 != 0, 2);
// the others (0, 0, 0, 0, 2).
template <class M> uint32_t hud_squadmarkers_642960(M& m, uint32_t t, const uint32_t* a) {
    uint32_t sq = a[0];
    uint32_t near_ = m.call(::game::exe::fn::ai::BSP_Squadron_MemberNearestScreenCentre, m.u32(m.u32(::game::exe::var::view) + 0xCC), {sq});
    uint32_t pl = m.u32(B13_PLAYER);
    if (!m.u8(pl + 0xC8)) m.call(::game::exe::fn::entity::refreshWorld, pl);
    uint32_t ld = m.u32(sq + 0x3D0);
    if (!m.u8(ld + 0xC8)) m.call(::game::exe::fn::entity::refreshWorld, ld);
    float dx = (float)xm_sub(m, (double)q(m.u32(ld + 0xFC)), m.f32(pl + 0xFC));
    float dy = (float)xm_sub(m, (double)q(m.u32(ld + 0x100)), m.f32(pl + 0x100));
    float dz = (float)xm_sub(m, (double)q(m.u32(ld + 0x104)), m.f32(pl + 0x104));
    double X = q(a3::fbits(dx)), Y = q(a3::fbits(dy)), Z = q(a3::fbits(dz));
    double xx = xr_mul(m, X, X), yy = xr_mul(m, Y, Y);
    double s = xr_add(m, yy, xx);
    double zz = xr_mul(m, Z, Z);
    float d2 = (float)xr_add(m, s, zz);
    if (!((double)q(a3::fbits(d2)) > m.f64(::game::exe::var::rdata::rdata_CE3820))) return 0;
    m.call(::game::exe::fn::libcrt::sqrt, 0);
    float d = (float)std::sqrt((double)d2);
    if (d == a3::bitsf(m.u32(::game::exe::var::rdata::rdata_D7A218))) return 0;
    uint32_t flag = a[4] != 0 ? 1u : 0u;
    if ((uint8_t)a[1]) {
        for (uint32_t i = 0; (int32_t)i < (int32_t)m.u32(sq + 0x3CC); ++i) {
            uint32_t u = i <= 4 ? m.u32(sq + 0x3D0 + 4 * i) : 0;
            if ((uint8_t)m.call(::game::exe::fn::plane::isLeader, u)) m.call(::game::exe::fn::hud::BSP_InGameHudMarkers_BuildUnitMarker, t, {u, 1, a[2], a[3], flag, 2});
            else m.call(::game::exe::fn::hud::BSP_InGameHudMarkers_BuildUnitMarker, t, {u, 0, 0, 0, 0, 2});
        }
    } else {
        for (uint32_t i = 0; (int32_t)i < (int32_t)m.u32(sq + 0x3CC); ++i) {
            uint32_t u = i <= 4 ? m.u32(sq + 0x3D0 + 4 * i) : 0;
            if (i == near_) m.call(::game::exe::fn::hud::BSP_InGameHudMarkers_BuildUnitMarker, t, {u, 0, a[2], a[3], flag, 2});
            else m.call(::game::exe::fn::hud::BSP_InGameHudMarkers_BuildUnitMarker, t, {u, 0, 0, 0, 0, 2});
        }
    }
    return 0;
}

// 00B77ED0 BSP_Camera_SetTargetNode_Provisional: thiscall(camera, node), RET 4. Releases the old ref-counted node
// +438h (InterlockedDecrement [CE2220] on +4; zero -> vt+0 destroy), stores the new one and adds a reference
// (InterlockedIncrement [CE221C]) when it is not null.
template <class M> uint32_t cam_settarget_b77ed0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t o = m.u32(t + 0x438);
    if (o) {
        if (!m.call(m.u32(::game::exe::var::imports::interlockedDecrement), t, {o + 4})) m.call(m.u32(m.u32(o)), o);
        m.w32(t + 0x438, 0);
    }
    m.w32(t + 0x438, a[0]);
    if (a[0]) m.call(m.u32(::game::exe::var::imports::interlockedIncrement), a[0], {a[0] + 4});
    return 0;
}

// 00793E60 BSP_CameraTargetLink_Construct: thiscall(link, target, x, y, z), RET 10h -> EAX = link. Observer pair
// (vtbl D043D8, target +14h registered with 694A60, ECX = target, EDX = link), offset +18h..+20h, rest zero.
template <class M> uint32_t cam_linkctor_793e60(M& m, uint32_t t, const uint32_t* a) {
    m.w32(t + 4, 0);
    m.w32(t + 8, 0);
    m.w32(t + 0xC, 0);
    m.w8(t + 0x10, 0);
    m.w32(t, ::game::exe::var::rdata::movCamReceivePathPointsVtable);
    m.w32(t + 0x14, a[0]);
    m.callr(::game::exe::fn::entity::watch, a[0], t, {});
    m.w32(t + 0x18, a[1]);
    m.w32(t + 0x1C, a[2]);
    m.w32(t + 0x20, a[3]);
    m.w32(t + 0x24, 0);
    for (uint32_t o = 0x28; o <= 0x38; o += 4) m.w32(t + o, 0);
    m.w32(t + 0x48, 0);
    m.w32(t + 0x44, 0);
    return t;
}

}  // namespace aip
