// slod_gui.h - GUI/HUD visibility part of the scene/LOD/visibility port (11/12/2026). CHUA THU trong game.
// Same rules as slod_scene.h. Bool arguments: the exe reads only the low byte; where it hands a dword whose upper bytes
// are stack/register garbage to a child (marked "GARBAGE"), the port passes a defined value and the harness compares
// only the low byte of that argument (the child reads only the byte; see HOOK_NOTES.md).
#pragma once
#include "slod_env.h"
#include "slod_scene.h"

namespace slod {

// ---------------------------------------------------------------- 00A9E0D0 BSP_GuiWidget_IsVisible -> eax 0/1
template <class E>
u32 gui_is_visible_a9e0d0(E& e, u32 w) {
    const u32 n = e.r32(w + 0x4C);
    if (!n) return 0;
    return fbits(e.r32(n + 0xAC)) > 0.0f ? 1u : 0u;      // A9E0DF comiss / jbe (<=, unordered -> 0)
}

// ---------------------------------------------------------------- 00AA38E0 BSP_GuiLayer_IsVisible -> al
// (upper EAX bytes are the caller's EAX: a hook must be a naked "mov al,[ecx+0F5h]; ret", see HOOK_NOTES)
template <class E>
u8 gui_layer_is_visible_aa38e0(E& e, u32 l) { return e.r8(l + 0xF5); }

// ---------------------------------------------------------------- 00AA8450 BSP_GuiWidget_PropagateVisibility
// thiscall(w) (a0 old?, a1 now?, a2 forced value, a3 use-forced-for-children, a4 forced) ret 14h.
template <class E>
void gui_propagate_aa8450(E& e, u32 w, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    if (!e.r32(w + 0x4C)) return;                                         // AA8456
    u8 old = 0;
    if ((a0 & 0xFF) && (call_i(e, vfn(e, w, 0x38), w, {}) & 0xFF)) old = 1;   // AA8460..AA8475
    u8 now = 0;
    if (a1 & 0xFF) {                                                      // AA8479
        u8 r;
        if (a4 & 0xFF) r = (u8)a2;                                        // AA8484 / AA848B
        else r = (u8)call_i(e, vfn(e, w, 0x38), w, {});                   // AA8498
        now = r ? 1 : 0;
    }
    const u32 slot0 = (a0 & 0xFFFFFF00u) | now;                           // AA84A6 mov [esp+18h],al (a0's slot)
    if (old != now) call_v(e, vfn(e, w, 0x3C), w, {slot0});              // AA84B8
    const u32 head = e.r32(w + 0x68);                                     // AA84BA
    u32 node = e.r32(head);                                               // AA84C5
    const u32 end = e.r32(w + 0x68);                                      // AA84C9 [edi+4]
    // a4 for the children: low byte = a3 ? a4 : 0 (AA84FC neg/sbb/and); upper bytes GARBAGE (EDX), here a4's.
    const u32 a4c = (a3 & 0xFF) ? a4 : 0u;
    while (node != end) {                                                 // AA84DB
        if (node == e.r32(w + 0x68)) invalid_param(e);                    // AA84EA
        // a0 for the children: low byte = old, upper bytes GARBAGE (uninitialised local [esp+8]), here 0.
        gui_propagate_aa8450(e, e.r32(node + 8), old, slot0, a2, a3, a4c);   // AA8512
        if (node == e.r32(w + 0x68)) invalid_param(e);                    // AA8517
        node = e.r32(node);                                               // AA8521
    }
}

// ---------------------------------------------------------------- 00AA8530 BSP_GuiWidget_SetVisible (w) (a0) ret 4
template <class E>
void gui_set_visible_aa8530(E& e, u32 w, u32 a0) {
    u8 all = 1;
    for (u32 p = e.r32(w + 0x70); p;) {                                  // AA8536 / AA8557
        if (!all) break;                                                  // AA8543
        const u8 r = (u8)call_i(e, vfn(e, p, 0x38), p, {});                   // AA854E
        p = e.r32(p + 0x70);                                              // AA8550
        all &= r;                                                         // AA8553 and bl,al (whole byte)
    }
    const u32 local = (w & 0xFFFFFF00u) | all;                            // AA8530 push ecx slot, low byte = all
    gui_propagate_aa8450(e, w, local, local, a0, e.r8(w + 0x75), 1);      // AA8571
    const u32 n = e.r32(w + 0x4C);
    if (!n) return;
    node_set_visibility_b6da70(e, n, (a0 & 0xFF) ? 0x3F800000u : 0u, e.r8(w + 0x75));   // AA8585 / AA859C
}

// ---------------------------------------------------------------- 00AC4450 BSP_GuiLayer_SetVisible (layer) (a0) ret 4
constexpr u32 kNodePropagateRoot = ::game::exe::fn::ship::initModel;    // BSP_Node_PropagateRootRegistration thiscall(node)(root)
constexpr u32 kLayerVisibleHook = ::game::exe::var::data::data_F8BF4C;     // global fastcall fn ptr (ecx = layer->vt7C(), dl = visible)
template <class E>
void gui_layer_set_visible_ac4450(E& e, u32 l, u32 a0) {
    const u8 b = (u8)a0;
    if (e.r8(l + 0xF5) != b) {                                            // AC4458
        const u32 c = e.r32(l + 0xF0);
        e.w32(c + 0x20, e.r32(c + 0x20) + (b ? 1u : 0xFFFFFFFFu));        // AC446A / AC4470
    }
    gui_propagate_aa8450(e, l, 1, 1, a0, e.r8(l + 0x75), 1);              // AC4474..AC4480
    const u32 n = e.r32(l + 0x4C);
    if (n) call_v(e, kNodePropagateRoot, n, {b ? e.r32(l + 0xEC) : 0u});  // AC448C..AC449B
    const u32 fp = e.r32(kLayerVisibleHook);
    if (fp && e.r8(l + 0xF5) != b) {                                      // AC44A0 / AC44A9
        const u32 r = call_i(e, vfn(e, l, 0x7C), l, {});                  // AC44B8
        e.call(fp, r, nullptr, 0, RET_VOID, b);                           // AC44BE: EDX upper bytes GARBAGE, here 0
    }
    e.w8(l + 0xF5, b);                                                    // AC44C4
}

// ---------------------------------------------------------------- 00543210 BSP_CommandBar_SetAllButtonsVisible (bar)(a0)
template <class E>
void commandbar_set_all_visible_543210(E& e, u32 bar, u32 a0) {
    u32 it = e.r32(bar + 8);
    if (it > e.r32(bar + 0xC)) invalid_param(e);                          // 543216
    const u8 b = (u8)a0;
    for (;;) {
        const u32 end = e.r32(bar + 0xC);                                 // 543228
        if (e.r32(bar + 8) > end) invalid_param(e);                       // 54322B
        if (it == end) return;                                            // 54323E
        if (it >= e.r32(bar + 0xC)) invalid_param(e);                     // 543246 / 543254
        const u32 btn = e.r32(it);
        call_v(e, vfn(e, btn, 0x34), btn, {b ? 1u : 0u});                // 543267
        if (it >= e.r32(bar + 0xC)) invalid_param(e);                     // 543269
        it += 8;
    }
}

// ---------------------------------------------------------------- 004C6C70 BSP_Game_ApplyGuiVisibility (game)
constexpr u32 kGA = ::game::exe::var::menus::network, kGB = ::game::exe::var::menus::main, kGC = ::game::exe::var::menus::options, kGD = ::game::exe::var::view, kGE = ::game::exe::var::data::loadingScreen, kGF = ::game::exe::var::users;
constexpr u32 kIsBaseScreenActive = ::game::exe::fn::other::BSP_InGameInterface_IsBaseScreenActive;   // BSP_InGameInterface_IsBaseScreenActive thiscall -> al
constexpr u32 kMenuPromptScreen = ::game::exe::fn::mission::promptScreen;     // BSP_MenuPromptScreen_GetSingleton -> eax
constexpr u32 kGuiManagerGet = ::game::exe::fn::gui::managerOf;        // BSP_GuiManager_GetOrCreate -> eax
constexpr u32 kGuiSetEnabled = ::game::exe::fn::guiManager::setEnabled;        // BSP_GuiManager_SetEnabled thiscall(mgr)(u32)
constexpr u32 kGuiSetPointerVisible = ::game::exe::fn::hud::BSP_GuiManager_SetPointerVisible; // BSP_GuiManager_SetPointerVisible thiscall(mgr)(u32)
template <class E>
void game_apply_gui_visibility_4c6c70(E& e, u32 game) {
    auto flag3c = [&](u32 g) -> u8 { const u32 p = e.r32(g); return (p && e.r8(p + 0x3C)) ? 1 : 0; };
    u8 bl = flag3c(kGA);                                                  // 4C6C70
    bl |= flag3c(kGB);                                                    // 4C6C8F
    const u8 c = flag3c(kGC);                                             // 4C6CA9
    bl |= (u8)((e.r32(game + 0x5D4) == 2 ? 1 : 0) | c);                   // 4C6CC1
    u8 al;
    const u32 gd = e.r32(kGD);
    if (gd) {                                                             // 4C6CD5
        const u8 t = e.r8(e.r32(gd + 0xD8) + 5);                          // 4C6CD9
        bl |= (u8)((u8)call_i(e, kIsBaseScreenActive, gd, {}) | t);       // 4C6CE7
        const u32 g2 = e.r32(kGD);
        const u8 dl = (u8)(e.r8(e.r32(g2 + 0x5C) + 5) | e.r8(e.r32(g2 + 0x54) + 5));   // 4C6CF7..4C6D00
        const u32 esi = e.r32(g2 + 0x54);
        const u32 ga = e.r32(kGA);
        bl |= dl;
        bl |= (u8)((ga && e.r8(e.r32(ga + 0x54) + 0x64)) ? 1 : 0);        // 4C6D0B..4C6D24
        const u32 p60 = e.r32(g2 + 0x60);
        bl |= (u8)((e.r8(p60 + 5) && e.r8(p60 + 0x70) && !e.r8(esi + 0x5F0)) ? 1 : 0);   // 4C6D26..4C6D44
        al = e.r8(game + 0x7184) ? 0 : 1;                                 // 4C6D46
    } else {
        al = 1;                                                           // 4C6D54
    }
    bl &= al;                                                             // 4C6D59
    const u32 ge = e.r32(kGE);
    u32 L = (ge && e.r8(ge + 5)) ? 0u : 1u;                               // 4C6D5B..4C6D72 (dword)
    const u32 mp = call_i(e, kMenuPromptScreen, 0, {});                   // 4C6D7A
    bl = (u8)(((u8)L & bl) | e.r8(mp + 5));                               // 4C6D7F..4C6D88
    L = (L & 0xFFFFFF00u) | bl;
    if (bl && e.r8(e.r32(kGF) + 0x3E8)) { bl = 0; L &= 0xFFFFFF00u; }     // 4C6D8E..4C6DA1
    {
        const u32 mgr = call_i(e, kGuiManagerGet, 0, {});                 // 4C6DAA (L pushed first: arg of AA0E00)
        call_v(e, kGuiSetEnabled, mgr, {L});                              // 4C6DB1
    }
    const u32 g4 = e.r32(kGD);
    if (!g4) return;                                                      // 4C6DBD
    u8 a = (u8)(e.r8(e.r32(g4 + 0x5C) + 5) | e.r8(e.r32(g4 + 0x54) + 5)); // 4C6DBF..4C6DC8
    a &= (u8)(e.r8(game + 0x7184) == 0 ? 1 : 0);                          // 4C6DCB..4C6DD5
    const u32 ge2 = e.r32(kGE);
    a &= (u8)((ge2 && e.r8(ge2 + 5)) ? 0 : 1);                            // 4C6DD7..4C6DF0
    L = (L & 0xFFFFFF00u) | a;                                            // 4C6DF2
    if (a) {
        if (e.r8(e.r32(kGF) + 0x3E8)) {                                   // 4C6DF8
            L &= 0xFFFFFF00u;                                             // 4C6E07
            if (bl) return;                                               // 4C6E0C
        }
    } else if (bl) {
        return;                                                           // 4C6E0C / 4C6E0E
    }
    const u32 mgr = call_i(e, kGuiManagerGet, 0, {});                     // 4C6E15
    call_v(e, kGuiSetPointerVisible, mgr, {L});                           // 4C6E1C
}

// ---------------------------------------------------------------- 0059CEF0 BSP_HudMapIcon_UpdateSizeAndVisibility
// thiscall(icon) (a0 invert) ret 4 -> eax: low byte = 1 when [0xF876A4] >= [icon+110h] (full size), upper bytes = the
// EAX left by the last vcall (vt4C).
constexpr u32 kHudMapZoom = ::game::exe::var::gameTime;           // global float (.bss)
constexpr u32 kWidgetGetSize = ::game::exe::fn::hud::BSP_GuiWidget_GetSize;        // BSP_GuiWidget_GetSize thiscall -> eax = float[2]*
template <class R, class E>
u32 hudmap_icon_update_59cef0_t(E& e, u32 icon, u32 a0) {
    float k = 1.0f;                                                       // 59CEF3 / 59CF0B
    u8 full = 0;
    const float p110 = fbits(x87copy(e.r32(icon + 0x110)));               // 59CEFF / 59CF07 / 59CF11
    const float G = fbits(e.r32(kHudMapZoom));                            // 59CF15
    if (!(G < p110 || std::isnan(G) || std::isnan(p110))) {               // 59CF1B fcomi / jb
        full = 1;
        e.w32(icon + 0x100, x87copy(e.r32(icon + 0xF8)));                 // 59CF25
        e.w32(icon + 0x104, x87copy(e.r32(icon + 0xFC)));                 // 59CF31
    } else {
        const float p114 = fbits(x87copy(e.r32(icon + 0x114)));           // 59CF42 / 59CF48
        const float a = st<R>((R)G - (R)p114);                            // 59CF52 fsubp st2
        const float b = st<R>((R)p110 - (R)p114);                         // 59CF60 fsubrp st1
        k = st<R>((R)a / (R)b);                                           // 59CF66 / 59CF6A
        const float dx = st<R>((R)fbits(e.r32(icon + 0xF8)) - (R)fbits(e.r32(icon + 0x108)));   // 59CF6E..59CF7A
        const float dy = st<R>((R)fbits(e.r32(icon + 0xFC)) - (R)fbits(e.r32(icon + 0x10C)));   // 59CF7E..59CF8A
        const float kx = st<R>((R)dx * (R)k);                             // 59CF98 fmulp st2
        const float ky = st<R>((R)k * (R)dy);                             // 59CFA0
        const float x = st<R>((R)fbits(e.r32(icon + 0x108)) + (R)kx);     // 59CFA8..59CFB2
        const float y = st<R>((R)fbits(e.r32(icon + 0x10C)) + (R)ky);     // 59CFB6..59CFC0
        e.w32(icon + 0x100, x87copy(bitsf(x)));                           // 59CFC4
        e.w32(icon + 0x104, x87copy(bitsf(y)));                           // 59CFCE
        auto even = [](float v) -> float {                                // cvttss2si; cdq; sub; sar 1; add eax,eax; cvtsi2ss
            i32 i;
            if (std::isnan(v) || !(v > -2147483648.0f && v < 2147483648.0f)) i = (i32)0x80000000;
            else i = (i32)v;
            i = (i / 2) * 2;
            return (float)i;
        };
        const float ex = even(fbits(e.r32(icon + 0x100)));                // 59CFD8
        const float ey = even(fbits(e.r32(icon + 0x104)));                // 59CFEB
        e.wf(icon + 0x100, ex);                                           // 59CFFA
        e.wf(icon + 0x104, ey);                                           // 59D006
    }
    auto check = [&]() {                                                  // 59D00E: vector non-empty
        const u32 b0 = e.r32(icon + 0xEC);
        if (!b0 || (i32)(e.r32(icon + 0xF0) - b0) >> 2 == 0) invalid_param(e);
    };
    check();
    const u32 wdg = e.r32(e.r32(icon + 0xEC));
    const u32 sz = call_i(e, kWidgetGetSize, wdg, {});                    // 59D032
    const float s0 = fbits(x87copy(e.r32(sz)));                           // 59D037 / 59D039
    const float s1 = fbits(e.r32(sz + 4));                                // 59D03D movss
    const u32 mark = e.local_mark();
    const u32 nv = e.local(8);                                            // [esp+14h], [esp+18h]
    const float X = fbits(e.r32(icon + 0x100));
    const float nx = st<R>(((R)X + (R)52.0) / (R)960.0);                  // 59D042..59D05E
    const float ny = st<R>(((R)52.0 + (R)fbits(e.r32(icon + 0x104))) / (R)720.0);   // 59D062..59D06E
    e.wf(nv, nx);
    e.wf(nv + 4, ny);
    if (!(s0 == nx) || !(s1 == ny)) {                                     // 59D07A fucompi / jp, 59D08C / jnp
        check();
        const u32 w2 = e.r32(e.r32(icon + 0xEC));
        call_v(e, vfn(e, w2, 0x58), w2, {nv});                            // 59D0C4
    }
    check();
    {
        const u32 w3 = e.r32(e.r32(icon + 0xEC));
        call_v(e, vfn(e, w3, 0x34), w3, {(u32)e.r8(icon + 0x2A)});       // 59D0F4
    }
    float v;
    if (a0 & 0xFF) v = st<R>((R)1.0f - (R)k);                             // 59D101 fld1 / fsubrp st1
    else v = fbits(x87copy(bitsf(k)));                                   // 59D0FB fld dword
    check();
    const u32 w4 = e.r32(e.r32(icon + 0xEC));
    const u32 r = call_i(e, vfn(e, w4, 0x4C), w4, {bitsf(v)});            // 59D10B fstp qword .. 59D142
    e.local_release(mark);
    return (r & 0xFFFFFF00u) | full;                                      // 59D145 mov al,bl
}
template <class E>
u32 hudmap_icon_update_59cef0(E& e, u32 icon, u32 a0) {
    return pc_mode() == PC53 ? hudmap_icon_update_59cef0_t<double>(e, icon, a0) : hudmap_icon_update_59cef0_t<float>(e, icon, a0);
}

}  // namespace slod
