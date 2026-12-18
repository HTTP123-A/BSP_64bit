// weapon_more5_a.h - luot 5 nhom a (11/12): fn 174..184, dich tu ma may exe (capstone, asm\<addr>_*.asm).
// Quy uoc nhu weapon_more4.h: template<class E> tren Env guns (dia chi 32-bit), ham con chua port qua e.call.
// Chuoi x87 nhieu buoc trong thanh ghi -> template R (float = PC24, double = PC53), chon theo pc_mode().
// SEH: 0x5198F0/5484F0/546A20/6926F0/430020/4E4000/4423A0 co khung fs:[0], FuncInfo nTryBlocks = 0 (chi unwind).
// CHUA THU TRONG GAME.
#pragma once
#include "weapon_more4.h"

namespace weapon { namespace w5a {

enum : u32 {
    A_G_GAME = ::game::exe::var::theGame,
    A_G_PLAYER = ::game::exe::var::playerObject,
    A_G_HUD = ::game::exe::var::view,
    A_G_TIME = ::game::exe::var::gameTime,
    A_G_DEBUG_DRAW = ::game::exe::var::data::data_E19B4D,
    A_G_F8A0C4 = ::game::exe::var::missionEvents,
    A_INVALID_PARAM = ::game::exe::fn::crt::invalidParameter,          // _invalid_parameter_noinfo
    A_OP_NEW_BF55BE = ::game::exe::fn::memory::takeBytes,          // cdecl(size) -> eax
    A_OP_NEW_BF681B = ::game::exe::fn::crt::newMemory,          // cdecl(size) -> eax
    A_POSE_REFRESH = ::game::exe::fn::entity::refreshWorld,           // thiscall(ent)
    A_POSE_WORLD_MATRIX = ::game::exe::fn::other::BSP_EntityPose_GetWorldMatrix,      // thiscall(ent) -> eax
    A_POSE_WORLD_POS = ::game::exe::fn::entity::worldPosition,         // thiscall(ent) -> eax (V3*)
    A_SCENE_INVALIDATE = ::game::exe::fn::entity::forgetWorld,       // thiscall(node)
    A_POOL_SINGLETON = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton,         // () -> eax
    A_POOL_RETURN = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock,            // thiscall(pool, p, n, 1), ret 0Ch
    A_NSTR_RESIZE = ::game::exe::fn::other::BSP_NativeString_Resize,            // thiscall(str, n, flag), ret 8
    A_NSTR_ASSIGN_CSTR = ::game::exe::fn::other::BSP_NativeString_AssignCString,       // thiscall(str, const char*), ret 4
    A_NSTR_ASSIGN = ::game::exe::fn::other::BSP_NativeString_Assign,            // thiscall(str, src), ret 4
    A_NSTR_DESTROY = ::game::exe::fn::other::BSP_NativeString_DestroyStorage,           // thiscall(str)
    A_GAME_TUNING = ::game::exe::fn::settings::tuning,            // () -> eax
};

// x87 fld/fstp dword: SNaN -> QNaN (x87_fcopy cua more3)
template <class E> inline float fld32(E& e, u32 a) { return fbits(x87_fcopy(e.r32(a))); }
template <class E> inline void nstr_free(E& e, u32 str) {
    const u32 d = e.r32(str + 4);
    if (d != 0) {
        const u32 pool = call_i(e, A_POOL_SINGLETON, 0, {});
        call_v(e, A_POOL_RETURN, pool, {d, e.r32(str) + 1, 1u});
    }
}
// memcpy(str.data, lit, n) (CRT 0xBF7680 trong exe); lit co ca NUL
template <class E> inline void nstr_copy(E& e, u32 str, const char* lit, u32 litn, u32 n) {
    const u32 d = e.r32(str + 4);
    for (u32 i = 0; i < n; ++i) e.w8(d + i, i < litn ? (u8)lit[i] : 0);
}

// ================================================================== 0x5198F0 BSP_BomberView_EnsureCamera (fn 174)
// thiscall(view), ret 0. Camera [28h] chet (byte 60h/5Dh) -> bo; chua co -> new 3F4h + memset + 0x519290 + 4 vtable,
// 0x923870(cam, 0, [[E188A8]+19CCh], &I4x4), gioi han pitch +-1.55334306, Observer_RegisterPair(cam, view+8).
// Doi muc tieu ([E188A8]+1ED4h != cam hoac [1Ch] != [20h]) -> SetTarget([1Ch]), [3E8h] == 0 -> dat 384h..398h,
// Game_SetCameraMover(cam), [20h] = [1Ch]. Cuoi: Binoculars BindUnit(cam) + Reset.
enum : u32 {
    A_SHIPCAM_CTOR_BASE = ::game::exe::fn::ships::BSP_ShipCamera_ConstructBase,
    A_ENTITY_PLACE_COMMIT = ::game::exe::fn::entity::enterScene,     // thiscall(ent, 0, world, M44*), ret 0Ch
    A_OBSERVER_REGISTER_PAIR = ::game::exe::fn::entity::watch,  // fastcall(ecx, edx)
    A_CAMMOVER_SET_TARGET = ::game::exe::fn::ai::BSP_CameraMover_SetTarget,     // thiscall(cam, tgt), ret 4
    A_GAME_SET_CAMERA_MOVER = ::game::exe::fn::camera::BSP_Game_SetCameraMover,   // thiscall(game, cam), ret 4
    A_BINOC_BIND_UNIT = ::game::exe::fn::weaponGroups::aimBinoculars,         // thiscall(binoc, cam), ret 4
    A_BINOC_RESET = ::game::exe::fn::binoculars::reset,             // thiscall(binoc)
};
template <class E> inline void bomber_view_ensure_camera_5198f0(E& e, u32 v) {
    const u32 c0 = e.r32(v + 0x28);
    if (c0 != 0 && (e.r8(c0 + 0x60) != 0 || e.r8(c0 + 0x5D) != 0)) e.w32(v + 0x28, 0);
    if (e.r32(v + 0x28) == 0) {
        const u32 p = call_i(e, A_OP_NEW_BF55BE, 0, {0x3F4u});
        for (u32 i = 0; i < 0x3F4; i += 4) e.w32(p + i, 0);   // _memset(p, 0, 3F4h)
        u32 cam = 0;
        if (p != 0) {
            call_v(e, A_SHIPCAM_CTOR_BASE, p, {});
            e.w32(p, ::game::exe::var::rdata::rdata_CEC5F0);
            e.w32(p + 0x10, ::game::exe::var::rdata::rdata_CEC5D8);
            e.w32(p + 0x24, ::game::exe::var::rdata::rdata_CEC5D0);
            e.w32(p + 0x170, ::game::exe::var::rdata::rdata_CEC5B8);
            cam = p;
        }
        e.w32(v + 0x28, cam);
        const u32 g = e.r32(A_G_GAME);
        const u32 mk = e.local_mark();
        const u32 I = e.local(64);
        for (int i = 0; i < 16; ++i) e.wf(I + 4 * i, (i % 5 == 0) ? 1.0f : 0.0f);
        call_v(e, A_ENTITY_PLACE_COMMIT, cam, {0u, e.r32(g + 0x19CC), I});
        e.local_release(mk);
        const u32 c = e.r32(v + 0x28);
        e.w32(c + 0x3EC, ::game::exe::floatBits(-1.553343f));   // -1.55334306 [CEC574h]
        e.w32(c + 0x3F0, ::game::exe::floatBits(1.553343f));   //  1.55334306 [CEC400h]
        call_fc(e, A_OBSERVER_REGISTER_PAIR, e.r32(v + 0x28), v + 8, {}, RET_VOID);
    }
    const u32 cam = e.r32(v + 0x28);
    if (e.r32(e.r32(A_G_GAME) + 0x1ED4) != cam || e.r32(v + 0x1C) != e.r32(v + 0x20)) {
        call_v(e, A_CAMMOVER_SET_TARGET, cam, {e.r32(v + 0x1C)});
        const u32 c = e.r32(v + 0x28);
        if (e.r32(c + 0x3E8) == 0) {
            e.wf(c + 0x384, 0.0f);
            e.wf(c + 0x388, 0.0f);
            e.wf(c + 0x38C, 30.0f);
            e.wf(c + 0x398, 30.0f);
            e.wf(c + 0x394, 30.0f);
            e.wf(c + 0x390, 30.0f);
        }
        call_v(e, A_GAME_SET_CAMERA_MOVER, e.r32(A_G_GAME), {e.r32(v + 0x28)});
        e.w32(v + 0x20, e.r32(v + 0x1C));
    }
    call_v(e, A_BINOC_BIND_UNIT, e.r32(e.r32(A_G_HUD) + 0x4C), {e.r32(v + 0x28)});
    call_v(e, A_BINOC_RESET, e.r32(e.r32(A_G_HUD) + 0x4C), {});
}

// ================================================================== 0x65EFA0 BSP_HudSupportManagerScreen_SyncWeaponCursor (fn 175)
// thiscall(scr), ret 0. Iterator kiem tra (checked STL): list [300h]/[304h] (it -> node, [node+8] = unit, word +174h = khoa).
// 0x65CD40 tree find(&it, &key) chi de kiem end; roi duyet tuyen tinh map [414h] (nut: word +0Ch khoa, +10h so, nil +15h)
// tu dau. So n: <3 -> [330h] = 0, [32Ch] = n; nguoc lai [330h] = n-3, [32Ch] = 3. [2A0h] = gia tri nut thu n cua list [2E8h].
// Khong thay khoa trong map -> thoat; find == end -> [2A0h] = gia tri nut dau list.
enum : u32 { A_TREE_FIND_65CD40 = ::game::exe::fn::other::STL_Tree_Find_0065CD40 };   // thiscall(tree, it* out, key*), ret 8 -> eax = it*
template <class E> inline void hud_support_sync_weapon_cursor_65efa0(E& e, u32 s) {
    auto inv = [&]() { call_v(e, A_INVALID_PARAM, 0, {}); };
    if (e.r32(s + 0x300) == 0) inv();
    if (e.r32(s + 0x304) == e.r32(e.r32(s + 0x300) + 4)) inv();
    const u32 key = e.r16(e.r32(e.r32(s + 0x304) + 8) + 0x174);
    const u32 endn = e.r32(s + 0x418);
    const u32 tree = s + 0x414;
    const u32 mk = e.local_mark();
    const u32 it = e.local(8), kp = e.local(4);
    e.w32(kp, key);
    const u32 r = call_i(e, A_TREE_FIND_65CD40, tree, {it, kp});
    {
        const u32 c = e.r32(r);
        if (c == 0 || c != tree) inv();
    }
    if (e.r32(r + 4) == endn) {
        const u32 lst = e.r32(s + 0x2E8);
        const u32 n = e.r32(lst);
        if (n == lst) inv();
        e.w32(s + 0x2A0, e.r32(n + 8));
        e.local_release(mk);
        return;
    }
    u32 cont = tree;
    u32 node = e.r32(e.r32(tree + 4));
    for (;;) {
        if (cont == 0 || cont != tree) inv();
        if (node == e.r32(tree + 4)) { e.local_release(mk); return; }
        if (cont == 0) inv();
        if (node == e.r32(cont + 4)) inv();
        if (e.r32(s + 0x300) == 0) inv();
        if (e.r32(s + 0x304) == e.r32(e.r32(s + 0x300) + 4)) inv();
        if (e.r16(node + 0xC) == e.r16(e.r32(e.r32(s + 0x304) + 8) + 0x174)) break;
        e.w32(it, cont);
        e.w32(it + 4, node);
        tree_next_862110(e, it);   // 0x57F5F0 cung than (nil +15h)
        node = e.r32(it + 4);
        cont = e.r32(it);
    }
    if (node == e.r32(cont + 4)) inv();
    if ((i32)e.r32(node + 0x10) < 3) {
        e.w32(s + 0x330, 0);
        if (node == e.r32(cont + 4)) inv();
        e.w32(s + 0x32C, e.r32(node + 0x10));
    } else {
        if (node == e.r32(cont + 4)) inv();
        e.w32(s + 0x330, e.r32(node + 0x10) - 3);
        e.w32(s + 0x32C, 3);
    }
    u32 p = e.r32(e.r32(s + 0x2E8));
    for (i32 i = 0;; ++i) {
        if (node == e.r32(cont + 4)) inv();
        if (!(i < (i32)e.r32(node + 0x10))) break;
        if (p == e.r32(s + 0x2E8)) inv();
        p = e.r32(p);
    }
    if (p == e.r32(s + 0x2E8)) inv();
    e.w32(s + 0x2A0, e.r32(p + 8));
    e.local_release(mk);
}

// ================================================================== 0x5484F0 BSP_HudWeaponGroupScreen_Update (fn 176)
// thiscall(scr), ret 0. 907 lenh: co dong bo binoculars ([108h]/[109h]), chon nhom (input 9Ch..9Fh, 9Bh+99h), bo cuc
// crosshair theo nhom [44h], chon muc tieu ([54h] = [[E198C4]+CCh]+4Ch, nhom 2/3: gan nhat trong tam [unit+49Ch]),
// dung GunAimMessage79 (0x954A10) gui toi tung don vi co vai tro (0x77C2A0), nhom 5: camera quy dao/binoculars,
// cuoi: hien icon trang thai (vt34) va [D0h] = chi so.
enum : u32 {
    A_UNIT_IS_LOCAL_ROLE = ::game::exe::fn::unit::isLocalPlayersRole,      // thiscall(unit, role), ret 4 -> al
    A_HUD_6502C0 = ::game::exe::fn::weapons::fn_6502C0,              // thiscall(x, 1), ret 4
    A_BINOC_UPDATE_ZOOM = ::game::exe::fn::hud::BSP_HudBinoculars_UpdateZoom,       // thiscall(binoc)
    A_HUD_ANY_UNIT_HAS_GROUP = ::game::exe::fn::weaponGroups::anyUnitHasGroup,  // (fn 85) thiscall(scr, grp), ret 4 -> al
    A_HUD_STEP_GROUP = ::game::exe::fn::weaponGroups::stepGroup,          // thiscall(scr, a, b), ret 8
    A_HUD_HIDE_SLOT_WIDGETS = ::game::exe::fn::weaponGroups::hideSlots,   // (fn 83)
    A_HUD_UPDATE_GROUP_SIGHT = ::game::exe::fn::weaponGroups::updateSight,  // (fn 82)
    A_INPUT_WAS_PRESSED = ::game::exe::fn::input::actionPressed,       // thiscall(game, act), ret 4 -> al
    A_INPUT_IS_HELD = ::game::exe::fn::camera::BSP_InputManager_IsActionHeld,           // thiscall(game, act), ret 4 -> al
    A_INPUT_HOLD_TIME = ::game::exe::fn::camera::BSP_InputManager_GetActionHoldTime,         // thiscall(game, act), ret 4 -> st0
    A_INPUT_REPEAT_FIRED = ::game::exe::fn::camera::BSP_InputRepeat_ActionFired,      // thiscall(game, act), ret 4 -> al
    A_INPUT_547250 = ::game::exe::fn::weapons::fn_547250,            // thiscall(game, act), ret 4 -> al
    A_GUI_SET_LOCAL_Y = ::game::exe::fn::hud::BSP_GuiWidget_SetLocalY,         // thiscall(w, float), ret 4
    A_GUI_SET_LOCAL_X = ::game::exe::fn::hud::BSP_GuiWidget_SetLocalX,         // thiscall(w, float), ret 4
    A_HUD_SELECT_GROUP = ::game::exe::fn::weaponGroups::selectGroup,        // thiscall(scr, n), ret 4
    A_HUD_HOLDS_KIND_ROLE = ::game::exe::fn::weaponGroups::holdsGroup,     // thiscall(scr) -> al
    A_HUD_ANY_ENTRY_HAS_ROLE = ::game::exe::fn::weaponGroups::servesAnyUnit,  // thiscall(scr, role), ret 4 -> al
    A_RECON_RELATION = ::game::exe::fn::side::relation,          // fastcall(ecx = phe, edx = muc tieu) -> eax
    A_COLOR_STATIC_RED = ::game::exe::fn::other::BSP_Color_StaticRedA,        // () -> eax
    A_DEBUG_WIRE_SPHERE = ::game::exe::fn::render::BSP_DebugDraw_WireSphereMarker,       // fastcall(ecx = pos, edx = mau, float r, mau2, 1), ret 0Ch
    A_AIM_MSG79_CTOR = ::game::exe::fn::weapons::BSP_GunAimMessage79_Construct,          // (fn 21) thiscall(msg, 10 dword), ret 28h
    A_HUD_UNIT_HAS_KIND_ROLE = ::game::exe::fn::weaponGroups::servesUnit,  // thiscall(scr, unit), ret 4 -> al
    A_SESSION_ROUTE_MESSAGE = ::game::exe::fn::message::sendToHost,   // thiscall(unit, msg*, 3, 0), ret 0Ch
    A_HUD_STATE_IS_ENGAGED = ::game::exe::fn::weapons::BSP_HudWeaponGroupState_IsEngaged,    // (fn 66) thiscall(st) -> al
    A_MATRIX_ANIM_ANGLES = ::game::exe::fn::models::BSP_Matrix_ExtractNodeAnimatorAngles,      // thiscall(M, out*), ret 4 -> eax
    A_HUD_ORBIT_CAMERA = ::game::exe::fn::weapons::BSP_HudWeaponGroupScreen_OrbitCamera,        // thiscall(cam, float), ret 4
    A_HUD_RESET_ORBIT_CAMERA = ::game::exe::fn::weapons::BSP_HudWeaponGroupScreen_ResetOrbitCamera,  // thiscall(cam)
    A_HUD_ENTRYC_CTOR = ::game::exe::fn::weapons::BSP_HudWeaponGroupEntryC_Construct,         // thiscall(entry, x), ret 4
    A_REC18_INDEX_OF_TARGET = ::game::exe::fn::ai::TMPL_Rec18Array_IndexOfTarget_00545c20,   // thiscall(arr, entry*), ret 4 -> eax
    A_HUD_ENTRYB_DTOR = ::game::exe::fn::weapons::BSP_HudWeaponGroupEntryB_Destruct,         // thiscall(entry)
    A_HUD_QUEUE_SELECTION = ::game::exe::fn::hud::BSP_HudScreen_QueueSelection_0067b3d0,     // thiscall(q, float, float), ret 8
    A_FRONTEND_PUSH_REQUEST = ::game::exe::fn::screen::open,   // thiscall(hud, a, b), ret 8
    A_GAME_SETTINGS = ::game::exe::fn::settings::get,           // () -> eax
};
template <class R, class E> inline void hud_wg_update_t(E& e, u32 s) {
    if (e.r32(s + 0x40) == 0 || e.r32(s + 0x24) == 0) return;
    if (e.r32(e.r32(s + 0x20) + 0x14) == 0 || e.r32(A_G_PLAYER) == 0) return;
    if ((call_i(e, A_UNIT_IS_LOCAL_ROLE, e.r32(e.r32(s + 0x20) + 0x14), {0u}) & 0xFF) == 0) return;
    auto hud = [&]() { return e.r32(A_G_HUD); };
    auto game = [&]() { return e.r32(A_G_GAME); };
    auto al = [](u32 v) { return (v & 0xFF) != 0; };
    auto vt5c = [&](u32 o, u32 k) { return call_i(e, vfn(e, o, 0x5C), o, {k}); };
    auto vt34 = [&](u32 w, u32 a) { call_v(e, vfn(e, w, 0x34), w, {a}); };
    auto pressed = [&](u32 a) { return call_i(e, A_INPUT_WAS_PRESSED, game(), {a}); };
    auto held = [&](u32 a) { return call_i(e, A_INPUT_IS_HELD, game(), {a}); };
    auto unit0 = [&]() { return e.r32(e.r32(s + 0x20) + 0x14); };
    if (e.r8(s + 0x108) != 0) {
        e.w8(s + 0x108, 0);
        const u32 p = e.r32(A_G_PLAYER);
        if (e.r8(p + 0x5D) == 0 && e.r8(p + 0x5E) == 0) {
            if (al(vt5c(p, 8))) {
                if (e.r32(hud() + 0x84) != 0) {
                    call_v(e, A_HUD_6502C0, e.r32(hud() + 0x84), {1u});
                    const u32 x = e.r32(hud() + 0x84);
                    if (e.r32(x + 0x20) != 0) vt34(e.r32(x + 0x20), 1u);
                    e.wf(e.r32(hud() + 0x84) + 0x5C, 0.25f);
                }
            } else {
                const u32 b = e.r32(hud() + 0x4C);
                if (e.r32(b + 0x30) != 1) {
                    call_v(e, A_BINOC_UPDATE_ZOOM, b, {});
                    e.wf(e.r32(hud() + 0x4C) + 0x38, e.rf(e.r32(0x548602)));   // operand of 5485FE: 0.25f or our cell ([scale] binoc_zoom)
                }
            }
        }
    }
    if (e.r8(s + 0x109) != 0) {
        e.w8(s + 0x109, 0);
        const u32 p = e.r32(A_G_PLAYER);
        if (e.r8(p + 0x5D) == 0 && e.r8(p + 0x5E) == 0 && al(vt5c(p, 8))) {
            const u32 x = e.r32(hud() + 0x84);
            if (x != 0 && e.r32(x + 0x2C) != 0) {
                e.w32(e.r32(x + 0x2C) + 0x388, e.r32(s + 0x10C));
                e.w32(e.r32(x + 0x2C) + 0x384, e.r32(s + 0x110));
            }
        }
    }
    {
        const u32 g = e.r32(s + 0x44);
        if (!al(call_i(e, A_HUD_ANY_UNIT_HAS_GROUP, s, {g})) || e.r32(s + 0x44) == 0)
            call_v(e, A_HUD_STEP_GROUP, s, {1u, 0u});
    }
    call_v(e, A_HUD_HIDE_SLOT_WIDGETS, s, {});
    call_v(e, A_HUD_UPDATE_GROUP_SIGHT, s, {});
    u32 idx = 0;
    u8 f85 = 0;
    {
        const u32 k = e.r32(s + 0x44);
        if (k == 3) {
            if (e.r8(s + 0xD6) != 0) {
                idx = 4;
            } else {
                idx = 1;
                vt34(e.r32(s + 0xC4), e.r8(s + 0xD4));
                vt34(e.r32(s + 0xC8), e.r8(s + 0xD4));
                vt34(e.r32(s + 0xCC), e.r8(s + 0xD4));
                u32 c = e.r32(A_G_PLAYER);
                if (al(vt5c(c, 0x18))) c = e.r32(e.r32(A_G_PLAYER) + 0x3D0);
                const float l8c = fld32(e, c + 0x63C);
                const float l7c = (float)((R)l8c * (R)0.0199999996f);
                const float y = (float)((R)l7c + (R)0.280555010f);
                call_v(e, A_GUI_SET_LOCAL_Y, e.r32(s + 0xC4), {x87_fcopy(bitsf(y))});
                const float x1 = (float)((R)0.215625003f - (R)l7c);
                call_v(e, A_GUI_SET_LOCAL_X, e.r32(s + 0xC8), {x87_fcopy(bitsf(x1))});
                const float x2 = (float)((R)l7c + (R)0.284375012f);
                call_v(e, A_GUI_SET_LOCAL_X, e.r32(s + 0xCC), {x87_fcopy(bitsf(x2))});
            }
        } else if (k == 4) {
            idx = 2;
        } else if (k == 5) {
            const u32 w = e.r32(s + 0x98);
            call_v(e, vfn(e, w, 0x88), w, {e.r8(s + 0xD5) != 0 ? 1u : 0u, 0u, bitsf(1.0f)});
            idx = 3;
        }
    }
    if (al(pressed(0x99))) e.w32(s + 0x104, e.r32(A_G_TIME));
    const u32 mk = e.local_mark();
    const u32 pitch = e.local(4), yaw = e.local(4), msg = e.local(0x40), ent = e.local(0x30), angs = e.local(16);
    auto leave = [&]() { e.local_release(mk); };
    {
        u32 sel = 0xFFFFFFFFu;
        if (al(pressed(0x9C))) sel = 2;
        else if (al(pressed(0x9D))) sel = 3;
        else if (al(pressed(0x9E))) sel = 4;
        else if (al(pressed(0x9F))) sel = 5;
        if (sel != 0xFFFFFFFFu) {
            call_v(e, A_HUD_SELECT_GROUP, s, {sel});
        } else if (al(pressed(0x9B)) && al(held(0x99))) {
            const u32 h = hud();
            if (e.r8(e.r32(h + 0xBC) + 5) == 0 && e.r8(e.r32(h + 0xC0) + 5) == 0 && e.r32(s + 0x44) == 3) {
                const u32 lst = e.r32(e.r32(e.r32(game() + 0x19CC) + 4));
                (void)lst;
                const u32 lo = e.r32(e.r32(game() + 0x19CC) + 4);
                const i32 cnt = (i32)e.r32(lo + 8);
                u32 x = e.r32(lo + 4);
                bool found = false;
                for (i32 i = 0; i < cnt; ++i) {
                    if (al(vt5c(x, 0x29)) && e.r8(x + 0x5E) == 0) {
                        const u32 t = e.r32(e.r32(x + 0x174) + 8);
                        if (t == 4 || t == 5 || t == 6 || t == 7) {
                            bool bl = false;
                            bool live = false;
                            const u32 c = e.r32(x + 0x21C);
                            if (c != 0 && al(vt5c(c, 5))) {
                                call_v(e, A_HUD_ENTRYC_CTOR, ent, {e.r32(x + 0x21C)});
                                live = true;
                                bl = call_i(e, A_REC18_INDEX_OF_TARGET, s + 0x20, {ent}) != 0xFFFFFFFFu;
                            }
                            if (live) call_v(e, A_HUD_ENTRYB_DTOR, ent, {});
                            if (bl) { found = true; break; }
                        }
                    }
                    x = e.r32(x + 0x34);
                }
                if (found) {
                    u32 hh = hud();
                    const u32 b = e.r32(hh + 0x4C);
                    if (e.r32(b + 0x40) != 0) {
                        const u32 q = e.r32(b + 0x40);
                        call_v(e, A_HUD_QUEUE_SELECTION, e.r32(hh + 0x8C),
                               {x87_fcopy(e.r32(q + 0x384)), x87_fcopy(e.r32(q + 0x388))});
                        hh = hud();
                    }
                    call_v(e, A_FRONTEND_PUSH_REQUEST, hh, {0x26u, x});
                    return leave();
                }
            }
        } else {
            if (al(call_i(e, A_INPUT_REPEAT_FIRED, game(), {0x9Bu}))) {
                const u32 a9b = 0x9Bu;
                const CallRet r = e.call(A_INPUT_HOLD_TIME, game(), &a9b, 1, RET_ST0);
                const float t = (float)r.st0;
                call_v(e, A_HUD_STEP_GROUP, s, {(r.eax & 0xFFFFFF00u) | (t > 0.0f ? 1u : 0u), 0u});
            } else if (al(held(0x99)) && e.r32(s + 0x44) == 4) {
                const u32 st = call_i(e, A_GAME_SETTINGS, 0, {});
                const R sum = (R)e.rf(st + 0x460) + (R)e.rf(s + 0x104);
                if ((R)e.rf(A_G_TIME) > sum) {
                    const u32 h = hud();
                    if (e.r8(e.r32(h + 0xBC) + 5) == 0 && e.r8(e.r32(h + 0xC0) + 5) == 0) {
                        const u32 w = e.r32(game() + 0x19CC);
                        const i32 cnt = (i32)e.r32(w + 0x21C);
                        u32 nd = e.r32(w + 0x224);
                        u32 x = 0;
                        bool found = false;
                        for (i32 i = 0; i < cnt; ++i) {
                            x = e.r32(nd + 8);
                            if (e.r8(x + 0x5E) == 0 && e.r8(x + 0x468) == 0) {
                                const u32 o = e.r32(x + 0x3BC);
                                if (o != 0 && o == e.r32(A_G_PLAYER)) { found = true; break; }
                            }
                            nd = e.r32(nd);
                        }
                        if (found) {
                            const u32 b = e.r32(h + 0x4C);
                            if (e.r32(b + 0x40) != 0) {
                                const u32 q = e.r32(b + 0x40);
                                call_v(e, A_HUD_QUEUE_SELECTION, e.r32(h + 0x8C),
                                       {x87_fcopy(e.r32(q + 0x384)), x87_fcopy(e.r32(q + 0x388))});
                                e.w8(s + 0x108, e.r32(e.r32(hud() + 0x4C) + 0x30) == 1 ? 1 : 0);
                            } else if (al(vt5c(e.r32(A_G_PLAYER), 8))) {
                                const u32 c2 = e.r32(e.r32(hud() + 0x84) + 0x2C);
                                if (c2 != 0) {
                                    e.w32(s + 0x110, x87_fcopy(e.r32(c2 + 0x384)));
                                    const u32 c3 = e.r32(e.r32(hud() + 0x84) + 0x2C);
                                    const u32 l8c = e.r32(c3 + 0x388);
                                    e.w32(s + 0x10C, l8c);
                                    call_v(e, A_HUD_QUEUE_SELECTION, e.r32(hud() + 0x8C),
                                           {x87_fcopy(e.r32(s + 0x110)), x87_fcopy(l8c)});
                                    const bool ok = e.r32(e.r32(hud() + 0x84) + 0x74) == 1;
                                    e.w8(s + 0x109, 1);
                                    e.w8(s + 0x108, ok ? 1 : 0);
                                }
                            }
                            call_v(e, A_FRONTEND_PUSH_REQUEST, hud(), {0x26u, x});
                            e.w8(x + 0x468, 1);
                            return leave();
                        }
                    }
                }
            }
        }
    }
    // L839
    {
        const u32 M = call_i(e, A_POSE_WORLD_MATRIX, e.r32(s + 0x40), {});
        to_pitch_yaw_521370(e, v3_load(e, M + 0x20), pitch, yaw);
    }
    const u32 kk = e.r32(s + 0x44);
    e.w32(s + 0x54, e.r32(e.r32(hud() + 0xCC) + 0x4C));
    auto finish_c2 = [&]() {
        const u32 w = e.r32(s + 0xC0);
        vt34(w, 1u);
        e.w32(s + 0xD0, idx);
        leave();
    };
    if (kk == 0) return finish_c2();
    if (al(call_i(e, A_HUD_HOLDS_KIND_ROLE, s, {}))) {
        u8 f86 = 0;
        bool goto_s = false;
        if (al(call_i(e, A_HUD_ANY_ENTRY_HAS_ROLE, s, {2u})) || al(call_i(e, A_HUD_ANY_ENTRY_HAS_ROLE, s, {3u}))) {
            f86 = 1;
            if (e.r32(s + 0x54) != 0) {
                goto_s = true;
                u32 best = 0;
                float bestd = -1.0f;
                for (i32 i = 0; i < (i32)e.r32(s + 0x24); ++i) {
                    const u32 u = e.r32(e.r32(s + 0x20) + (u32)i * 0x18 + 0x14);
                    if (u == 0) continue;
                    if (!al(call_i(e, A_UNIT_IS_LOCAL_ROLE, u, {2u})) && !al(call_i(e, A_UNIT_IS_LOCAL_ROLE, u, {3u})))
                        continue;
                    const u32 pt = call_i(e, A_POSE_WORLD_POS, e.r32(s + 0x54), {});
                    const u32 pu = call_i(e, A_POSE_WORLD_POS, u, {});
                    const V3 d{e.rf(pu) - e.rf(pt), e.rf(pu + 4) - e.rf(pt + 4), e.rf(pu + 8) - e.rf(pt + 8)};
                    const float d2 = len_sq_427e30<R>(d);
                    const float rr = fld32(e, u + 0x49C);
                    if (rr > d2) {
                        if (best == 0 || bestd > d2) { best = u; bestd = d2; }
                    }
                }
                {
                    const u32 t = e.r32(s + 0x54);
                    if (al(call_i(e, vfn(e, t, 0x10C), t, {}))) {
                        const u32 u0 = unit0();
                        if (al(vt5c(u0, 0xF))) call_i(e, A_UNIT_IS_LOCAL_ROLE, unit0(), {2u});
                    }
                }
                if (best == 0) {
                    e.w32(s + 0x54, 0);
                } else if (call_fc(e, A_RECON_RELATION, e.r32(best + 0x54), e.r32(s + 0x54), {}) == 1) {
                    const u32 w = e.r32(s + 0x6C + idx * 0x14);
                    if (w != 0) {
                        vt34(w, e.r8(s + 0xD4));
                        f85 = 1;
                    }
                } else if (!al(vt5c(e.r32(s + 0x54), 0x36))) {
                    const u32 w = e.r32(s + 0x60 + idx * 0x14);
                    if (w != 0 && call_fc(e, A_RECON_RELATION, e.r32(best + 0x54), e.r32(s + 0x54), {}) != 2 &&
                        e.r32(s + 0x54) != unit0())
                        vt34(w, e.r8(s + 0xD4));
                }
            }
        }
        if (!goto_s) {
            // R (5488A3)
            const u32 t = e.r32(s + 0x54);
            if (t != 0 && call_fc(e, A_RECON_RELATION, e.r32(unit0() + 0x54), t, {}) == 0 &&
                !al(vt5c(e.r32(s + 0x54), 0x36))) {
                const u32 w = e.r32(s + 0x60 + idx * 0x14);
                if (w != 0 && e.r32(s + 0x54) != unit0()) vt34(w, e.r8(s + 0xD4));
            }
        }
        // S (5488FE)
        u32 id = 0;
        u32 flag = 0;
        if (f86 != 0) {
            const u32 t = e.r32(s + 0x54);
            if (t != 0 && e.r32(t + 0x54) != e.r32(unit0() + 0x54) && al(call_i(e, vfn(e, t, 0x10C), t, {}))) {
                const u32 t2 = e.r32(s + 0x54);
                id = e.r16(t2 + 0x174);
                flag = 1;
                if (e.r8(A_G_DEBUG_DRAW) != 0) {
                    const u32 c1 = call_i(e, A_COLOR_STATIC_RED, 0, {});
                    const u32 c2 = call_i(e, A_COLOR_STATIC_RED, 0, {});
                    const u32 pos = call_i(e, A_POSE_WORLD_POS, e.r32(s + 0x54), {});
                    call_fc(e, A_DEBUG_WIRE_SPHERE, pos, c2, {bitsf(25.0f), c1, 1u}, RET_VOID);
                }
            }
        }
        const u32 ref = e.r32(s + 0x40);
        const u32 pr = pressed(0x99);
        const u32 hd = held(0x99);
        const u32 pos = call_i(e, A_POSE_WORLD_POS, ref, {});
        call_i(e, A_AIM_MSG79_CTOR, msg,
               {e.r32(s + 0x44), x87_fcopy(e.r32(pos)), x87_fcopy(e.r32(pos + 4)), x87_fcopy(e.r32(pos + 8)),
                x87_fcopy(e.r32(yaw)), x87_fcopy(e.r32(pitch)), hd, pr, flag, id});
        for (i32 i = 0; i < (i32)e.r32(s + 0x24); ++i) {
            const u32 u = e.r32(e.r32(s + 0x20) + (u32)i * 0x18 + 0x14);
            if (u != 0 && al(call_i(e, A_HUD_UNIT_HAS_KIND_ROLE, s, {u})))
                call_v(e, A_SESSION_ROUTE_MESSAGE, e.r32(e.r32(s + 0x20) + (u32)i * 0x18 + 0x14), {msg, 3u, 0u});
        }
        if (e.r32(s + 0x44) == 5) {
            e.w8(s + 0x100, e.r8(s + 0x100) | (u8)held(0x99));
            u8 a = 1;
            if (al(held(0x4B)) || al(held(0xEC))) a = 0;
            e.w8(s + 0x100, e.r8(s + 0x100) & a);
            u8 b = 1;
            if (!al(held(0x99)) && al(call_i(e, A_HUD_STATE_IS_ENGAGED, e.r32(hud() + 0x4C), {}))) b = 0;
            e.w8(s + 0x100, e.r8(s + 0x100) & b);
            if (e.r8(s + 0x100) != 0) {
                for (u32 g = e.r32(unit0() + 0x48); g != 0; g = e.r32(g + 0x44)) {
                    if (al(vt5c(g, 0x24)) && e.r32(e.r32(g + 0x3F4) + 0x80) == 9) {
                        e.w8(s + 0x100, 0);
                        break;
                    }
                }
                if (e.r8(s + 0x100) != 0) {
                    if (al(vt5c(unit0(), 0xE))) {
                        const u32 p = call_i(e, A_MATRIX_ANIM_ANGLES, unit0() + 0x74, {angs});
                        const float a0 = -fld32(e, p);
                        call_v(e, A_HUD_ORBIT_CAMERA, e.r32(hud() + 0x80), {x87_fcopy(bitsf(a0))});
                        call_v(e, A_BINOC_RESET, e.r32(hud() + 0x4C), {});
                    } else {
                        call_v(e, A_HUD_RESET_ORBIT_CAMERA, e.r32(hud() + 0x7C), {});
                        call_v(e, A_BINOC_RESET, e.r32(hud() + 0x4C), {});
                    }
                }
            }
        } else {
            e.w8(s + 0x100, 0);
        }
    }
    // P (549134)
    if (e.r32(s + 0x44) == 0) return finish_c2();
    if (al(call_i(e, A_INPUT_547250, game(), {0x99u}))) return finish_c2();
    if (f85 == 0) {
        const u32 w = e.r32(s + 0x5C + idx * 0x14);
        if (w != 0) vt34(w, e.r8(s + 0xD4));
    }
    {
        const u32 m = e.r32(e.r32(A_G_F8A0C4) + 0x178);
        if (m == 1) {
            const u32 w = e.r32(s + 0x64 + idx * 0x14);
            if (w != 0) vt34(w, e.r8(s + 0xD4));
        } else if (m == 2) {
            const u32 w = e.r32(s + 0x68 + idx * 0x14);
            if (w != 0) vt34(w, e.r8(s + 0xD4));
        }
    }
    e.w32(s + 0xD0, idx);
    leave();
}
template <class E> inline void hud_wg_update_5484f0(E& e, u32 s) {
    if (pc_mode() == PC53) hud_wg_update_t<double>(e, s);
    else hud_wg_update_t<float>(e, s);
}

// ================================================================== 0x546A20 BSP_HudWeaponGroupScreen_Layout (fn 177)
// thiscall(scr), ret 0. [D0h] = 0; [58h] != 0 -> 5 nhom (AA, art, torpedo, DC, rocket): widget nhom theo ten, nhom 1 (art)
// them 3 icon cross [C4h]/[C8h]/[CCh]; 5 o icon [5Ch + 14h*g + 4*j] (o bi bo qua theo nhom = 0); o 1 co icon F2:
// dat vi tri = nua kich thuoc, nhom 2/1 sua y. Cuoi: CrosshairDisable [C0h], GunState [FCh] (an), circle [D8h] tu [DCh].
// Chuoi tam NativeString {len, data}: Resize 0x41DD40 + memcpy, tra khoi ve pool 0x419CC0/0xBD1510.
enum : u32 {
    A_GUI_FIND_CHILD = ::game::exe::fn::widget::findChild,          // thiscall(w, str*, 1), ret 8 -> eax
    A_GUI_GET_SIZE = ::game::exe::fn::hud::BSP_GuiWidget_GetSize,            // thiscall(w) -> eax (float[2]*)
    A_GUI_SET_POS_BOUNDS = ::game::exe::fn::widget::setLocalPlace,      // thiscall(w, V3*), ret 4
    A_GUI_GET_RESOLVED_POS = ::game::exe::fn::widget::place,    // thiscall(w, V3* out), ret 4
    A_GUI_SET_RESOLVED_POS = ::game::exe::fn::widget::setPlace,    // thiscall(w, V3*), ret 4
};
template <class E> inline void hud_wg_layout_546a20(E& e, u32 s) {
    e.w32(s + 0xD0, 0);
    const u32 mk = e.local_mark();
    const u32 gs = e.local(8), t = e.local(8), pos = e.local(16), pos2 = e.local(16), out = e.local(16);
    auto str0 = [&](u32 st) { e.w32(st, 0); e.w32(st + 4, 0); };
    auto find = [&](u32 w, u32 st) { return call_i(e, A_GUI_FIND_CHILD, w, {st, 1u}); };
    // Resize(n, flag) + memcpy(data, lit, len + add) neu data != 0
    auto rsz = [&](u32 st, u32 n, u32 flag, const char* lit, u32 litn, u32 add) {
        call_v(e, A_NSTR_RESIZE, st, {n, flag});
        if (e.r32(st + 4) != 0) nstr_copy(e, st, lit, litn, e.r32(st) + add);
    };
    if (e.r32(s + 0x58) != 0) {
        static constexpr u32 kNames[5] = {::game::exe::var::text::ship_AA_Group, ::game::exe::var::text::ship_art_Group, ::game::exe::var::text::ship_torpedo_Group, ::game::exe::var::text::ship_DC_Group, ::game::exe::var::text::ship_rocket_Group};
        for (u32 g = 0; g < 5; ++g) {
            str0(gs);
            call_v(e, A_NSTR_ASSIGN_CSTR, gs, {kNames[g]});
            const u32 grp = find(e.r32(s + 0x58), gs);
            if (g == 1) {
                str0(t);
                rsz(t, 0x11, 1, "cross_botton_Icon", 18, 1);
                e.w32(s + 0xC4, find(grp, t));
                nstr_free(e, t);
                str0(t);
                rsz(t, 0xF, 1, "cross_left_Icon", 16, 1);
                e.w32(s + 0xC8, find(grp, t));
                nstr_free(e, t);
                str0(t);
                rsz(t, 0x10, 1, "cross_right_Icon", 17, 1);
                e.w32(s + 0xCC, find(grp, t));
                nstr_free(e, t);
            }
            for (u32 j = 0; j < 5; ++j) {
                const u32 slot = s + 0x5C + 0x14 * g + 4 * j;
                e.w32(slot, 0);
                str0(t);
                bool skip = false;
                switch (j) {
                case 0: rsz(t, 0xB, 0, "cross__Icon", 12, 0); break;
                case 1:
                    if (g == 3) skip = true;
                    else rsz(t, 0xC, 0, "cross_F_Icon", 13, 0);
                    break;
                case 2: rsz(t, 0xC, 0, "cross_H_Icon", 13, 0); break;
                case 3:
                    if (g == 3 || g == 2) skip = true;
                    else call_v(e, A_NSTR_ASSIGN_CSTR, t, {::game::exe::var::text::cross_HF_Icon});
                    break;
                default:
                    if (g == 1 || g == 3 || g == 2) skip = true;
                    else call_v(e, A_NSTR_ASSIGN_CSTR, t, {::game::exe::var::text::cross_L_Icon});
                    break;
                }
                if (skip) continue;
                e.w32(slot, find(grp, t));
                nstr_free(e, t);
            }
            const u32 w1 = e.r32(s + 0x60 + 0x14 * g);
            if (w1 != 0) {
                str0(t);
                rsz(t, 0xD, 1, "cross_F2_Icon", 14, 1);
                const u32 f2 = find(e.r32(s + 0x60 + 0x14 * g), t);
                nstr_free(e, t);
                const u32 sz = call_i(e, A_GUI_GET_SIZE, e.r32(s + 0x60 + 0x14 * g), {});
                const float sx = fld32(e, sz), sy = fld32(e, sz + 4);
                e.wf(pos, (float)((double)sx * 0.5));
                e.wf(pos + 4, (float)(0.5 * (double)sy));
                e.wf(pos + 8, 0.0f);
                call_v(e, A_GUI_SET_POS_BOUNDS, f2, {pos});
                call_v(e, A_GUI_GET_RESOLVED_POS, f2, {out});
                if (g == 2) {
                    e.w32(pos2, e.r32(out));
                    e.wf(pos2 + 4, 0.477777779f);
                    e.wf(pos2 + 8, 0.0f);
                    call_v(e, A_GUI_SET_RESOLVED_POS, f2, {pos2});
                } else if (g == 1) {
                    e.w32(pos2, e.r32(out));
                    e.wf(pos2 + 4, 0.5f);
                    e.wf(pos2 + 8, 0.0f);
                    call_v(e, A_GUI_SET_RESOLVED_POS, f2, {pos2});
                }
            }
            nstr_free(e, gs);
        }
    }
    str0(t);
    rsz(t, 0x15, 1, "CrosshairDisable_Icon", 22, 1);
    e.w32(s + 0xC0, find(e.r32(s + 0xDC), t));
    nstr_free(e, t);
    str0(t);
    rsz(t, 0xD, 1, "GunState_Icon", 14, 1);
    e.w32(s + 0xFC, find(e.r32(s + 0xDC), t));
    nstr_free(e, t);
    {
        const u32 w = e.r32(s + 0xFC);
        call_v(e, vfn(e, w, 0x34), w, {0u});
    }
    str0(t);
    rsz(t, 0xE, 1, "circle_Section", 15, 1);
    e.w32(s + 0xD8, find(e.r32(s + 0xDC), t));
    nstr_free(e, t);
    e.local_release(mk);
}

// ================================================================== 0x653200 BSP_Hud_PayloadIconFrame (fn 178)
// stdcall(o), ret 4 -> eax: chuoi o->vt18(kind) -> so khung icon.
template <class E> inline u32 hud_payload_icon_frame_653200(E& e, u32 o) {
    auto q = [&](u32 k) { return (call_i(e, vfn(e, o, 0x18), o, {k}) & 0xFF) != 0; };
    if (q(0x12)) return 0xE;
    if (q(9)) return e.r8(o + 0x82C) != 0 ? 0x16u : 6u;
    if (q(0x13) || q(0x17)) return 0xF;
    if (q(0x10)) return 0x11;
    if (q(0x11)) return 0x13;
    if (q(0x16)) return 0x10;
    if (q(0xE)) return 0xD;
    if (q(0x15)) return 0x10;
    if (q(7)) return 4;
    if (q(0xD)) return e.r8(o + 0x808) != 0 ? 0x15u : 0xCu;
    if (q(0xA)) return e.r8(o + 0x808) != 0 ? 8u : 7u;
    if (q(8)) return 5;
    if (q(0xB)) return 9;
    return q(0xC) ? 0xBu : 3u;
}

// ================================================================== 0x6926F0 BSP_AwardTracker_UpdateWeaponHints (fn 179)
// thiscall(tracker), ret 0. Bo qua neu nguoi choi local co co +19h, che do 9, hint dang hien, hoac co ten hint dang chay.
// Chon ten hint vu khi: tau/ten lua (vt5C 6/1Bh) -> theo nhom HUD [[E198C4]+50h]+44h (AAFLAK.., 1..5);
// may bay (18h/0Fh) -> 0x7BCA50 OrdnanceIconKind; roi TriggerHint(&str, 0) + huy chuoi.
enum : u32 {
    A_GAME_EFFECTIVE_MODE = ::game::exe::fn::session::gameMode,   // thiscall(game) -> eax
    A_AWARDHINT_IS_ACTIVE = ::game::exe::fn::other::BSP_AwardHint_IsActive,   // thiscall(h) -> al
    A_AWARD_COPY_HINT_NAME = ::game::exe::fn::awardTracker::copyActiveHintName,  // thiscall(t, str* out), ret 4 -> eax
    A_PLANE_ORDNANCE_ICON = ::game::exe::fn::planes::BSP_Plane_OrdnanceIconKind,   // thiscall(plane) -> eax
    A_AWARD_TRIGGER_HINT = ::game::exe::fn::awardTracker::triggerHint,    // thiscall(t, str*, 0), ret 8
};
template <class E> inline void award_update_weapon_hints_6926f0(E& e, u32 t) {
    {
        const u32 g = e.r32(A_G_GAME);
        if (e.r8(e.r32(g + e.r32(g + 0x18EC) * 4 + 0x18CC) + 0x19) != 0) return;
        if (call_i(e, A_GAME_EFFECTIVE_MODE, g, {}) == 9) return;
    }
    if ((call_i(e, A_AWARDHINT_IS_ACTIVE, e.r32(e.r32(A_G_HUD) + 0xA4), {}) & 0xFF) != 0) return;
    const u32 mk = e.local_mark();
    const u32 nm = e.local(8), st = e.local(8);
    auto leave = [&]() { e.local_release(mk); };
    {
        const u32 r = call_i(e, A_AWARD_COPY_HINT_NAME, t, {nm});
        const bool bl = e.r32(r) != 0;
        nstr_free(e, nm);
        if (bl) return leave();
    }
    auto p = [&]() { return e.r32(A_G_PLAYER); };
    auto q = [&](u32 k) { const u32 o = p(); return (call_i(e, vfn(e, o, 0x5C), o, {k}) & 0xFF) != 0; };
    if (p() == 0) return leave();
    if (q(0x18) && e.r8(e.r32(e.r32(A_G_HUD) + 0x68) + 8) == 0) return leave();
    if (q(6) && e.r8(e.r32(e.r32(A_G_HUD) + 0x78) + 8) == 0) return leave();
    call_v(e, A_NSTR_ASSIGN, st, {::game::exe::var::strings::empty});
    u32 name = 0;
    if (q(6) || q(0x1B)) {
        switch (e.r32(e.r32(e.r32(A_G_HUD) + 0x50) + 0x44)) {
        case 1: case 2: name = ::game::exe::var::text::AAFLAK; break;   // AAFLAK
        case 3: name = ::game::exe::var::text::ARTILLERY; break;           // ARTILLERY
        case 4: name = ::game::exe::var::text::TORPEDO_SHIP; break;           // TORPEDO_SHIP
        case 5: name = ::game::exe::var::text::DC_SHIP; break;           // DC_SHIP
        default: break;
        }
    } else if (q(0x18) || q(0xF)) {
        const u32 pl = q(0x18) ? e.r32(e.r32(A_G_PLAYER) + 0x3D0) : e.r32(A_G_PLAYER);
        const u32 k = call_i(e, A_PLANE_ORDNANCE_ICON, pl, {});
        if (k == 9) name = ::game::exe::var::text::BOMB;              // BOMB
        else if (k == 0xA) name = ::game::exe::var::text::TORPEDO_PLANE;       // TORPEDO_PLANE
        else if (k == 0x12) name = ::game::exe::var::text::ROCKET;      // ROCKET
        else if (k == 0xB) name = ::game::exe::var::text::DC_PLANE;       // DC_PLANE
        else if (k == 0xC || k == 0xF) name = ::game::exe::var::text::PARATROOPER;   // PARATROOPER
        else if (e.r8(pl + 0xC24) != 0) name = ::game::exe::var::text::MACHINEGUN; // MACHINEGUN
    }
    if (name != 0) call_v(e, A_NSTR_ASSIGN_CSTR, st, {name});
    call_v(e, A_AWARD_TRIGGER_HINT, t, {st, 0u});
    call_v(e, A_NSTR_DESTROY, st, {});
    leave();
}

// ================================================================== 0x430020 BSP_TorpedoViewCamera_Step (fn 180)
// thiscall(cam, float dt), ret 4. Diem nhin = dau dan [398h] (hoac [39Ch] cu), lui theo huong ngang 30 (tham so
// [E08080h]) va cao 3 ([E08084h]); buoc con <= [E08074h], he so f = [E08078h]*buoc/[E08074h]. Moi buoc: tia 0x98ADD0 tu
// (camera.x, 3, camera.z) toi dich, cham -> nang y; noi suy vi tri [3A8h..] (y theo [E0807Ch]), dich [3B4h..], huong
// up [3C0h..] ve (0,1,0); dat ma tran [74h] (hang 1/2/3 = up/forward/pos), truc chuan 0x85DC80. Cuoi: lam moi pose.
enum : u32 {
    A_HITREC_RESET = ::game::exe::fn::hit::reset,
    A_HITREC_DESTROY = ::game::exe::fn::hit::letGo,
    A_SPATIAL_INDEX = ::game::exe::fn::hit::space,          // () -> eax
    A_SPATIAL_QUERY_SEGMENT = ::game::exe::fn::hit::lineThroughTree,  // thiscall(idx, a*, b*, 0, hr*, 0), ret 14h -> al
    A_G_TVC_STEP = ::game::exe::var::data::data_E08074, A_G_TVC_RATE = ::game::exe::var::data::data_E08078, A_G_TVC_YRATE = ::game::exe::var::data::data_E0807C, A_G_TVC_BACK = ::game::exe::var::data::data_E08080,
    A_G_TVC_UP = ::game::exe::var::data::data_E08084,
};
template <class E> inline void cam_tail_refresh(E& e, u32 c) {
    e.w8(c + 0xC8, 0);
    e.w8(c + 0x10C, 0);
    for (u32 n = e.r32(c + 0x48); n != 0; n = e.r32(n + 0x44)) call_v(e, A_SCENE_INVALIDATE, n, {});
    if (e.r8(c + 0xC8) == 0) call_v(e, A_POSE_REFRESH, c, {});
    const u32 w = e.r32(c + 0x1BC);
    call_v(e, vfn(e, w, 0x34), w, {c + 0xCC});
}
template <class R, class E> inline void torpedo_view_cam_step_t(E& e, u32 c, float dt) {
    using V = R;
    float b4, b0, ac;
    u32 t = e.r32(c + 0x398);
    if (t != 0) {
        if (e.r8(t + 0xC8) == 0) call_v(e, A_POSE_REFRESH, t, {});
        const u32 px = e.r32(t + 0xFC), py = e.r32(t + 0x100), pz = e.r32(t + 0x104);
        e.w32(c + 0x39C, px);
        e.w32(c + 0x3A0, py);
        e.w32(c + 0x3A4, pz);
        b4 = fbits(px);
        b0 = fbits(py);
        ac = fbits(pz);
        t = e.r32(c + 0x398);
        if (e.r8(t + 0xC8) == 0) call_v(e, A_POSE_REFRESH, t, {});
        const V3 n = normalize_floor_42b260(V3{fld32(e, t + 0xEC), 0.0f, fld32(e, t + 0xF4)});
        const float g = e.rf(A_G_TVC_BACK);
        const float d0 = (float)((V)n.x * (V)g), dc = (float)((V)g * (V)n.y), d9 = (float)((V)g * (V)n.z);
        b4 = (float)((V)b4 - (V)d0);
        b0 = (float)((V)b0 - (V)dc);
        ac = (float)((V)ac - (V)d9);
        if (0.0f > b0) b0 = e.rf(A_G_TVC_UP);
        else b0 = (float)((V)b0 + (V)e.rf(A_G_TVC_UP));
    } else {
        b4 = fld32(e, c + 0x39C);
        ac = e.rf(c + 0x3A4);
        const V3 n = normalize_floor_42b260(V3{fld32(e, c + 0x94), 0.0f, fld32(e, c + 0x9C)});
        const float d0 = (float)((V)n.x * (V)100.0), dc = (float)((V)100.0 * (V)n.z);
        b4 = (float)((V)b4 - (V)d0);
        ac = (float)((V)ac - (V)dc);
        b0 = 30.0f;
    }
    if (dt > 0.0f) {
        const u32 M = c + 0x74;
        const u32 mk = e.local_mark();
        const u32 hr = e.local(0x60), sa = e.local(16), sb = e.local(16);
        float rem = dt;
        for (;;) {
            const float sx = e.rf(A_G_TVC_STEP);
            const float step = (rem > sx) ? e.rf(A_G_TVC_STEP) : rem;
            const float f = (float)(((V)e.rf(A_G_TVC_RATE) * (V)step) / (V)sx);
            const float a8 = e.rf(c + 0xA4), a4 = e.rf(c + 0xA8), a0 = e.rf(c + 0xAC);
            call_v(e, A_HITREC_RESET, hr, {});
            e.wf(sa, a8);
            e.wf(sa + 8, a0);
            e.w32(sa + 4, e.r32(A_G_TVC_UP));
            e.w32(sb, e.r32(c + 0x39C));
            e.w32(sb + 4, e.r32(c + 0x3A0));
            e.w32(sb + 8, e.r32(c + 0x3A4));
            const u32 si = call_i(e, A_SPATIAL_INDEX, 0, {});
            if ((call_i(e, A_SPATIAL_QUERY_SEGMENT, si, {sa, sb, 0u, hr, 0u}) & 0xFF) != 0 && e.r32(hr + 0x38) != 0) {
                const u32 h = e.r32(hr + 0x38);
                const u32 en = e.r32(hr);
                if (e.r8(en + 0xC8) == 0) call_v(e, A_POSE_REFRESH, en, {});
                const float v = (float)(((V)e.rf(e.r32(h + 0x24) + 4) + (V)e.rf(en + 0x100)) + (V)4.0);
                if (v > b0) b0 = v;
            }
            const float p1 = fld32(e, c + 0x3A8);
            const float nx = (float)((V)p1 + ((V)b4 - (V)p1) * (V)f);
            e.wf(c + 0x3A8, nx);
            const float p2 = fld32(e, c + 0x3AC);
            const float g = e.rf(A_G_TVC_YRATE);
            const float ny = (float)((V)p2 + ((V)b0 - (V)p2) * (V)g);
            e.wf(c + 0x3AC, ny);
            const float p3 = fld32(e, c + 0x3B0);
            const float nz = (float)((V)p3 + ((V)ac - (V)p3) * (V)f);
            e.wf(c + 0x3B0, nz);
            const float r0 = e.rf(c + 0x94), r1 = e.rf(c + 0x98), r2 = e.rf(c + 0x9C);
            const float q0 = e.rf(c + 0x84), q1 = e.rf(c + 0x88), q2 = e.rf(c + 0x8C);
            const float A8 = (float)((V)a8 + ((V)nx - (V)a8) * (V)f);
            float vx = e.rf(c + 0x39C), vy = e.rf(c + 0x3A0), vz = e.rf(c + 0x3A4);
            const float A4 = (float)((V)a4 + (V)g * ((V)ny - (V)a4));
            const float A0 = (float)((V)a0 + (V)f * ((V)nz - (V)a0));
            if (0.0f > e.rf(c + 0x3A0)) vy = e.rf(A_G_TVC_UP);
            else vy = (float)((V)vy + (V)e.rf(A_G_TVC_UP));
            vx = (float)((V)vx - (V)A8);
            vy = (float)((V)vy - (V)A4);
            vz = (float)((V)vz - (V)A0);
            const V3 fw = normalize_floor_42b260(V3{vx, vy, vz});
            float dx = (float)((V)fw.x - (V)e.rf(c + 0x3B4));
            float dy = (float)((V)fw.y - (V)e.rf(c + 0x3B8));
            float dz = (float)((V)fw.z - (V)e.rf(c + 0x3BC));
            dx = (float)((V)dx * (V)f);
            dy = (float)((V)dy * (V)f);
            dz = (float)((V)dz * (V)f);
            e.wf(c + 0x3B4, (float)((V)dx + (V)e.rf(c + 0x3B4)));
            e.wf(c + 0x3B8, (float)((V)e.rf(c + 0x3B8) + (V)dy));
            e.wf(c + 0x3BC, (float)((V)e.rf(c + 0x3BC) + (V)dz));
            float k0 = (float)((V)e.rf(c + 0x3B4) - (V)r0);
            float k1 = (float)((V)e.rf(c + 0x3B8) - (V)r1);
            float k2 = (float)((V)e.rf(c + 0x3BC) - (V)r2);
            k0 = (float)((V)k0 * (V)f);
            k1 = (float)((V)k1 * (V)f);
            k2 = (float)((V)k2 * (V)f);
            const float Fx = (float)((V)r0 + (V)k0), Fy = (float)((V)r1 + (V)k1), Fz = (float)((V)r2 + (V)k2);
            float w0 = (float)((V)0.0 - (V)e.rf(c + 0x3C0));
            float w1 = (float)((V)1.0 - (V)e.rf(c + 0x3C4));
            float w2 = (float)((V)0.0 - (V)e.rf(c + 0x3C8));
            w0 = (float)((V)w0 * (V)f);
            w1 = (float)((V)w1 * (V)f);
            w2 = (float)((V)w2 * (V)f);
            e.wf(c + 0x3C0, (float)((V)w0 + (V)e.rf(c + 0x3C0)));
            e.wf(c + 0x3C4, (float)((V)e.rf(c + 0x3C4) + (V)w1));
            e.wf(c + 0x3C8, (float)((V)e.rf(c + 0x3C8) + (V)w2));
            float u0 = (float)((V)e.rf(c + 0x3C0) - (V)q0);
            float u1 = (float)((V)e.rf(c + 0x3C4) - (V)q1);
            float u2 = (float)((V)e.rf(c + 0x3C8) - (V)q2);
            e.wf(M + 0x30, A8);
            e.wf(M + 0x34, A4);
            e.wf(M + 0x38, A0);
            e.wf(M + 0x20, Fx);
            u0 = (float)((V)u0 * (V)f);
            u1 = (float)((V)u1 * (V)f);
            u2 = (float)((V)u2 * (V)f);
            const float Ux = (float)((V)q0 + (V)u0), Uy = (float)((V)q1 + (V)u1), Uz = (float)((V)q2 + (V)u2);
            e.wf(M + 0x24, Fy);
            e.wf(M + 0x28, Fz);
            e.wf(M + 0x18, Uz);
            e.wf(M + 0x10, Ux);
            e.wf(M + 0x14, Uy);
            orthonormalize_rows_85dc80(e, M);
            call_v(e, A_HITREC_DESTROY, hr, {});
            rem = (float)((V)rem - (V)e.rf(A_G_TVC_STEP));
            if (!(rem > 0.0f)) break;
        }
        e.local_release(mk);
    }
    cam_tail_refresh(e, c);
}
template <class E> inline void torpedo_view_cam_step_430020(E& e, u32 c, float dt) {
    if (pc_mode() == PC53) torpedo_view_cam_step_t<double>(e, c, dt);
    else torpedo_view_cam_step_t<float>(e, c, dt);
}

// ================================================================== 0x430DA0 BSP_BombViewCamera_Step (fn 181)
// thiscall(cam, float dt), ret 4. k = dt * [tuning+E8h]; dich [3B4h..] = vi tri bom [398h] (y >= 3 tru khi duoi -15 va
// bom co dang roi [+314h]+F4h > 0); [3C0h..] += dt * van toc [3CCh..] (kep y van toc >= -3 khi dang roi duoi 0);
// forward [39Ch..] noi suy ve huong toi dich theo k, up [3A8h..] theo k/3 ve (0,1,0); ma tran [74h], truc chuan,
// xoay quanh dich (0,1,0) goc [3F0h] va quanh truc ngang goc [3F4h] (0x42D610); lam moi pose.
enum : u32 { A_MATRIX_ORBIT = ::game::exe::fn::other::BSP_Matrix_OrbitAboutAxisThroughPoint };   // thiscall(M, pivot*, axis*, float), ret 0Ch
template <class R, class E> inline void bomb_view_cam_step_t(E& e, u32 c, float dt) {
    using V = R;
    const u32 T = call_i(e, A_GAME_TUNING, 0, {});
    float k = (float)((V)e.rf(T + 0xE8) * (V)dt);
    bool bl = false;
    const u32 t = e.r32(c + 0x398);
    if (t != 0) {
        if ((call_i(e, vfn(e, t, 0x5C), t, {0x2Bu}) & 0xFF) != 0 &&
            e.rf(e.r32(e.r32(c + 0x398) + 0x314) + 0xF4) > 0.0f)
            bl = true;
        const u32 b = e.r32(c + 0x398);
        if (e.r8(b + 0xC8) == 0) call_v(e, A_POSE_REFRESH, b, {});
        e.w32(c + 0x3B4, x87_fcopy(e.r32(b + 0xFC)));
        e.w32(c + 0x3B8, x87_fcopy(e.r32(b + 0x100)));
        e.w32(c + 0x3BC, x87_fcopy(e.r32(b + 0x104)));
        const float y = e.rf(c + 0x3B8);
        if (3.0f > y && (y > -15.0f || !bl)) e.wf(c + 0x3B8, 3.0f);
    }
    const float tx = (float)((V)e.rf(c + 0x3B4) + (V)e.rf(c + 0x3DC));
    const float ty = (float)((V)e.rf(c + 0x3B8) + (V)e.rf(c + 0x3E0));
    const float tz = (float)((V)e.rf(c + 0x3BC) + (V)e.rf(c + 0x3E4));
    {
        const float vx = (float)((V)dt * (V)e.rf(c + 0x3CC));
        const float vy = (float)((V)e.rf(c + 0x3D0) * (V)dt);
        const float vz = (float)((V)dt * (V)e.rf(c + 0x3D4));
        e.wf(c + 0x3C0, (float)((V)vx + (V)e.rf(c + 0x3C0)));
        e.wf(c + 0x3C4, (float)((V)vy + (V)e.rf(c + 0x3C4)));
        e.wf(c + 0x3C8, (float)((V)e.rf(c + 0x3C8) + (V)vz));
    }
    if (bl && 0.0f > ty && e.rf(c + 0x3C4) > -3.0f) e.wf(c + 0x3C4, -3.0f);
    const float dx = (float)((V)tx - (V)e.rf(c + 0x3C0));
    const float dy = (float)((V)ty - (V)e.rf(c + 0x3C4));
    const float dz = (float)((V)tz - (V)e.rf(c + 0x3C8));
    const float s2 = len_sq_427e30<R>(V3{dx, dy, dz});
    const float l = ((double)s2 > 1e-10) ? crt_sqrt(s2) : 0.0f;
    const float nx = (float)((V)dx / (V)l), ny = (float)((V)dy / (V)l), nz = (float)((V)dz / (V)l);
    {
        const float m = (float)((V)1.0 - (V)k);
        const float fx = (float)((V)m * (V)e.rf(c + 0x39C));
        const float fy = (float)((V)e.rf(c + 0x3A0) * (V)m);
        const float fz = (float)((V)m * (V)e.rf(c + 0x3A4));
        const float gx = (float)((V)nx * (V)k), gy = (float)((V)ny * (V)k), gz = (float)((V)nz * (V)k);
        e.wf(c + 0x39C, (float)((V)gx + (V)fx));
        e.wf(c + 0x3A0, (float)((V)gy + (V)fy));
        e.wf(c + 0x3A4, (float)((V)gz + (V)fz));
    }
    {
        const float k3 = (float)((V)k / (V)3.0);
        const float n = (float)((V)1.0 - (V)k3);
        const float ux = (float)((V)n * (V)e.rf(c + 0x3A8));
        const float uy = (float)((V)e.rf(c + 0x3AC) * (V)n);
        const float uz = (float)((V)n * (V)e.rf(c + 0x3B0));
        const float z0 = (float)((V)0.0 * (V)k3);
        e.wf(c + 0x3A8, (float)((V)z0 + (V)ux));
        e.wf(c + 0x3AC, (float)((V)k3 + (V)uy));
        e.wf(c + 0x3B0, (float)((V)z0 + (V)uz));
    }
    const u32 M = c + 0x74;
    for (u32 i = 0; i < 3; ++i) {
        fcopy(e, M + 0x20 + 4 * i, c + 0x39C + 4 * i);
        fcopy(e, M + 0x10 + 4 * i, c + 0x3A8 + 4 * i);
    }
    orthonormalize_rows_85dc80(e, M);
    fcopy(e, c + 0xA4, c + 0x3C0);
    fcopy(e, c + 0xA8, c + 0x3C4);
    fcopy(e, c + 0xAC, c + 0x3C8);
    const u32 mk = e.local_mark();
    const u32 tgt = e.local(16), ax = e.local(16);
    e.wf(tgt, tx);
    e.wf(tgt + 4, ty);
    e.wf(tgt + 8, tz);
    e.wf(ax, 0.0f);
    e.wf(ax + 4, 1.0f);
    e.wf(ax + 8, 0.0f);
    call_v(e, A_MATRIX_ORBIT, M, {tgt, ax, x87_fcopy(e.r32(c + 0x3F0))});
    call_v(e, A_MATRIX_ORBIT, M, {tgt, M, x87_fcopy(e.r32(c + 0x3F4))});
    e.local_release(mk);
    cam_tail_refresh(e, c);
}
template <class E> inline void bomb_view_cam_step_430da0(E& e, u32 c, float dt) {
    if (pc_mode() == PC53) bomb_view_cam_step_t<double>(e, c, dt);
    else bomb_view_cam_step_t<float>(e, c, dt);
}

// ================================================================== 0x430970 BSP_BombViewCamera_UpdateVelocity (fn 182)
// thiscall(cam, khong dung), ret 4. h = do cao tren mat dat (0x903860, kep >= 8); k = InterpClamped(0, tuning theo loai
// [228h] (2Bh/33h/2Ah), h) hoac tuning+138h; dich = vi tri [244h] + 1.6 * van toc muc tieu; van toc mong muon =
// huong * (l - k) / 1.6 (khong muc tieu: * 0.8, y >= nua toc ngang); [25Ch..] = (1-a)*moi + a*cu (a = [268h]);
// [268h] > tuning+F4h -> giam tuning+F0h.
enum : u32 { A_WORLD_GROUND_HEIGHT = ::game::exe::fn::planes::groundHeight };   // thiscall(world, pos*, float* out), ret 8
template <class R, class E> inline void bomb_view_cam_update_velocity_t(E& e, u32 c) {
    using V = R;
    const u32 mk = e.local_mark();
    const u32 hout = e.local(4), vout = e.local(16);
    call_v(e, A_WORLD_GROUND_HEIGHT, e.r32(e.r32(A_G_GAME) + 0x19CC), {c + 0x244, hout});
    float h = e.rf(hout);
    if (8.0f > h) h = 8.0f;
    const float d = (float)((V)e.rf(c + 0x248) - (V)h);
    float k;
    u32 t = e.r32(c + 0x228);
    if (t != 0) {
        u32 o0, o1, o2;
        if ((call_i(e, vfn(e, t, 0x5C), t, {0x2Bu}) & 0xFF) != 0) {
            o0 = 0x100; o1 = 0xFC; o2 = 0x104;
        } else {
            t = e.r32(c + 0x228);
            if ((call_i(e, vfn(e, t, 0x5C), t, {0x33u}) & 0xFF) != 0) {
                o0 = 0x110; o1 = 0x10C; o2 = 0x114;
            } else {
                t = e.r32(c + 0x228);
                call_i(e, vfn(e, t, 0x5C), t, {0x2Au});
                o0 = 0x120; o1 = 0x11C; o2 = 0x124;
            }
        }
        const u32 A = call_i(e, A_GAME_TUNING, 0, {});
        const u32 B = call_i(e, A_GAME_TUNING, 0, {});
        const u32 C = call_i(e, A_GAME_TUNING, 0, {});
        k = interp_clamped_419010(0.0f, fld32(e, C + o2), fld32(e, B + o1), fld32(e, A + o0), d);
    } else {
        k = e.rf(call_i(e, A_GAME_TUNING, 0, {}) + 0x138);
    }
    float tx = e.rf(c + 0x244), ty = e.rf(c + 0x248), tz = e.rf(c + 0x24C);
    t = e.r32(c + 0x228);
    if (t != 0) {
        const u32 v = call_i(e, vfn(e, t, 0x34), t, {vout});
        const float sx = (float)((V)e.rf(v) * (V)1.6f);
        const float sy = (float)((V)e.rf(v + 4) * (V)1.6f);
        const float sz = (float)((V)e.rf(v + 8) * (V)1.6f);
        tx = (float)((V)sx + (V)tx);
        ty = (float)((V)sy + (V)ty);
        tz = (float)((V)sz + (V)tz);
    }
    const float dx = (float)((V)tx - (V)e.rf(c + 0x250));
    const float dy = (float)((V)ty - (V)e.rf(c + 0x254));
    const float dz = (float)((V)tz - (V)e.rf(c + 0x258));
    const float s2 = len_sq_427e30<R>(V3{dx, dy, dz});
    const float l = ((double)s2 > 1e-10) ? crt_sqrt(s2) : 0.0f;
    const float nx = (float)((V)dx / (V)l), ny = (float)((V)dy / (V)l), nz = (float)((V)dz / (V)l);
    const float sp = (float)(((V)l - (V)k) / (V)1.6f);
    float vx = (float)((V)nx * (V)sp), vy = (float)((V)ny * (V)sp), vz = (float)((V)sp * (V)nz);
    if (e.r32(c + 0x228) == 0) {
        vx = (float)((V)vx * (V)0.8f);
        vy = (float)((V)vy * (V)0.8f);
        vz = (float)((V)0.8f * (V)vz);
        const float hz = (float)((V)vz * (V)vz + (V)vx * (V)vx);
        const float hl = crt_sqrt(hz);
        const float half = (float)((V)hl * (V)0.5);
        if (half > vy) vy = half;
    }
    const float a = fld32(e, c + 0x268);
    const float m = (float)((V)1.0 - (V)a);
    const float mx = (float)((V)m * (V)vx), my = (float)((V)m * (V)vy), mz = (float)((V)m * (V)vz);
    const float cx = (float)((V)a * (V)e.rf(c + 0x25C));
    const float cy = (float)((V)e.rf(c + 0x260) * (V)a);
    const float cz = (float)((V)a * (V)e.rf(c + 0x264));
    e.wf(c + 0x25C, (float)((V)cx + (V)mx));
    e.wf(c + 0x260, (float)((V)cy + (V)my));
    e.wf(c + 0x264, (float)((V)cz + (V)mz));
    const u32 T = call_i(e, A_GAME_TUNING, 0, {});
    if (e.rf(c + 0x268) > e.rf(T + 0xF4)) {
        const u32 T2 = call_i(e, A_GAME_TUNING, 0, {});
        e.wf(c + 0x268, (float)((V)e.rf(c + 0x268) - (V)e.rf(T2 + 0xF0)));
    }
    e.local_release(mk);
}
template <class E> inline void bomb_view_cam_update_velocity_430970(E& e, u32 c, u32 unused) {
    (void)unused;
    if (pc_mode() == PC53) bomb_view_cam_update_velocity_t<double>(e, c);
    else bomb_view_cam_update_velocity_t<float>(e, c);
}

// ================================================================== 0x4E4000 BSP_Game_EnterFrontEndShell (fn 183)
// thiscall(game), ret 0. Ghi thong ke bo nho, xoa man [E198C8h], man tai (neu can), OnInit, tao Options/Main/Multi menu,
// Lua collectgarbage, mo main menu, nhac, [5D4h] = 5, loi moi, thanh tich GA_HM, tat loading, Session_SetMode(0).
enum : u32 {
    A_G_F8D394 = ::game::exe::var::mission::renderer, A_G_F8BBD8 = ::game::exe::var::mission::sounds, A_G_E198C8 = ::game::exe::var::menu::title, A_G_E198B8 = ::game::exe::var::menus::options,
    A_G_E198AC = ::game::exe::var::menus::main, A_G_E198B4 = ::game::exe::var::menus::network, A_G_E19900 = ::game::exe::var::mission::awards, A_G_F8ABE8 = ::game::exe::var::users,
    A_FMOD_MEM_STATS = ::game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats,          // thiscall(snd, const char*), ret 4
    A_GFX_MGR_SINGLETON = ::game::exe::fn::effects::effectKinds,       // () -> eax
    A_GFX_MGR_86B0B0 = ::game::exe::fn::other::STL_inst_0086b0b0,          // thiscall(m, const char*), ret 4
    A_FILEBLOCK_CTOR = ::game::exe::fn::other::BSP_FileBlock_Construct,          // thiscall(fb, str*, 1), ret 8
    A_LOADCFG_BUILD = ::game::exe::fn::other::BSP_LoadingScreen_BuildDefaultConfig,           // thiscall(cfg) -> eax
    A_LOADCFG_PUBLISH = ::game::exe::fn::loadingScreen::publishConfig,         // thiscall(cfg)
    A_LOADCFG_4D2A80 = ::game::exe::fn::script::BSP_Game_ClearPendingMissionName,          // thiscall(cfg)
    A_LOADING_BEGIN = ::game::exe::fn::other::BSP_LoadingScreen_Begin,           // thiscall(0)
    A_FILEBLOCK_DTOR = ::game::exe::fn::other::BSP_FileBlock_Destroy,          // thiscall(fb)
    A_LOADING_PROGRESS = ::game::exe::fn::other::BSP_LoadingScreen_ReportProgress,        // (float), ret 4
    A_GAME_ON_INIT = ::game::exe::fn::app::BSP_Game_OnInit,            // thiscall(game)
    A_GAME_POLL_SESSION = ::game::exe::fn::network::BSP_Game_PollPlatformSessionEvents,       // thiscall(game)
    A_LOADING_END = ::game::exe::fn::other::BSP_LoadingScreen_End,             // ()
    A_OPTIONS_MENU_CTOR = ::game::exe::fn::hud::BSP_OptionsMenu_Construct, A_MAIN_MENU_CTOR = ::game::exe::fn::hud::BSP_MainMenu_Construct, A_MULTI_MENU_CTOR = ::game::exe::fn::hud::BSP_MultiMenu_Construct,   // thiscall(m) -> eax
    A_LUA_RUN_STRING = ::game::exe::fn::script::BSP_LuaMachine_RunString,          // thiscall(lm, const char*, 0, 0, 2), ret 10h
    A_MAINMENU_START_MUSIC = ::game::exe::fn::mainMenu::startTitleMusic,    // thiscall(x)
    A_GAME_ACCEPT_INVITE = ::game::exe::fn::other::BSP_Game_AcceptPendingInvite,      // () -> al
    A_GAME_RAISE_MP_MENU = ::game::exe::fn::hud::BSP_Game_RaiseMultiplayerMenu,      // thiscall(game)
    A_TREE_FIND_4C8B80 = ::game::exe::fn::shared::fn_4C8B80,        // thiscall(tree, it* out, key*), ret 8 -> eax = it*
    A_SAVE_MIDWAY_PREEXISTED = ::game::exe::fn::other::BSP_LegacySave_MidwayFolderPreexisted,  // thiscall(save) -> al
    A_AWARD_ACHIEVEMENT_ID = ::game::exe::fn::other::BSP_AwardRegistry_GetAchievementId,    // thiscall(reg, str*), ret 4 -> eax
    A_XENON_LIVE_ENABLED = ::game::exe::fn::other::BSP_XenonSystemManager_IsLiveEnabledAccount,      // thiscall(x) -> al
    A_XENON_SIGNED_IN = ::game::exe::fn::other::BSP_XenonSystemManager_IsSignedIntoLive,         // thiscall(x) -> al
    A_ONLINE_GRANT_AWARD = ::game::exe::fn::network::BSP_OnlineAwards_GrantIfSessionActive,      // thiscall(x, id), ret 4
    A_AWARD_RECORD_AT_LEAST = ::game::exe::fn::other::BSP_AwardTracker_RecordAtLeast,   // thiscall(t, str*, 1), ret 8
    A_SESSION_SET_MODE = ::game::exe::fn::menu::setSession,        // thiscall(sess, 0), ret 4
};
template <class E> inline void game_enter_frontend_shell_4e4000(E& e, u32 g) {
    const u32 mk = e.local_mark();
    const u32 s60 = e.local(8), fb = e.local(0x20), cfg = e.local(0x20), s54 = e.local(8), s4c = e.local(8);
    e.w32(s60, 0);
    e.w32(e.r32(A_G_F8D394) + 0x18, 0x20000000);
    {
        const u32 x = e.r32(A_G_F8D394);
        call_v(e, vfn(e, x, 0x70), x, {::game::exe::var::text::Textures_before_mainmenu});
    }
    call_v(e, A_FMOD_MEM_STATS, e.r32(A_G_F8BBD8), {::game::exe::var::text::Sounds_before_mainmenu});
    {
        const u32 m = call_i(e, A_GFX_MGR_SINGLETON, 0, {});
        call_v(e, A_GFX_MGR_86B0B0, m, {::game::exe::var::text::Effects_before_mainmenu});
    }
    {
        const u32 x = e.r32(A_G_E198C8);
        if (x != 0) {
            call_v(e, vfn(e, x, 0), x, {1u});
            e.w32(A_G_E198C8, 0);
        }
    }
    const u8 ret = e.r8(g + 0x719C);
    if (!(ret != 0 && e.r32(A_G_E198B8) != 0 && e.r32(A_G_E198AC) != 0)) {
        call_v(e, A_NSTR_ASSIGN, s60, {ret != 0 ? ::game::exe::var::text::GILoading_SLM_LOAD_FRONTEND_RETURN : ::game::exe::var::text::GILoading_SLM_LOAD_FRONTEND});
        call_v(e, A_FILEBLOCK_CTOR, fb, {s60, 1u});
        nstr_free(e, s60);
        const u32 r = call_i(e, A_LOADCFG_BUILD, cfg, {});
        call_v(e, A_LOADCFG_PUBLISH, r, {});
        call_v(e, A_LOADCFG_4D2A80, cfg, {});
        call_v(e, A_LOADING_BEGIN, 0, {});
        call_v(e, A_FILEBLOCK_DTOR, fb, {});
    }
    call_v(e, A_LOADING_PROGRESS, 0, {bitsf(0.1f)});
    call_v(e, A_GAME_ON_INIT, e.r32(A_G_GAME), {});
    call_v(e, A_GAME_POLL_SESSION, g, {});
    if (e.r32(g + 0x5D4) != 3) {
        call_v(e, A_LOADING_END, 0, {});
        e.local_release(mk);
        return;
    }
    auto make = [&](u32 gl, u32 size, u32 ctor) {
        if (e.r32(gl) != 0) return;
        u32 p = call_i(e, A_OP_NEW_BF681B, 0, {size});
        if (p != 0) p = call_i(e, ctor, p, {});
        e.w32(gl, p);
        call_v(e, vfn(e, p, 4), p, {});
    };
    make(A_G_E198B8, 0x4C, A_OPTIONS_MENU_CTOR);
    make(A_G_E198AC, 0x78, A_MAIN_MENU_CTOR);
    make(A_G_E198B4, 0x68, A_MULTI_MENU_CTOR);
    {
        const u32 lm = e.r32(e.r32(g + 0x1A08) + 4);
        if (lm != 0) call_v(e, A_LUA_RUN_STRING, lm, {::game::exe::var::text::collectgarbage_collect, 0u, 0u, 2u});
    }
    {
        const u32 mm = e.r32(A_G_E198AC);
        if (e.r32(mm + 4) != 4) call_v(e, A_FRONTEND_PUSH_REQUEST, mm, {1u, 0u});
    }
    {
        const u32 mm = e.r32(A_G_E198AC);
        call_v(e, vfn(e, mm, 8), mm, {});
    }
    call_v(e, A_MAINMENU_START_MUSIC, e.r32(e.r32(A_G_E198AC) + 0x58), {});
    e.w32(g + 0x5D4, 5);
    if ((call_i(e, A_GAME_ACCEPT_INVITE, 0, {}) & 0xFF) != 0) call_v(e, A_GAME_RAISE_MP_MENU, g, {});
    call_v(e, A_NSTR_ASSIGN, s54, {::game::exe::var::text::GA_HM});
    bool bl;
    {
        const u32 G = e.r32(A_G_GAME);
        const u32 endn = e.r32(G + 0x6F4);
        const u32 tree = G + 0x6F0;
        const u32 it = call_i(e, A_TREE_FIND_4C8B80, tree, {s4c, s54});
        const u32 c = e.r32(it);
        if (c == 0 || c != tree) call_v(e, A_INVALID_PARAM, 0, {});
        bl = e.r32(it + 4) == endn &&
             (call_i(e, A_SAVE_MIDWAY_PREEXISTED, e.r32(e.r32(A_G_GAME) + 0x21A0), {}) & 0xFF) != 0;
    }
    nstr_free(e, s54);
    if (bl) {
        call_v(e, A_NSTR_ASSIGN, s54, {::game::exe::var::text::GA_HM});
        const u32 id = call_i(e, A_AWARD_ACHIEVEMENT_ID, e.r32(A_G_E19900), {s54});
        nstr_free(e, s54);
        if (id - 1u <= 0x62u && (call_i(e, A_XENON_LIVE_ENABLED, e.r32(A_G_F8ABE8), {}) & 0xFF) != 0 &&
            (call_i(e, A_XENON_SIGNED_IN, e.r32(A_G_F8ABE8), {}) & 0xFF) != 0) {
            call_v(e, A_ONLINE_GRANT_AWARD, e.r32(A_G_F8ABE8), {id});
            call_v(e, A_NSTR_ASSIGN, s4c, {::game::exe::var::text::GA_HM});
            call_v(e, A_AWARD_RECORD_AT_LEAST, e.r32(A_G_GAME) + 0x650, {s4c, 1u});
            call_v(e, A_NSTR_DESTROY, s4c, {});
        }
    }
    call_v(e, A_LOADING_END, 0, {});
    const u32 ss = g + 0x1EF0;
    if (e.r8(ss + 0x27D) != 0) call_v(e, A_SESSION_SET_MODE, ss, {0u});
    e.w8(ss + 0x27D, 0);
    e.local_release(mk);
}

// ================================================================== 0x4423A0 BSP_DeviceClassRegistry_ClearLuaClassTables (fn 184)
// () (ecx khong dung), ret 0. Duyet bang Lua toan cuc "DeviceClass": muc co "Got" khong phai bool -> push_back khoa
// (GetInteger) vao vector tam; roi chay "DeviceClass[%d]=nil" cho tung khoa; free vector.
enum : u32 {
    A_LUA_GET_GLOBALS = ::game::exe::fn::lua::globals,    // thiscall(owner, LuaObject* out), ret 4 -> eax
    A_LUA_GET_BY_NAME = ::game::exe::fn::lua::byName,    // thiscall(obj, out*, name), ret 8 -> eax
    A_LUA_DESTRUCT = ::game::exe::fn::lua::end,       // thiscall(obj)
    A_LUA_CONSTRUCT = ::game::exe::fn::luaObject::construct,      // thiscall(obj)
    A_LUA_ITER_FIRST = ::game::exe::fn::mission::firstPair,     // thiscall(tbl, key*, val*), ret 8
    A_LUA_ITER_NEXT = ::game::exe::fn::mission::nextPair,      // thiscall(tbl, key*, val*), ret 8
    A_LUA_IS_UNBOUND = ::game::exe::fn::mission::pairsOver,     // thiscall(tbl, key*), ret 4 -> al
    A_LUA_IS_BOOLEAN = ::game::exe::fn::luaObject::isBoolean,     // thiscall(obj) -> al
    A_LUA_GET_INTEGER = ::game::exe::fn::scriptArgs::toInteger,    // thiscall(obj) -> eax
    A_VEC_U32_PUSH_BACK = ::game::exe::fn::other::fn_442190,  // thiscall(vec, u32*), ret 4
    A_STR_FORMAT = ::game::exe::fn::other::BSP_String_FormatBuffer2A,         // cdecl(buf, fmt, ...)
    A_CRT_FREE = ::game::exe::fn::ship::deleteSlot,           // cdecl(p)
};
template <class E> inline void devclass_clear_lua_tables_4423a0(E& e) {
    const u32 mk = e.local_mark();
    const u32 vec = e.local(16), l60 = e.local(0x14), l88 = e.local(0x14), l9c = e.local(0x14), l74 = e.local(0x14);
    const u32 l4c = e.local(0x14), la0 = e.local(4), buf = e.local(0x80);
    e.w32(vec + 4, 0);
    e.w32(vec + 8, 0);
    e.w32(vec + 0xC, 0);
    const u32 gl = call_i(e, A_LUA_GET_GLOBALS, e.r32(A_G_GAME) + 0x1A0C, {l60});
    call_i(e, A_LUA_GET_BY_NAME, gl, {l88, ::game::exe::var::text::DeviceClass});
    call_v(e, A_LUA_DESTRUCT, l60, {});
    call_v(e, A_LUA_CONSTRUCT, l9c, {});
    call_v(e, A_LUA_CONSTRUCT, l74, {});
    call_v(e, A_LUA_ITER_FIRST, l88, {l9c, l74});
    if ((call_i(e, A_LUA_IS_UNBOUND, l88, {l9c}) & 0xFF) == 0) {
        do {
            const u32 r = call_i(e, A_LUA_GET_BY_NAME, l74, {l4c, ::game::exe::var::text::Got});
            const bool nb = (call_i(e, A_LUA_IS_BOOLEAN, r, {}) & 0xFF) == 0;
            call_v(e, A_LUA_DESTRUCT, l4c, {});
            if (nb) {
                e.w32(la0, call_i(e, A_LUA_GET_INTEGER, l9c, {}));
                call_v(e, A_VEC_U32_PUSH_BACK, vec, {la0});
            }
            call_v(e, A_LUA_ITER_NEXT, l88, {l9c, l74});
        } while ((call_i(e, A_LUA_IS_UNBOUND, l88, {l9c}) & 0xFF) == 0);
    }
    auto size = [&]() -> u32 {   // 0x415450
        const u32 f = e.r32(vec + 4);
        return f == 0 ? 0u : (u32)((i32)(e.r32(vec + 8) - f) >> 2);
    };
    for (u32 i = 0; i < size(); ++i) {
        const u32 f = e.r32(vec + 4);
        if (f == 0 || !(i < (u32)((i32)(e.r32(vec + 8) - f) >> 2))) call_v(e, A_INVALID_PARAM, 0, {});
        const u32 id = e.r32(e.r32(vec + 4) + 4 * i);
        call_v(e, A_STR_FORMAT, 0, {buf, ::game::exe::var::text::DeviceClass_d_nil, id});
        const u32 lm = e.r32(e.r32(e.r32(A_G_GAME) + 0x1A08) + 4);
        call_v(e, A_LUA_RUN_STRING, lm, {buf, 0u, 0u, 2u});
    }
    call_v(e, A_LUA_DESTRUCT, l74, {});
    call_v(e, A_LUA_DESTRUCT, l9c, {});
    call_v(e, A_LUA_DESTRUCT, l88, {});
    if (e.r32(vec + 4) != 0) call_v(e, A_CRT_FREE, 0, {e.r32(vec + 4)});
    e.local_release(mk);
}

// ------------------------------------------------------------------ dispatch harness
template <class E>
inline int weapon_call_more5(int fn, E& e, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto U = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(U(i)); };
    (void)F;
    (void)st0;
    switch (fn) {
    case 174: bomber_view_ensure_camera_5198f0(e, self); return 0;
    case 175: hud_support_sync_weapon_cursor_65efa0(e, self); return 0;
    case 176: hud_wg_update_5484f0(e, self); return 0;
    case 177: hud_wg_layout_546a20(e, self); return 0;
    case 178: *eax = hud_payload_icon_frame_653200(e, U(0)); return 0;
    case 179: award_update_weapon_hints_6926f0(e, self); return 0;
    case 180: torpedo_view_cam_step_430020(e, self, F(0)); return 0;
    case 181: bomb_view_cam_step_430da0(e, self, F(0)); return 0;
    case 182: bomb_view_cam_update_velocity_430970(e, self, U(0)); return 0;
    case 183: game_enter_frontend_shell_4e4000(e, self); return 0;
    case 184: devclass_clear_lua_tables_4423a0(e); return 0;
    default: return 1;
    }
}

}}  // namespace weapon::w5a
