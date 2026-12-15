// scd_port4_main.h - scene_data LUOT 4 (port_scene_data_1211, claude3, 11/12/2026). CHUA THU trong game.
// 4A4B70 PathRuntime_Construct, 4E6C00 Map_ReadExtentPropertiesAndApply. Same rules as scd_port3.h.
#pragma once

namespace scd {

// ================================================================== 004A4B70 BSP_PathRuntime_Construct (ret 8, returns this)
// (parent a0, TrafficRecord a1). SEH frame not rebuilt. The exe uses its own argument slots a0/a1 as scratch (class
// pointer handed by address to 499210/499190, floats for the max compare) -> locals here.
// Iterators {container, node} live in a local passed to the exe list/vector "++it" (47D090 / 443880).
template <class E, class R>
u32 path_runtime_construct_body(E& e, u32 s, u32 a0, u32 a1) {
    const u32 IT = e.local(8), STR = e.local(8), SLOT = e.local(4);
    call_v(e, 0x496920, s, {a0});                                     // ListChildNode_Construct
    call_v(e, 0x49FA70, s + 0x20, {a1});                              // TrafficRecord_Copy
    e.w32(s, 0xCE68D4);
    e.w32(s + 0x70, call_i(e, 0x485320, s + 0x6C, {}));               // list head alloc
    e.w32(s + 0x74, 0);
    e.w32(s + 0x7C, call_i(e, 0x4870F0, s + 0x78, {}));
    e.w32(s + 0x80, 0);
    call_v(e, 0x49F9B0, s + 0x8C, {});                                // TrafficRecord_Construct
    static const u16 kZero[15] = {0xE4, 0xE8, 0xEC, 0xF4, 0xF8, 0xFC, 0x104, 0x108, 0x10C,
                                  0x114, 0x118, 0x11C, 0x124, 0x128, 0x12C};
    for (u32 k = 0; k < 15; ++k) e.w32(s + kZero[k], 0);

    const u32 ent = e.r32(path_get_entity_7aca30(e, e.r32(s + 0x20)) + 0x3C);
    e.w32(s + 0x84, 0);
    e.w32(s + 0x88, 0);
    u32 d8 = 0;
    if (ent != 0 && (u8)call_i(e, vfn(e, ent, 0x5C), ent, {0x44}) != 0) d8 = ent;
    e.w32(s + 0xD8, d8);

    // first entry of the list +54h decides soldier (enum CE6710 has a name) / vehicle
    {
        const u32 h = e.r32(s + 0x58), f = e.r32(h);
        if (f == h) invalid_param(e);
        const u32 tab = e.r32(0xE1867C);
        const u32 v = e.r32(f + 0xC);
        const u32 decl = call_i(e, 0x48E960, tab, {0xCE6710});         // EnumTable_ReadWord
        const u32 nm = call_i(e, 0x8F0D80, decl, {v});                 // SceneEnumDecl_FindNameByValue
        e.w32(s + 0x130, 0x3F800000u);
        e.w8(s + 0xDC, nm == 0 ? 1 : 0);
        e.w32(s + 0x134, 0x40000000u);
    }

    // loop 1: list +54h -> class weights (+E0h vehicle visual / +F0h soldier class), weights +100h
    e.w32(IT, s + 0x54);
    e.w32(IT + 4, e.r32(e.r32(s + 0x58)));
    for (;;) {
        const u32 c = e.r32(IT), n = e.r32(IT + 4);
        const u32 head = e.r32(s + 0x58);
        if (c == 0 || c != s + 0x54) invalid_param(e);
        if (n == head) break;
        if (e.r8(s + 0xDC) != 0) {
            if (c == 0) invalid_param(e);
            if (n == e.r32(c + 4)) invalid_param(e);
            const u32 tab = e.r32(0xE1867C);
            const u32 v = e.r32(n + 0xC);
            const u32 decl = call_i(e, 0x48E960, tab, {0xCE6700});
            const u32 nm = call_i(e, 0x8F0D80, decl, {v});
            e.w32(STR, 0);
            e.w32(STR + 4, 0);
            call_v(e, kStringResize, STR, {strlen_(e, nm), 1});
            if (e.r32(STR + 4) != 0) call_v(e, kMemcpy, 0, {e.r32(STR + 4), nm, e.r32(STR) + 1});
            e.w32(SLOT, call_i(e, 0x4B1400, STR, {}));                // SoldierClass_GetOrLoad
            call_v(e, 0x499210, s + 0xF0, {SLOT});
            if (e.r32(STR + 4) != 0) pool_release(e, e.r32(STR + 4), e.r32(STR));
        } else {
            if (c == 0) invalid_param(e);
            if (n == e.r32(c + 4)) invalid_param(e);
            const u32 vc = call_edx(e, 0x964790, e.r32(n + 0xC), 1, {}); // VehicleClass_GetOrCreate (DL = 1)
            e.w32(SLOT, call_i(e, 0x47B3C0, vc, {}));                 // VehicleVisualClass_GetOrCreate
            call_v(e, 0x499190, s + 0xE0, {SLOT});
            static const u16 kOff[3] = {0xA0, 0xA4, 0xAC};
            for (u32 k = 0; k < 3; ++k) {                             // fcomi + jbe: NaN / a <= b -> b
                const u32 a = x87copy(e.r32(vc + kOff[k])), b = x87copy(e.r32(s + 0x134));
                e.w32(s + 0x134, fbits(a) > fbits(b) ? a : b);
            }
        }
        const u32 c2 = e.r32(IT);
        if (n == e.r32(c2 + 4)) invalid_param(e);
        call_v(e, 0x45AFD0, s + 0x100, {n + 0x10});
        call_v(e, 0x47D090, IT, {});                                  // ++it
    }
    call_v(e, 0x4809F0, s + 0x100, {});                               // TrafficWeights_Normalize

    // loop 2: list +60h -> names (+110h), float weights (+120h vector, inline push_back)
    e.w32(IT, s + 0x60);
    e.w32(IT + 4, e.r32(e.r32(s + 0x64)));
    for (;;) {
        const u32 c = e.r32(IT), n = e.r32(IT + 4);
        const u32 head = e.r32(s + 0x64);
        if (c == 0 || c != s + 0x60) invalid_param(e);
        if (n == head) break;
        if (c == 0) invalid_param(e);
        if (n == e.r32(c + 4)) invalid_param(e);
        call_v(e, 0x450540, s + 0x110, {n + 0xC});                    // CheckedNativeStringVector_Append
        if (n == e.r32(c + 4)) invalid_param(e);
        const u32 p = n + 0x14;
        const u32 V = s + 0x120;
        const u32 b = e.r32(V + 4);
        const u32 sz = b ? (u32)((i32)(e.r32(V + 8) - b) >> 2) : 0u;
        if (b != 0 && sz < (u32)((i32)(e.r32(V + 0xC) - b) >> 2)) {
            const u32 end = e.r32(V + 8);
            e.w32(end, x87copy(e.r32(p)));
            e.w32(V + 8, end + 4);
        } else {
            const u32 end = e.r32(V + 8);
            if (b > end) invalid_param(e);
            call_v(e, 0x45A120, V, {STR, V, end, p});                // CheckedFloatVector_InsertOne(ret, it, &v)
        }
        call_v(e, 0x443880, IT, {});                                  // ++it
    }
    call_v(e, 0x4809F0, s + 0x120, {});

    const i32 cnt = (i32)e.r32(s + 0x34);
    if (cnt > 1) {
        R v = (R)(double)(cnt - 1);                                   // fild (exact)
        v = v * (R)e.rf(s + 0x3C);
        v = (R)(v * (R)0.5);                                          // fmul qword 0.5
        v = v + (R)e.rf(s + 0x134);
        e.wf(s + 0x134, st<R>(v));
    }
    const u32 w = e.r32(s + 0x134);                                   // movss: bit copy
    e.w32(s + 0x140, w);
    e.w32(s + 0x13C, w);
    e.w32(s + 0x138, w);
    if (e.r8(e.r32(s + 0x20) + 0x18) == 0) call_v(e, 0x7AF150, e.r32(s + 0x20), {});   // CameraPath_DeriveKnots
    e.w8(s + 0x144, (i32)e.r32(s + 0x28) < (i32)e.r32(s + 0x24) ? 1 : 0);
    const u32 len = e.r8(s + 0x2C) == 0 ? e.r32(e.r32(s + 0x20) + 0x1C) : e.r32(e.r32(s + 0x20) + 0x28);
    const i32 k30 = (i32)e.r32(s + 0x30);
    e.w32(s + 0x148, len);
    if (k30 > 0) {
        R q = (R)fbits(x87copy(len));
        if (sizeof(R) == sizeof(float)) q = (R)fidiv_rl((float)q, k30);
        else q = (R)fidiv_rl((double)q, k30);
        e.wf(s + 0x38, st<R>(q));
    }
    return s;
}

template <class E>
u32 path_runtime_construct_4a4b70(E& e, u32 s, u32 a0, u32 a1) {
    return pc_mode() == PC53 ? path_runtime_construct_body<E, double>(e, s, a0, a1)
                             : path_runtime_construct_body<E, float>(e, s, a0, a1);
}

// ================================================================== 004E6C00 BSP_Map_ReadExtentPropertiesAndApply (ret 0)
// this = property bag. Map size (2 props, int -> cvtsi2ss / float), sub-bag of 16 Vector3 props -> globals E189A0..E18A5C
// (movss bit copies), size -> E0826C/E08270, Game_ApplyMapBounds, 12 x World_SetBorderZoneSide.
template <class E>
void map_read_extent_4e6c00(E& e, u32 s) {
    auto num = [&](u32 name) -> u32 {
        const u32 p = call_i(e, 0x8F2260, s, {name});                 // ScenePropertyBag_Find
        if (e.r32(p + 4) == 0) return bitsf((float)(i32)e.r32(p + 0xC));
        return e.r32(p + 0xC);
    };
    const u32 x0 = num(0xCE8B30);
    const u32 x1 = num(0xCE8B24);
    const u32 sp = call_i(e, 0x8F2260, s, {0xCE8B10});
    if (sp == 0) return;
    const u32 sub = e.r32(sp + 0xC);
    if (sub == 0) return;
    static const u32 kNames[16] = {0xCE8AFC, 0xCE8AE8, 0xCE8AD4, 0xCE8AC0, 0xCE8AAC, 0xCE8A98, 0xCE8A84, 0xCE8A70,
                                   0xCE8A68, 0xCE8A60, 0xCE8A54, 0xCE8A48, 0xCE8A3C, 0xCE8A30, 0xCE8A20, 0xCE8A10};
    for (u32 k = 0; k < 16; ++k) {
        const u32 p = call_i(e, 0x8F2260, sub, {kNames[k]});
        const u32 v0 = e.r32(p + 0xC), v1 = e.r32(p + 0x10), v2 = e.r32(p + 0x14);
        e.w32(0xE189A0 + 12 * k, v0);
        e.w32(0xE189A4 + 12 * k, v1);
        e.w32(0xE189A8 + 12 * k, v2);
    }
    e.w32(0xE0826C, x0);
    e.w32(0xE08270, x1);
    call_v(e, 0x4D5BD0, e.r32(0xE188A8), {});                         // Game_ApplyMapBounds
    static const u8 kZ[12][3] = {{0, 0, 0}, {0, 1, 1}, {0, 2, 0}, {1, 0, 1}, {1, 1, 0}, {1, 2, 1},
                                 {2, 0, 0}, {2, 1, 1}, {2, 2, 0}, {3, 0, 1}, {3, 1, 0}, {3, 2, 1}};
    for (u32 k = 0; k < 12; ++k)
        call_v(e, 0x4C7150, e.r32(0xE188A8), {kZ[k][0], kZ[k][1], kZ[k][2]});   // World_SetBorderZoneSide
}

// ================================================================== 004C6520 BSP_SceneRecordHeader_Destruct (ret 0)
// 13 NativeString members {len, data} released in reverse member order (SEH state bytes only, no other work).
template <class E>
void record_header_destruct_4c6520(E& e, u32 s) {
    static const u16 kLen[13] = {0x280, 0x254, 0x24C, 0x244, 0x23C, 0x234, 0x218, 0x210, 0x208, 0x13C, 0x44, 0x24, 0x1C};
    for (u32 k = 0; k < 13; ++k) {
        const u32 d = e.r32(s + kLen[k] + 4);
        if (d) pool_release(e, d, e.r32(s + kLen[k]));
    }
}

// ================================================================== 00B82FD0 BSP_SceneRegistryVector_InsertRepeatedPair (ret 10h)
// vector<8-byte pair>::_Insert_n(a0 = iterator proxy (unused), a1 = where, a2 = count, a3 = &value). Value copied to a
// local first (like the exe). Grow: cap + cap/2 (0 on overflow), at least size + n; B81B90 fastcall(ECX = n, EDX = 0).
// Flag dwords for B821C0: exe pushes a stack dword with only the low byte cleared ([ebp-14h] garbage -> port 0, harness
// masks the byte; [ebp+0Ch] = a1 with low byte 0 -> pushed exactly). C++ try/catch of the exe not rebuilt; B82DD0 =
// _Xlen (throws, never returns).
template <class E>
void regvec_insert_n_b82fd0(E& e, u32 s, u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    const u32 VAL = e.local(8);
    e.w32(VAL, e.r32(a3));
    e.w32(VAL + 4, e.r32(a3 + 4));
    auto cnt = [&](u32 hi_off) -> u32 {
        const u32 b = e.r32(s + 4);
        return b ? (u32)((i32)(e.r32(s + hi_off) - b) >> 3) : 0u;
    };
    u32 cap = cnt(0xC);
    const u32 n = a2;
    if (n == 0) return;
    if (0x1FFFFFFFu - cnt(8) < n) call_v(e, 0xB82DD0, 0, {});        // _Xlen (throws)
    if (cap < cnt(8) + n) {
        const u32 half = cap >> 1;
        cap = (0x1FFFFFFFu - half < cap) ? 0u : cap + half;
        if (cap < cnt(8) + n) cap = cnt(8) + n;
        const u32 nb = e.call(0xB81B90, cap, nullptr, 0, RET_EAX, 0).eax;   // AllocateIteratorPairs(ECX = n, EDX = 0)
        u32 r;
        {
            const u32 args[4] = {nb, s, n, 0};
            r = e.call(0xB821C0, e.r32(s + 4), args, 4, RET_EAX, a1).eax;    // CopyIteratorPairs(first, where)
        }
        r = call_i(e, 0xB82B80, s, {r, n, VAL});                             // FillIteratorPairsEnd
        {
            const u32 args[4] = {r, s, n, a1 & 0xFFFFFF00u};
            e.call(0xB821C0, a1, args, 4, RET_EAX, e.r32(s + 8));            // CopyIteratorPairs(where, last)
        }
        const u32 old = e.r32(s + 4);
        const u32 used = n + (old ? (u32)((i32)(e.r32(s + 8) - old) >> 3) : 0u);
        if (old) call_v(e, kFree, 0, {old});
        e.w32(s + 0xC, nb + cap * 8);
        e.w32(s + 8, nb + used * 8);
        e.w32(s + 4, nb);
        return;
    }
    const u32 end = e.r32(s + 8), w = a1;
    const u32 nb8 = n * 8;
    if ((u32)((i32)(end - w) >> 3) < n) {
        call_v(e, 0xB82C90, s, {w, end, w + nb8});                           // CopyPairRange
        const u32 e2 = e.r32(s + 8);
        call_v(e, 0xB82B80, s, {e2, n - (u32)((i32)(e2 - w) >> 3), VAL});
        e.w32(s + 8, e.r32(s + 8) + nb8);
        call_v(e, 0xB824F0, 0, {w, e.r32(s + 8) - nb8, VAL});               // AssignPairRange (cdecl)
    } else {
        const u32 src = end - nb8;
        e.w32(s + 8, call_i(e, 0xB82C90, s, {src, end, end}));
        call_v(e, 0xB82A90, 0, {w, src, end});                               // MovePairsBackward (cdecl)
        call_v(e, 0xB824F0, 0, {w, w + nb8, VAL});
    }
}

}  // namespace scd
