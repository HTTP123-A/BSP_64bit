// ref_groups.inc - the ports of 9542B0, 545B30 and 548300 as they were before weapons/weapon_groups.h (main 8a101305b), for the offline test only.
namespace weapon { namespace w5h {
// ------------------------------------------------------------------ 0x9542B0 BSP_Unit_HasWeaponGroup (fn 244)
// thiscall(unit, kind; ret 4) -> al. Bang nhay 0x95449C: 0 -> 1, 1 / > 5 -> 0; 2 = phong khong ([194h], vai tro mo
// 0x59BBD0(2, slot)), 3 = phao xa ([198h]), 4 = ngu loi ([19Ch], tau ngam du nong 0x8527E0), 5 = lop 8/9 ([1A4h]).
// Cong: gia tri != 9 va != slot nguoi choi [[E188A8h]+18ECh] -> 0. Tau ngam (vt5C(8)) sau hon -3 -> 0 (kind 2, 3).
// Duyet sung [48h] (next +44h): vt5C(20h) va loai khop -> 1.
template <class E> inline u32 unit_has_weapon_group_9542b0(E& e, u32 u, u32 kind) {
    auto vt5c = [&](u32 o, u32 k) { return (call_i(e, vfn(e, o, 0x5C), o, {k}) & 0xFF) != 0; };
    auto gate = [&](u32 off) {
        const u32 c = e.r32(u + off);
        return c == 9 || c == e.r32(e.r32(G5H_GAME) + 0x18EC);
    };
    auto deep = [&]() {   // 0x427EB0 -> y
        refresh5(e, u);
        return -3.0f > e.rf(u + 0x100);
    };
    if (kind > 5) return 0;
    switch (kind) {
    case 0: return 1;
    case 1: return 0;
    case 2: {
        const u32 c = e.r32(u + 0x194);
        if (c != 9) {
            const u32 slot = e.r32(e.r32(G5H_GAME) + 0x18EC);
            if (c != slot && (call_i(e, X5H_UNIT_ROLE_OPEN, u, {2u, slot}) & 0xFF) == 0) return 0;
        }
        if (vt5c(u, 8) && deep()) return 0;
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44))
            if (vt5c(g, 0x20) && (call_i(e, X5H_GUN_IS_AA, g, {}) & 0xFF) != 0) return 1;
        return 0;
    }
    case 3: {
        if (!gate(0x198)) return 0;
        if (vt5c(u, 8) && deep()) return 0;
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44))
            if (vt5c(g, 0x20) && (call_i(e, X5H_GUN_IS_ARTILLERY, g, {}) & 0xFF) != 0) return 1;
        return 0;
    }
    case 4: {
        if (!gate(0x19C)) return 0;
        if (vt5c(u, 8) && (call_i(e, X5H_SUB_SHALLOW, u, {}) & 0xFF) == 0) return 0;
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44))
            if (vt5c(g, 0x20) && e.r32(e.r32(g + 0x3F4) + 0x80) == 7) return 1;
        return 0;
    }
    default: {
        if (!gate(0x1A4)) return 0;
        for (u32 g = e.r32(u + 0x48); g != 0; g = e.r32(g + 0x44)) {
            if (!vt5c(g, 0x20)) continue;
            const u32 k = e.r32(e.r32(g + 0x3F4) + 0x80);
            if (k == 8 || k == 9) return 1;
        }
        return 0;
    }
    }
}
}}
namespace weapon {
// 0x548300 BSP_HudWeaponGroupScreen_UpdateGroupSight (thiscall scr): [40h] != 0 -> theo [44h]:
//   0 -> 0x5464E0, 2 -> LayoutSights(5), 3 -> (2), 4 -> (7), 5 -> (9), 1/khac -> khong.
template <class E> inline void hud_group_update_sight_548300(E& e, u32 s) {
    if (e.r32(s + 0x40) == 0) return;
    switch (e.r32(s + 0x44)) {
    case 0: call_v(e, X_HUD_CLEAR_TIMED_ENTRIES, s, {}); return;
    case 2: call_v(e, X_HUD_LAYOUT_SIGHTS_FOR_KIND, s, {5u}); return;
    case 3: call_v(e, X_HUD_LAYOUT_SIGHTS_FOR_KIND, s, {2u}); return;
    case 4: call_v(e, X_HUD_LAYOUT_SIGHTS_FOR_KIND, s, {7u}); return;
    case 5: call_v(e, X_HUD_LAYOUT_SIGHTS_FOR_KIND, s, {9u}); return;
    default: return;
    }
}
// 0x545B30 BSP_HudWeaponGroupScreen_AnyUnitHasGroup (thiscall scr, grp; ret 4) -> al.
template <class E> inline u8 hud_any_unit_has_group_545b30(E& e, u32 s, u32 grp) {
    for (i32 i = 0; i < (i32)e.r32(s + 0x24); ++i) {
        const u32 u = e.r32(e.r32(s + 0x20) + (u32)i * 0x18 + 0x14);
        if (u != 0 && (call_i(e, X_UNIT_HAS_WEAPON_GROUP, u, {grp}) & 0xFF) != 0) return 1;
    }
    return 0;
}
}
