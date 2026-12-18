// slod_more.h - the SEH-framed functions of the scene/LOD/visibility cluster (11/12/2026). CHUA THU trong game.
// The exe's fs:[0] frame only unwinds C++ exceptions (string / LuaObject destructors); nothing here throws, so the port
// keeps the calls and drops the frame. NativeString = {u32 len, u32 ptr} (8 bytes).
#pragma once
#include "slod_env.h"
#include "slod_gui.h"

namespace slod {

constexpr u32 kMemcpy = ::game::exe::fn::other::memcpy;               // CRT memcpy cdecl(dst, src, n)
constexpr u32 kOperatorNew = ::game::exe::fn::crt::newMemory;          // cdecl(size)
constexpr u32 kCrtFree = ::game::exe::fn::ship::deleteSlot;              // cdecl(p)
constexpr u32 kStrResize = ::game::exe::fn::other::BSP_NativeString_Resize;            // BSP_NativeString_Resize thiscall(str)(len, keep)
constexpr u32 kStrAssign = ::game::exe::fn::other::BSP_NativeString_Assign;            // BSP_NativeString_Assign thiscall(str)(const char*): constructs
constexpr u32 kStringPool = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton;           // BSP_SizedStoragePool_GetSingleton -> eax
constexpr u32 kPoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;           // thiscall(pool)(block, size, 1)
constexpr u32 kImpInterlockedDecrement2 = ::game::exe::var::imports::interlockedDecrement;

// NativeString destructor, inlined everywhere in the exe: if (ptr) pool->ReturnBlock(ptr, len + 1, 1)
template <class E>
void str_free(E& e, u32 len, u32 ptr) {
    if (!ptr) return;
    const u32 pool = call_i(e, kStringPool, 0, {});
    call_v(e, kPoolReturn, pool, {ptr, len + 1, 1});
}
// intrusive release: if (InterlockedDecrement(&p->refs) == 0) p->vt0()
template <class E>
void ref_release(E& e, u32 p) {
    if (call_i(e, e.r32(kImpInterlockedDecrement2), 0, {p + 4}) == 0) call_v(e, vfn(e, p, 0), p, {});
}

// ---------------------------------------------------------------- 00AB6120 BSP_GuiIcon_VisibilityChanged (icon)(a0)
// States = vector [icon+F4h, F8h) of 40h-byte records: +4 texture name (NativeString), +3Ch load when shown, +3Dh drop
// when hidden. [icon+ECh] (i16) = current state.
constexpr u32 kIconApplyTexture = ::game::exe::fn::render::BSP_GuiIcon_ApplyDelayedTexture;     // thiscall(icon)(NativeString by value, texture) ret 0Ch
constexpr u32 kIconDelayedLoads = ::game::exe::fn::guiIconDelayedLoads::getSingleton;     // -> eax singleton
constexpr u32 kIconDelayedRequest = ::game::exe::fn::hud::BSP_GuiIconDelayedLoads_Request;   // thiscall(loads)(NativeString by value, icon) ret 0Ch
constexpr u32 kIconPlaceholder = ::game::exe::fn::menu::GuiIconState_SetDelayedPlaceholder;      // BSP_GuiIconState_SetDelayedPlaceholder thiscall(state)
template <class E>
void gui_icon_visibility_changed_ab6120(E& e, u32 icon, u32 a0) {
    for (u32 i = 0, off = 0;; ++i, off += 0x40) {
        const u32 b = e.r32(icon + 0xF4);                                         // AB6142
        if (!b) return;
        if (i >= (u32)((i32)(e.r32(icon + 0xF8) - b) >> 6)) return;               // AB6165
        auto check = [&]() {                                                     // the checked-iterator test of each [i]
            const u32 v = e.r32(icon + 0xF4);
            if (!v || i >= (u32)((i32)(e.r32(icon + 0xF8) - v) >> 6)) invalid_param(e);
        };
        check();
        const u32 st = e.r32(icon + 0xF4) + off;
        if (e.r8(st + 0x3C) && (a0 & 0xFF)) {                                     // AB6189 / AB6194
            const u32 rd = e.r32(kRendererObj);                                   // AB619F
            check();
            const u32 tex = call_i(e, vfn(e, rd, 0x68), rd, {e.r32(icon + 0xF4) + off + 4, 0});   // AB61D4
            check();
            const u32 src = e.r32(icon + 0xF4) + off + 4;                         // AB620E / AB62A7
            const u32 mark = e.local_mark();
            const u32 s = e.local(8);                                             // by-value copy of the name
            e.w32(s, 0);
            e.w32(s + 4, 0);
            call_v(e, kStrResize, s, {e.r32(src), 1});                            // AB622F / AB62BF
            if (e.r32(src)) call_v(e, kMemcpy, 0, {e.r32(s + 4), e.r32(src + 4), e.r32(s)});   // AB6245 / AB62D4
            if (tex) {
                call_v(e, kIconApplyTexture, icon, {e.r32(s), e.r32(s + 4), tex});   // AB624F (callee frees the string)
                ref_release(e, tex);                                              // AB6258
            } else {
                const u32 q = call_i(e, kIconDelayedLoads, 0, {});                // AB62E0
                call_v(e, kIconDelayedRequest, q, {e.r32(s), e.r32(s + 4), icon});   // AB62EF
            }
            e.local_release(mark);
        } else {
            check();
            if (!e.r8(e.r32(icon + 0xF4) + off + 0x3D) || (a0 & 0xFF)) continue;  // AB6327 / AB6332
            check();
            call_v(e, kIconPlaceholder, e.r32(icon + 0xF4) + off, {});            // AB635F
            if (i == (u32)(i32)(int16_t)e.r16(icon + 0xEC)) call_v(e, vfn(e, icon, 0x80), icon, {i});   // AB6364..AB637E
        }
    }
}

// ---------------------------------------------------------------- 00ACDF10 BSP_GuiSound_SetVisible (w)(a0) ret 4
constexpr u32 kSoundManager = ::game::exe::var::mission::sounds;         // global
constexpr u32 kNormalName = ::game::exe::var::text::Normal;           // "Normal"
constexpr u32 kSoundFindType = ::game::exe::fn::sound::BSP_SoundManager_FindTypeByName;        // thiscall(mgr)(NativeString*) -> eax
constexpr u32 kSoundCreate = ::game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound;          // thiscall(mgr)(out ref*, sample, [w+F4h], type, 1) -> eax = out
constexpr u32 kSoundRefAssign = ::game::exe::fn::sound::BSP_VoiceSoundReference_Assign;       // thiscall(ref*)(ref*)
constexpr u32 kSoundRefAdopt = ::game::exe::fn::sound::BSP_SoundReference_Adopt;        // thiscall(ref*)(p)
template <class E>
void gui_sound_set_visible_acdf10(E& e, u32 w, u32 a0) {
    gui_set_visible_aa8530(e, w, a0);                                             // ACDF31
    if (a0 & 0xFF) {
        if (e.r32(w + 0xF0)) return;                                              // ACDF4A (already playing)
        const u32 mark = e.local_mark();
        const u32 name = e.local(8), ref = e.local(4);
        call_v(e, kStrAssign, name, {kNormalName});                               // ACDF64
        const u32 mgr = e.r32(kSoundManager);
        const u32 sample = e.r32(w + 0xEC);
        const u32 type = call_i(e, kSoundFindType, mgr, {name});                  // ACDF86
        const u32 r = call_i(e, kSoundCreate, mgr, {ref, sample, e.r32(w + 0xF4), type, 1});   // ACDF9B
        call_v(e, kSoundRefAssign, w + 0xF0, {r});                                // ACDFA8
        const u32 p = e.r32(ref);                                                 // ACDFAD
        if (p) ref_release(e, p);
        str_free(e, e.r32(name), e.r32(name + 4));                                // ACDFDC..ACDFFE
        e.local_release(mark);
    } else {
        const u32 p = e.r32(w + 0xF0);                                            // ACE016
        if (!p) return;
        call_v(e, vfn(e, p, 8), p, {0});                                          // ACE037 stop
        call_v(e, kSoundRefAdopt, w + 0xF0, {0});                                 // ACE03D
    }
}

// ---------------------------------------------------------------- 00B5B240 BSP_MshdLodPhase_ReadLua
// thiscall(reader)(LuaObject* t) ret 4 -> eax = new LodPhase {vt D621F0, +8 LodValue, +C version array {ptr, n, cap}}.
constexpr u32 kLuaGetByName = ::game::exe::fn::lua::byName;         // thiscall(t)(tmp*, name) -> eax = tmp
constexpr u32 kLuaIsNil = ::game::exe::fn::planes::luaIsNil;             // thiscall -> al
constexpr u32 kLuaDestruct = ::game::exe::fn::lua::end;          // thiscall
constexpr u32 kLuaGetNumber = ::game::exe::fn::scriptArgs::toNumber;         // thiscall -> ST0
constexpr u32 kLuaConstruct = ::game::exe::fn::luaObject::construct;         // thiscall
constexpr u32 kLuaIterFirst = ::game::exe::fn::mission::firstPair;         // thiscall(t)(key*, val*)
constexpr u32 kLuaIterNext = ::game::exe::fn::mission::nextPair;          // thiscall(t)(key*, val*)
constexpr u32 kLuaIsUnbound = ::game::exe::fn::mission::pairsOver;         // thiscall(t)(val*) -> al
constexpr u32 kLuaIsInteger = ::game::exe::fn::mission::isWhole;         // thiscall(key) -> al
constexpr u32 kMshdVersionRead = ::game::exe::fn::script::BSP_MshdVersion_ReadLua;      // thiscall(reader)(val*) -> eax
constexpr u32 kVersionReserve = ::game::exe::fn::other::BSP_MshdVersionPointers_Reserve;       // thiscall(array)(cap)
constexpr u32 kLodValueName = ::game::exe::var::text::LodValue;         // "LodValue"
constexpr u32 kLodPhaseVt = ::game::exe::var::rdata::rdata_D621F0;
template <class E>
u32 mshd_lodphase_read_b5b240(E& e, u32 rd, u32 t) {
    const u32 p = call_i(e, kOperatorNew, 0, {0x1C});                             // B5B262
    if (p) {
        e.w32(p, kLodPhaseVt);
        e.w32(p + 0xC, 0);
        e.w32(p + 0x10, 0);
        e.w32(p + 0x14, 0);
    }
    const u32 mark = e.local_mark();
    const u32 tmp = e.local(0x14), key = e.local(0x14), val = e.local(0x14);
    u32 r = call_i(e, kLuaGetByName, t, {tmp, kLodValueName});                    // B5B295
    const bool nil = (call_i(e, kLuaIsNil, r, {}) & 0xFF) != 0;
    call_v(e, kLuaDestruct, tmp, {});                                             // B5B2B2
    if (nil) {
        e.w32(p + 8, 0);                                                          // B5B2BE
    } else {
        r = call_i(e, kLuaGetByName, t, {tmp, kLodValueName});                    // B5B2D1 (second temporary at +50h)
        e.w32(p + 8, x87copy(bitsf((float)call_d(e, kLuaGetNumber, r, {}))));     // B5B2E0..B5B2F1
        call_v(e, kLuaDestruct, tmp, {});
    }
    call_v(e, kLuaConstruct, key, {});                                            // B5B301 (+28h)
    call_v(e, kLuaConstruct, val, {});                                            // B5B312 (+14h)
    call_v(e, kLuaIterFirst, t, {key, val});                                      // B5B328
    while (!(call_i(e, kLuaIsUnbound, t, {val}) & 0xFF)) {                        // B5B334 / B5B3A9
        if (call_i(e, kLuaIsInteger, key, {}) & 0xFF) {                           // B5B344
            const u32 v = call_i(e, kMshdVersionRead, rd, {val});                 // B5B356
            e.w32(v + 0x74, p);
            const u32 arr = p + 0xC;
            const u32 cap = e.r32(arr + 8);
            if (e.r32(arr + 4) == cap) call_v(e, kVersionReserve, arr, {(i32)(cap + cap) > 1 ? cap + cap : 1u});   // B5B37A
            const u32 slot = e.r32(arr) + e.r32(arr + 4) * 4u;
            if (slot) e.w32(slot, v);                                             // B5B38B
            e.w32(arr + 4, e.r32(arr + 4) + 1);
        }
        call_v(e, kLuaIterNext, t, {key, val});                                   // B5B39D
    }
    call_v(e, kLuaDestruct, val, {});                                             // B5B3BE
    call_v(e, kLuaDestruct, key, {});                                             // B5B3CB
    e.local_release(mark);
    return p;
}

// ---------------------------------------------------------------- Lua bindings 008A13D0 / 0088E1B0 (ecx = lua_State*)
constexpr u32 kLuaOwnerBorrow = ::game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed;       // BSP_LuaStateOwner_ConstructBorrowed thiscall(owner)(L)
constexpr u32 kLuaOpenFrame = ::game::exe::fn::script::BSP_LuaObject_OpenCallFrame;         // thiscall(owner)(frame*)
constexpr u32 kLuaArgumentAt = ::game::exe::fn::scriptArgs::argument;        // thiscall(frame)(tmp*, index) -> eax = tmp
constexpr u32 kLuaGetBoolean = ::game::exe::fn::mission::yesNo;        // thiscall -> al
constexpr u32 kLuaGetPtrField = ::game::exe::fn::script::BSP_LuaTable_GetPtrField;       // thiscall -> eax (entity)
constexpr u32 kLuaResultCount = ::game::exe::fn::script::BSP_LuaObject_ResultCount;       // thiscall(frame) -> eax
constexpr u32 kLuaOwnerClose = ::game::exe::fn::mission::endScripts;        // thiscall(owner)
constexpr u32 kPlaneSetElevator = ::game::exe::fn::plane::setElevatorAttachment;     // BSP_Plane_SetElevatorAttachment thiscall(unit)(u32 bool)
constexpr u32 kObjectHandleFromLua = ::game::exe::fn::script::BSP_ObjectHandle_FromLuaTable;  // thiscall(tmp) -> eax
constexpr u32 kUnitGetParts = ::game::exe::fn::unitInstance::getPartsObject;         // thiscall(unit) -> eax
constexpr u32 kPartsDetachAll = ::game::exe::fn::hullBody::detachAllParts;       // thiscall(parts)
constexpr u32 kLuaOwnerSize = 0x4C8;            // frame layout: [esp+40h] .. SEH record [esp+508h]
// The binding prologue (a debug name string built and dropped, plus a "luakod" function-static): s = NativeString local.
template <class E>
void lua_binding_prologue(E& e, u32 s, u32 lit, u32 len, u32 flag, u32 var) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    call_v(e, kStrResize, s, {len, 1});
    const u32 p = e.r32(s + 4);
    if (p) {
        const u32 n = e.r32(s) + 1;
        call_v(e, kMemcpy, 0, {p, lit, n});
        str_free(e, n - 1, p);
    }
    if (!(e.r8(flag) & 1)) {                                                      // 8A1436 / 88E219
        e.w32(flag, e.r32(flag) | 1u);
        call_v(e, kStrAssign, s, {::game::exe::var::text::luakod});                                     // "luakod"
        const u32 q = e.r32(s + 4);
        e.w32(var, 0);
        str_free(e, e.r32(s), q);
    }
}
template <class E>
u32 lua_set_visibility_8a13d0(E& e, u32 L) {
    const u32 mark = e.local_mark();
    const u32 s = e.local(8), frame = e.local(0x14), tmp = e.local(0x14), owner = e.local(kLuaOwnerSize);
    lua_binding_prologue(e, s, ::game::exe::var::text::luaMW_SetVisibility_failed, 0x1B, ::game::exe::var::data::data_F87ECC, ::game::exe::var::data::data_F87EC8);
    call_v(e, kLuaOwnerBorrow, owner, {L});                                       // 8A1490
    call_v(e, kLuaOpenFrame, owner, {frame});                                     // 8A14A9
    u32 r = call_i(e, kLuaArgumentAt, frame, {tmp, 1});
    e.w8(s, (u8)call_i(e, kLuaGetBoolean, r, {}));                                // 8A14DA: low byte over the string length
    call_v(e, kLuaDestruct, tmp, {});
    r = call_i(e, kLuaArgumentAt, frame, {tmp, 0});
    const u32 u = call_i(e, kLuaGetPtrField, r, {});                              // 8A1503
    call_v(e, kLuaDestruct, tmp, {});
    const u32 vis = e.r32(s);
    if (call_i(e, vfn(e, u, 0x5C), u, {0x18}) & 0xFF) {                           // 8A1523: a squadron: every plane
        for (u32 i = 0; (i32)i < (i32)e.r32(u + 0x3CC); ++i)
            call_v(e, kPlaneSetElevator, i <= 4 ? e.r32(u + 0x3D0 + 4 * i) : 0u, {vis});   // 8A154D
    } else if (call_i(e, vfn(e, u, 0x5C), u, {5}) & 0xFF) {                       // 8A156B
        call_v(e, kPlaneSetElevator, u, {vis});
    }
    const u32 n = call_i(e, kLuaResultCount, frame, {});                          // 8A1581
    call_v(e, kLuaDestruct, frame, {});
    call_v(e, kLuaOwnerClose, owner, {});                                         // 8A15A8
    e.local_release(mark);
    return n;
}
template <class E>
u32 lua_explode_to_parts_88e1b0(E& e, u32 L) {
    const u32 mark = e.local_mark();
    const u32 s = e.local(8), frame = e.local(0x14), tmp = e.local(0x14), owner = e.local(kLuaOwnerSize);
    lua_binding_prologue(e, s, ::game::exe::var::text::luaMW_ExplodeToParts_failed, 0x1C, ::game::exe::var::data::data_F879C4, ::game::exe::var::data::data_F879C0);
    call_v(e, kLuaOwnerBorrow, owner, {L});                                       // 88E26F
    call_v(e, kLuaOpenFrame, owner, {frame});                                     // 88E288
    const u32 r = call_i(e, kLuaArgumentAt, frame, {tmp, 0});                     // 88E2A0
    const u32 u = call_i(e, kObjectHandleFromLua, r, {});                         // 88E2AF
    call_v(e, kLuaDestruct, tmp, {});
    const u32 parts = call_i(e, kUnitGetParts, u, {});                            // 88E2C8
    call_v(e, kPartsDetachAll, parts, {});                                        // 88E2CF
    const u32 n = call_i(e, kLuaResultCount, frame, {});                          // 88E2D8
    call_v(e, kLuaDestruct, frame, {});
    call_v(e, kLuaOwnerClose, owner, {});                                         // 88E2FB
    e.local_release(mark);
    return n;
}

// ---------------------------------------------------------------- 004D9830 BSP_Game_SetGuiLayersVisible (game)(a0) ret 4
// [game+61Eh] = a0. Hide (a0 = 0): every root node of every GUI layer's scene except "_Console" / "_Fps" gets visibility
// 0, its old value saved in the map at [game+628h]. Show: the saved values go back and the map is cleared.
constexpr u32 kMapNext = ::game::exe::fn::other::fn_4BE010;              // std::map<Node*, float> iterator ++ thiscall({map, node}*)
constexpr u32 kMapDestroySubtree = ::game::exe::fn::other::STL_GameTree_DestroySubtree_N18_004C1910;    // thiscall(map)(node)
constexpr u32 kMapIndex = ::game::exe::fn::menu::function_4D69D0;             // operator[] thiscall(map)(Node**) -> eax = float*
constexpr u32 kLayerNext = ::game::exe::fn::guiCameraStoreTree::incrementIterator;            // GUI layer map iterator ++ thiscall({map, node}*)
constexpr u32 kStrConsole = ::game::exe::var::text::Console_CE7AA0, kStrFps = ::game::exe::var::text::Fps;
template <class E>
void game_set_gui_layers_visible_4d9830(E& e, u32 game, u32 a0) {
    e.w8(game + 0x61E, (u8)a0);                                                   // 4D985C
    const u32 mark = e.local_mark();
    const u32 iter = e.local(8);
    if (a0 & 0xFF) {
        const u32 map = game + 0x628;
        u32 it = e.r32(e.r32(map + 4)), im = map;                                 // 4D9868
        e.w32(iter + 4, it);
        e.w32(iter, im);
        for (;;) {                                                                // 4D9880
            const u32 head = e.r32(map + 4);
            if (!im || im != map) invalid_param(e);
            if (it == head) break;
            if (!im) invalid_param(e);
            if (it == e.r32(im + 4)) invalid_param(e);
            node_set_visibility_b6da70(e, e.r32(it + 0xC), x87copy(e.r32(it + 0x10)), 0);   // 4D98BD
            call_v(e, kMapNext, iter, {});                                        // 4D98C6
            it = e.r32(iter + 4);
            im = e.r32(iter);
        }
        u32 n = e.r32(e.r32(map + 4) + 4);                                        // 4D98D5 map.clear()
        while (!e.r8(n + 0x15)) {
            const u32 cur = n;
            call_v(e, kMapDestroySubtree, map, {e.r32(cur + 8)});                 // 4D98E9
            n = e.r32(cur);
            call_v(e, kCrtFree, 0, {cur});                                        // 4D98F1
        }
        u32 h = e.r32(map + 4);
        e.w32(h + 4, h);                                                          // 4D9904
        h = e.r32(map + 4);
        e.w32(map + 8, 0);
        e.w32(h, h);
        h = e.r32(map + 4);
        e.w32(h + 8, h);
        e.local_release(mark);
        return;
    }
    const u32 m0 = call_i(e, kGuiManagerGet, 0, {});                              // 4D992E
    u32 it = e.r32(e.r32(m0 + 0xC)), im = m0 + 8;
    e.w32(iter + 4, it);
    e.w32(iter, im);
    const u32 keyp = e.local(4), str = e.local(8);
    // name compare as the exe inlines it: true = equal (stricmp) to the literal of length `len`
    auto name_is = [&](u32 node, u32 lit, u32 len) -> bool {
        e.w32(str, 0);
        e.w32(str + 4, 0);
        call_v(e, kStrResize, str, {len, 1});
        const u32 l = e.r32(str), p = e.r32(str + 4);
        if (p) call_v(e, kMemcpy, 0, {p, lit, l + 1});
        const u32 hdr = call_i(e, kNodeGetNameHeader, node, {});
        bool eq;
        if (e.r32(hdr) == 0) eq = l == 0;                                         // 4D99D3 neg / sbb
        else if (l == 0) eq = false;                                              // 4D99DF
        else eq = call_i(e, kStricmp, 0, {e.r32(hdr + 4), p}) == 0;               // 4D99E8
        return eq;
    };
    for (;;) {                                                                    // 4D9945
        const u32 mgr = call_i(e, kGuiManagerGet, 0, {});
        const u32 head = e.r32(mgr + 0xC);
        if (!im || im != mgr + 8) invalid_param(e);
        if (it == head) break;
        if (!im) invalid_param(e);
        if (it == e.r32(im + 4)) invalid_param(e);
        u32 n = e.r32(e.r32(e.r32(it + 0x10) + 0x1C) + 0xC);                      // 4D9974
        for (; n; n = e.r32(n + 0x3C)) {
            bool hide = false;
            const bool console = name_is(n, kStrConsole, 8);                      // 4D9990
            const u32 l1 = e.r32(str), p1 = e.r32(str + 4);
            if (!console) {
                hide = !name_is(n, kStrFps, 4);                                   // 4D99F4
                str_free(e, e.r32(str), e.r32(str + 4));                          // 4D9A84 (inner string first)
            }
            str_free(e, l1, p1);                                                  // 4D9AA6
            if (hide) {
                e.w32(keyp, n);
                const u32 f = e.r32(n + 0xAC);                                    // 4D9AD5
                const u32 slot = call_i(e, kMapIndex, game + 0x628, {keyp});      // 4D9AEE
                e.w32(slot, f);                                                   // 4D9B02
                node_set_visibility_b6da70(e, n, 0u, 0);                          // 4D9B06
            }
        }
        call_v(e, kLayerNext, iter, {});                                          // 4D9B1E
        it = e.r32(iter + 4);
        im = e.r32(iter);
    }
    e.local_release(mark);
}

// ---------------------------------------------------------------- 00ADC930 BSP_TerrainVisibilityGroup_BuildFromSource
// thiscall(group)(source, dims*) ret 8. NOTE: no call, jump or pointer to it in the exe (dead code; tools/xref in
// REPORT.md). One 33x33 u16 block per 32x32 cell that has any sample > 0 (edge rows/columns read as 0; a sample <= 0.01
// also counts the 8 clamped neighbours). 64-bit rule: the source getters vt1C / vt20 (width / height) are read once
// instead of about 10000 times per block (pure getters, results unchanged).
constexpr u32 kGridU32Resize = ::game::exe::fn::menu::TerrainGridU32_Resize;        // thiscall(grid)(w, h)
constexpr u32 kGridU16Resize = ::game::exe::fn::ocean::BSP_TerrainGridU16_Resize;
constexpr u32 kTerrainTileFactory = ::game::exe::var::data::data_F8C218;   // global; vt4(group, col, row) -> tile
constexpr u32 kTerrainBlockCtor = ::game::exe::fn::ocean::BSP_TerrainBlock_ConstructBase;     // thiscall(block)(0x21, 0x21)
constexpr u32 kTerrainTileSetBlock = ::game::exe::fn::ocean::BSP_TerrainTile_SetBlock;
constexpr u32 kTerrainTileRefresh = ::game::exe::fn::ocean::BSP_TerrainTile_RefreshHeightRange;
template <class R, class E>
void terrain_visgroup_build_adc930_t(E& e, u32 g, u32 src, u32 dims) {
    const u32 mark = e.local_mark();
    const u32 lock = e.local(8);                                                  // D3DLOCKED_RECT {pitch, bits}
    e.w32(lock, 0);
    e.w32(lock + 4, 0);
    call_v(e, vfn(e, src, 0x2C), src, {lock, 0, 0});                              // ADC978
    const u32 W = e.r32(dims), H = e.r32(dims + 4);
    const u32 tw = call_i(e, vfn(e, src, 0x1C), src, {});                         // ADC998 width
    const u32 sx = W / tw;
    const u32 sy = H / call_i(e, vfn(e, src, 0x20), src, {});                     // ADC9AD height
    call_v(e, kGridU32Resize, g + 0x38, {W >> 5, H >> 5});                        // ADC9D5
    const u32 data = e.r32(lock + 4);
    const u32 baseb = e.r32(g + 0x6C);                                            // ADC9DE
    const float base = fbits(baseb), top = fbits(e.r32(g + 0x78));
    auto sample = [&](u32 x, u32 y) { return fbits(e.r32(data + 4u * (tw * (y / sy) + x / sx))); };
    const i32 xm = (i32)W - 1, ym = (i32)H - 1;
    for (u32 z = 0; z < H; z += 0x20) {
        const u32 row = (H >> 5) - (u32)((i32)z / 32) - 1u;                       // ADCA27..ADCA32
        for (u32 x = 0; x < W; x += 0x20) {
            const u32 col = (u32)((i32)x / 32);
            e.w32(e.r32(g + 0x40) + 4u * (e.r32(g + 0x38) * row + col), 0);       // ADCA5D
            bool found = false;
            for (u32 j = 0; j < 0x21 && !found; ++j) {
                for (u32 i = 0; i < 0x21 && !found; ++i) {
                    float s;
                    if ((H - 0x20 == z && j == 0x20) || (W - 0x20 == x && i == 0x20)) s = 0.0f;   // ADCA90..ADCAB7
                    else s = sample(x + i, z + j);
                    float m = 0.0f;
                    if (s <= 0.01f) {                                             // ADCAF8 comiss / jb
                        const i32 px = (i32)(x + i), py = (i32)(z + j);
                        auto lo = [](i32 v) { return v <= 0 ? 0u : (u32)v; };
                        auto hi = [](i32 v, i32 mx) { return (u32)(v < mx ? v : mx); };
                        const u32 X0 = lo(px - 1), X1 = hi(px, xm), X2 = hi(px + 1, xm);
                        const u32 Y0 = lo(py - 1), Y1 = hi(py, ym), Y2 = hi(py + 1, ym);
                        m = st<R>((R)sample(X0, Y0) + (R)0.0);                    // ADCB6A..ADCB80
                        m = st<R>((R)sample(X1, Y0) + (R)m);                      // ADCBC9
                        m = st<R>((R)sample(X2, Y0) + (R)m);                      // ADCC2E
                        m = st<R>((R)sample(X0, Y1) + (R)m);                      // ADCC8D
                        m = st<R>((R)sample(X2, Y1) + (R)m);                      // ADCCF6
                        m = st<R>((R)sample(X0, Y2) + (R)m);                      // ADCD4C
                        m = st<R>((R)sample(X1, Y2) + (R)m);                      // ADCDB3
                        m = st<R>((R)sample(X2, Y2) + (R)m);                      // ADCE20
                    }
                    found = s > 0.0f || m > 0.0f;                                 // ADCE3F / ADCE44
                }
            }
            if (!found) continue;
            const u32 fac = e.r32(kTerrainTileFactory);
            const u32 tile = call_i(e, vfn(e, fac, 4), fac, {g, col, row});       // ADCE91
            const u32 blk = call_i(e, kOperatorNew, 0, {0x44});                   // ADCE99
            if (blk) {
                call_v(e, kTerrainBlockCtor, blk, {0x21, 0x21});
                e.w32(blk, ::game::exe::var::rdata::rdata_D5D2DC);
                e.w32(blk + 0x38, 0);
                e.w32(blk + 0x3C, 0);
                e.w32(blk + 0x40, 0);
                call_v(e, kGridU16Resize, blk + 0x38, {0x21, 0x21});              // ADCEDD
                e.w32(blk, ::game::exe::var::rdata::rdata_D5D314);
                e.w32(blk + 0xC, 2);
            }
            const float d = st<R>((R)top - (R)base);                              // ADCEFD
            e.w32(blk + 0x2C, baseb);
            const float q = st<R>((R)65534.0 / (R)d);                             // ADCF22 fdivr qword
            e.wf(blk + 0x30, q);
            e.wf(blk + 0x34, st<R>((R)1.0f / (R)q));                              // ADCF3B
            call_v(e, kTerrainTileSetBlock, tile, {blk});                         // ADCF40
            ref_release(e, blk);                                                  // ADCF49
            const u32 set = vfn(e, blk, 0x1C);
            for (u32 j = 0; j < 0x21; ++j) {                                      // ADCF80: k = 20h .. 0
                const u32 k = 0x20 - j;
                for (u32 i = 0; i < 0x21; ++i) {
                    const bool edge = (H - 0x20 == z && k == 0) || (W - 0x20 == x && i == 0x20);
                    const float s = edge ? sample(i + x - 1, z + j - 1) : sample(i + x, z + j);   // ADCFCE / ADCFED
                    const float v = st<R>((R)s - (R)1000.0);                      // ADD065
                    call_v(e, set, blk, {x87copy(bitsf(v)), i, k});               // ADD08D
                }
            }
            call_v(e, kTerrainTileRefresh, tile, {});                             // ADD0C0
            e.w32(e.r32(g + 0x40) + 4u * (e.r32(g + 0x38) * row + col), tile);    // ADD0E2
        }
    }
    call_v(e, vfn(e, src, 0x30), src, {});                                        // ADD119 unlock
    e.local_release(mark);
}
template <class E>
void terrain_visgroup_build_adc930(E& e, u32 g, u32 src, u32 dims) {
    if (pc_mode() == PC53) terrain_visgroup_build_adc930_t<double>(e, g, src, dims);
    else terrain_visgroup_build_adc930_t<float>(e, g, src, dims);
}

}  // namespace slod
