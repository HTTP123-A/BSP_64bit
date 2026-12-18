// wgeo_l5_debris.h - world_geo luot 5, group DEBRIS (port_world_geo_1211, 11/12/2026). CHUA THU trong game.
// capstone listings: MOD\agents\claude3\port_world_geo_1211\asm\00487a70_*.asm, 004a5f30_*.asm.
// Same rules as l3/l4: rnd3() = one x87 rounding at the caller's precision, st() = FSTP dword. Helper names carry the
// debris_ prefix (all L5 headers share namespace wgeo in the full build).
#pragma once
#include "wgeo_l4.h"
namespace wgeo {

// ------------------------------------------------------------------ 00487A70 BSP_DebrisSet_Update(dt) (thiscall, ret 4)
// this +24/+28 = vector<Debris> (0x4C bytes): +0 entity, +4 template, +8 pos, +14 vel, +20 angles, +2C spin, +38 spin
// damping, +44 drag, +48 active (byte). count = (i32)(end - begin) / 0x4C (magic 6BCA1AF3 >> 5), re-read every
// iteration, checked iterator (begin == 0 || i >= count -> 0xBF6713, unreachable after the loop test).
// Inactive: entity -> vt+114(0), MissionEntity_Kill(2) (926D90 ret 4); +0 = 0.
// Active (sets "any" = 1): g = tmpl+50 * -9.81 (double, kept in ST), vy += st(g*dt), vx = vx + 0, vz = 0 + vz.
// drag > 0 (comiss): L2 = (vy^2 + vx^2) + vz^2 (FSTP); speed = L2 > 1e-10 ? st(_CIsqrt(L2)) : 0;
// f = (speed - drag*dt) / speed (speed 0 -> -inf / NaN as the exe), v *= f. pos += v*dt.
// water = SampleWaterHeight(world+19F0; pos.x, pos.z) (78CF20 ret 8, ST0); ground local = -100, GroundHeightAt(
// world+19CC; &pos, &ground) (903860 ret 8). y = pos.y. water > y || ground > y: tmpl+54 == 0 -> inactive; water < ground
// (or NaN) -> inactive; else splash: CreateFromPosition(ECX out, EDX world+19EC; refptr(tmpl+54) by value (IInc first),
// &(pos.x, water, pos.z), 0, 0) (8685E0 ret 10h, returns out), effect = [eax], release out (IDec -> vt0), effect +9 = 1,
// inactive. The rest of the update still runs this frame.
// Spin per axis k: s > 0 ? s - damp*dt : damp*dt + s (damp*dt stays in ST); angles += st(spin*dt).
// entity == 0: pos += st(v * 0.4 (double)); entity = tmpl ? tmpl->vt8() : 0; vt98(0, world+19CC, &identity);
// vt114(this); vtA0(); tmpl+58 != 0 -> trail = CreateFromPosition(.., &pos, 0, 0), entity+188 refptr assign, release out.
// entity != 0: entity+188 != 0 -> PointEffect_SetWorldPoint(&pos) (4842C0 ret 4); T = translation(pos) at the same local
// as the identity; RY/RX/RZ(ECX out, EDX &ang.x / &ang.y / &ang.z) (B646E0 / B64640 / B64780, ret 0, eax = out);
// m1 = RZ*RX -> L124, m2 = m1*RY -> LA4, m3 = [LA4 local] * T -> L1E4 (413920 thiscall(out, B) ret 8, eax);
// Copy4x4X87(entity+74; m3) (4134F0 ret 4); entity+18C = 1.0; vtD8().
// End: any == 0 && this != 0 -> this->vt0(1) (scalar deleting destructor).
// Locals: up to 528 bytes per element -> entry uses Game32EnvT<0x300>.
template <class E>
void debris_set_update_487a70(E& e, u32 s, u32 dtb) {
    constexpr u32 kWorld = ::game::exe::var::theGame;
    const double dt = (double)fbits(dtb);
    bool any = false;
    for (u32 i = 0, off = 0;; ++i, off += 0x4C) {
        u32 beg = e.r32(s + 0x24);
        if (!beg || i >= (u32)((i32)(e.r32(s + 0x28) - beg) / 0x4C)) break;
        beg = e.r32(s + 0x24);
        if (!beg || i >= (u32)((i32)(e.r32(s + 0x28) - beg) / 0x4C)) invalid_param(e);
        const u32 el = e.r32(s + 0x24) + off;
        if (!e.r8(el + 0x48)) {
            const u32 ent = e.r32(el);
            if (ent) {
                call_v(e, vfn(e, ent, 0x114), ent, {0});
                call_v(e, ::game::exe::fn::entity::remove, ent, {2});                            // MissionEntity_Kill(2)
            }
            e.w32(el, 0);
            continue;
        }
        const u32 mark = e.local_mark();
        const double g = rnd3((double)e.rf(e.r32(el + 4) + 0x50) * -9.8100004196166992);
        any = true;
        const float gv = st(rnd3(g * dt));
        e.wf(el + 0x14, st((double)e.rf(el + 0x14) + 0.0));
        e.wf(el + 0x18, st(rnd3((double)e.rf(el + 0x18) + (double)gv)));
        e.wf(el + 0x1C, st(0.0 + (double)e.rf(el + 0x1C)));
        const float drag = e.rf(el + 0x44);
        if (drag > 0.0f) {
            const double vy = e.rf(el + 0x18), vx = e.rf(el + 0x14), vz = e.rf(el + 0x1C);
            const float L2 = st(rnd3(rnd3(rnd3(vy * vy) + rnd3(vx * vx)) + rnd3(vz * vz)));
            float speed = 0.0f;
            if ((double)L2 > 1e-10) speed = st(e.call_st0in(::game::exe::fn::libcrt::sqrt, 0, (double)L2, nullptr, 0, RET_ST0).st0);   // _CIsqrt
            const double dd = rnd3((double)drag * dt);
            const float f = st(rnd3(rnd3((double)speed - dd) / (double)speed));
            e.wf(el + 0x14, st(rnd3((double)e.rf(el + 0x14) * (double)f)));
            e.wf(el + 0x18, st(rnd3((double)e.rf(el + 0x18) * (double)f)));
            e.wf(el + 0x1C, st(rnd3((double)f * (double)e.rf(el + 0x1C))));
        }
        const u32 pos = el + 8;
        const float dx = st(rnd3((double)e.rf(el + 0x14) * dt));
        const float dy = st(rnd3((double)e.rf(el + 0x18) * dt));
        const float dz = st(rnd3(dt * (double)e.rf(el + 0x1C)));
        e.wf(pos, st(rnd3((double)e.rf(pos) + (double)dx)));
        e.wf(pos + 4, st(rnd3((double)e.rf(pos + 4) + (double)dy)));
        e.wf(pos + 8, st(rnd3((double)dz + (double)e.rf(pos + 8))));
        const u32 wsamp = e.r32(e.r32(kWorld) + 0x19F0);
        const float water = st(call_d(e, ::game::exe::fn::sea::waveHeight, wsamp, {x87copy(e.r32(pos)), x87copy(e.r32(pos + 8))}));
        const u32 G = e.local(4);
        e.w32(G, ::game::exe::floatBits(-1e+02f));                                            // -100
        call_v(e, ::game::exe::fn::planes::groundHeight, e.r32(e.r32(kWorld) + 0x19CC), {pos, G});      // World_GroundHeightAt(&pos, &ground)
        const double y = (double)x87copy_f(e.r32(pos + 4));
        const double wat = water, gnd = e.rf(G);
        if (wat > y || gnd > y) {
            const u32 tm = e.r32(el + 4);
            if (e.r32(tm + 0x54) != 0 && wat >= gnd) {                  // fcompi water, ground; jb (NaN -> jb)
                const u32 V = e.local(12);
                e.w32(V, e.r32(pos));
                e.w32(V + 8, e.r32(pos + 8));
                e.wf(V + 4, water);
                const u32 ebp = e.r32(e.r32(kWorld) + 0x19EC);
                const u32 rp = e.r32(tm + 0x54);
                if (rp) iat_call1(e, kIatIInc, rp + 4);
                const u32 out = e.local(4);
                const u32 args[4] = {rp, V, 0, 0};
                const u32 r = e.call(::game::exe::fn::effect::startAtPlace, out, args, 4, RET_EAX, ebp).eax;     // PointEffect_CreateFromPosition
                const u32 eff = e.r32(r);
                const u32 o = e.r32(out);
                if (o) {
                    release_rc(e, o);
                    e.w32(out, 0);
                }
                if (eff) e.w8(eff + 9, 1);
            }
            e.w8(el + 0x48, 0);
        }
        // spin / angles
        static const u32 kSpin[3] = {0x2C, 0x30, 0x34}, kDamp[3] = {0x38, 0x3C, 0x40};
        for (int k = 0; k < 3; ++k) {
            const float sp = e.rf(el + kSpin[k]);
            const double dd = rnd3((double)e.rf(el + kDamp[k]) * dt);
            e.wf(el + kSpin[k], sp > 0.0f ? st(rnd3((double)sp - dd)) : st(rnd3(dd + (double)sp)));
        }
        const float ax = st(rnd3((double)e.rf(el + 0x2C) * dt));
        const float ay = st(rnd3((double)e.rf(el + 0x30) * dt));
        const float az = st(rnd3(dt * (double)e.rf(el + 0x34)));
        e.wf(el + 0x20, st(rnd3((double)e.rf(el + 0x20) + (double)ax)));
        e.wf(el + 0x24, st(rnd3((double)ay + (double)e.rf(el + 0x24))));
        e.wf(el + 0x28, st(rnd3((double)e.rf(el + 0x28) + (double)az)));
        const u32 M = e.local(64);                                        // [esp+44h]: identity, later the translation
        if (e.r32(el) == 0) {
            const double k4 = 0.40000000596046448;
            const float t0 = st(rnd3((double)e.rf(el + 0x14) * k4));
            const float t1 = st(rnd3((double)e.rf(el + 0x18) * k4));
            const float t2 = st(rnd3(k4 * (double)e.rf(el + 0x1C)));
            e.wf(pos, st(rnd3((double)t0 + (double)e.rf(pos))));
            e.wf(pos + 4, st(rnd3((double)t1 + (double)e.rf(pos + 4))));
            e.wf(pos + 8, st(rnd3((double)e.rf(pos + 8) + (double)t2)));
            const u32 tm = e.r32(el + 4);
            const u32 ent = tm ? call_i(e, vfn(e, tm, 8), tm, {}) : 0;
            e.w32(el, ent);
            for (u32 j = 0; j < 16; ++j) e.w32(M + 4 * j, (j % 5 == 0) ? 0x3F800000u : 0u);
            call_v(e, vfn(e, ent, 0x98), ent, {0, e.r32(e.r32(kWorld) + 0x19CC), M});
            u32 en = e.r32(el);
            call_v(e, vfn(e, en, 0x114), en, {s});
            en = e.r32(el);
            call_v(e, vfn(e, en, 0xA0), en, {});
            if (e.r32(e.r32(el + 4) + 0x58) != 0) {
                const u32 ebp = e.r32(e.r32(kWorld) + 0x19EC);
                const u32 rp = e.r32(e.r32(el + 4) + 0x58);
                if (rp) iat_call1(e, kIatIInc, rp + 4);
                const u32 out = e.local(4);
                const u32 args[4] = {rp, pos, 0, 0};
                const u32 r = e.call(::game::exe::fn::effect::startAtPlace, out, args, 4, RET_EAX, ebp).eax;
                const u32 h = e.r32(el) + 0x188;
                const u32 nw = e.r32(r);
                const u32 old = e.r32(h);
                if (old != nw) {
                    e.w32(h, nw);
                    if (nw) iat_call1(e, kIatIInc, nw + 4);
                    if (old) release_rc(e, old);
                }
                const u32 o = e.r32(out);
                if (o) {
                    release_rc(e, o);
                    e.w32(out, 0);
                }
            }
            if (e.r32(el) == 0) {
                e.local_release(mark);
                continue;
            }
        }
        u32 ent = e.r32(el);
        if (e.r32(ent + 0x188)) call_v(e, ::game::exe::fn::shot::touchWater, e.r32(ent + 0x188), {pos});   // PointEffect_SetWorldPoint
        for (u32 j = 0; j < 16; ++j) e.w32(M + 4 * j, (j % 5 == 0) ? 0x3F800000u : 0u);
        e.w32(M + 0x30, e.r32(pos));
        e.w32(M + 0x34, e.r32(pos + 4));
        e.w32(M + 0x38, e.r32(pos + 8));
        const u32 A = e.local(12);
        e.w32(A, e.r32(el + 0x20));
        e.w32(A + 4, e.r32(el + 0x24));
        e.w32(A + 8, e.r32(el + 0x28));
        const u32 LE4 = e.local(64), L1A4 = e.local(64), L164 = e.local(64), L124 = e.local(64), LA4 = e.local(64),
                  L1E4 = e.local(64);
        const u32 ry = e.call(::game::exe::fn::matrix::buildRotationY, LE4, nullptr, 0, RET_EAX, A).eax;          // Matrix_BuildRotationY
        const u32 rx = e.call(::game::exe::fn::ship::moveRamps, L1A4, nullptr, 0, RET_EAX, A + 4).eax;     // Matrix_BuildRotationX
        const u32 rz = e.call(::game::exe::fn::matrix::buildRotationZ, L164, nullptr, 0, RET_EAX, A + 8).eax;     // Matrix_BuildRotationZ
        const u32 m1 = call_i(e, ::game::exe::fn::ship::multiplied, rz, {L124, rx});                  // Matrix_Multiply4x4(out, B)
        call_i(e, ::game::exe::fn::ship::multiplied, m1, {LA4, ry});
        const u32 dst = e.r32(el) + 0x74;
        const u32 m3 = call_i(e, ::game::exe::fn::ship::multiplied, LA4, {L1E4, M});                  // ecx = the local, not eax of m2
        call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, dst, {m3});                                      // Matrix_Copy4x4X87
        e.w32(e.r32(el) + 0x18C, 0x3F800000u);
        ent = e.r32(el);
        call_v(e, vfn(e, ent, 0xD8), ent, {});
        e.local_release(mark);
    }
    if (!any && s) call_v(e, vfn(e, s, 0), s, {1});
}

// ------------------------------------------------------------------ 004A5F30 BSP_BuoyField_TempAddFloatsam(LuaObject arg) (ret 14h)
// The argument is a LuaObject BY VALUE (5 dwords on the stack, linked into the LuaPlus object list): the port takes its
// ADDRESS (debris_byval5: Game32 = &a0 of the entry = the caller's slot, never a copy; harness = a local copy, the Lua
// children are stubs) and destroys it at the end like the exe.
// Locals as the exe (one buffer per stack slot): L14 (12 bytes) = ReadVector3 out / NativeString {size, data} / InsertOne
// out iterator / p = new(84h) / name string; L0C = loop index slot, then the float f / f2; TMP B+20, V B+58, T B+70
// LuaObjects; VF B+34 vector<float> {?, first, last, end}; VS B+48 vector<NativeString>; VA B+84 6 floats.
// T = arg[CE6A60]; VA[0..2] = ReadVector3(T[CE6A54]); VA[3..5] = ReadVector3(T[CE6A48]) (888760 ECX out, EDX obj, ret 0,
// eax = out); T = arg[CE6A38]; for (i = 1; !IsNil(V = T[i]); i++) VS.push(NativeString(GetString(V))) (strlen inline,
// Resize(len, 1) 41DD40, memcpy len+1, Append 450540, pool return (data, size + 1)); T = arg[CE6A28];
// for (j = 1; !IsNil(V = T[j]); j++) VF.push(float(GetNumber(V))) (fast path: first && (last-first)>>2 <
// (end-first)>>2 (sar, jae unsigned) -> *last = f, last += 4; else first > last -> 0xBF6713, InsertOne(ecx VF; &L14, VF,
// last, &f) 45A120 ret 10h); f1 = arg[CE6A20], f2 = arg[CE6A18] (GetNumber, FSTP); p = new(84h) -> L14;
// field = p ? BuoyField_Construct(p; this+8, VA, VS, VF, f1, f2) (4A5850 ret 18h) : 0;
// name (arg[CE68AC] not nil): NativeString_Assign(L14; GetString) (41E870), [map(this+34)[&L14] (49CB60 ret 4)] = field,
// pool return name; Destruct V, T; free(VF.first); VS.first -> Destroy(ecx first, edx last; VS, [L14]) (432050 ret 8),
// free(VS.first); Destruct(arg). EH frame of the exe not rebuilt (a Lua error thrown by a child leaks the locals).
template <class E>
inline u32 debris_byval5(E& e, const u32& a0, const u32& a1, const u32& a2, const u32& a3, const u32& a4) {
    const u32 p = e.local(0x14);
    e.w32(p, a0);
    e.w32(p + 4, a1);
    e.w32(p + 8, a2);
    e.w32(p + 12, a3);
    e.w32(p + 16, a4);
    return p;
}
#if defined(_M_IX86)
template <u32 K>
inline u32 debris_byval5(Game32EnvT<K>&, const u32& a0, const u32&, const u32&, const u32&, const u32&) {
    return (u32)(uintptr_t)&a0;                       // the by-value LuaObject the exe caller pushed (entry stack slots)
}
#endif

template <class E>
void buoy_temp_add_floatsam_4a5f30(E& e, u32 s, u32 arg) {
    constexpr u32 kGetByName = ::game::exe::fn::lua::byName, kGetByIndex = ::game::exe::fn::lua::byIndex, kAssign = ::game::exe::fn::mission::valueAssign, kIsNil = ::game::exe::fn::planes::luaIsNil,
                  kGetString = ::game::exe::fn::lua::text, kGetNumber = ::game::exe::fn::scriptArgs::toNumber, kDestruct = ::game::exe::fn::lua::end, kReadVec3 = ::game::exe::fn::script::BSP_LuaObject_ReadVector3;
    const u32 mark = e.local_mark();
    const u32 L0C = e.local(4), L14 = e.local(12), TMP = e.local(0x14), VF = e.local(16), VS = e.local(16),
              V = e.local(0x14), T = e.local(0x14), VA = e.local(24);
    auto nil = [&](u32 o) { return (call_i(e, kIsNil, o, {}) & 0xFF) != 0; };
    auto destruct = [&](u32 o) { call_v(e, kDestruct, o, {}); };
    auto rvec3 = [&](u32 obj) { return e.call(kReadVec3, L14, nullptr, 0, RET_EAX, obj).eax; };
    for (u32 k = 4; k < 16; k += 4) {
        e.w32(VS + k, 0);
        e.w32(VF + k, 0);
    }
    call_i(e, kGetByName, arg, {T, ::game::exe::var::text::topBox});
    u32 r = call_i(e, kGetByName, T, {TMP, ::game::exe::var::text::minCorner});
    u32 v = rvec3(r);
    e.w32(VA, e.r32(v));
    e.w32(VA + 4, e.r32(v + 4));
    e.w32(VA + 8, e.r32(v + 8));
    destruct(TMP);
    r = call_i(e, kGetByName, T, {TMP, ::game::exe::var::text::maxCorner});
    v = rvec3(r);
    e.w32(VA + 12, e.r32(v));
    e.w32(VA + 16, e.r32(v + 4));
    e.w32(VA + 20, e.r32(v + 8));
    destruct(TMP);
    r = call_i(e, kGetByName, arg, {TMP, ::game::exe::var::text::buoyClassNames});
    call_v(e, kAssign, T, {r});
    destruct(TMP);
    u32 i = 1;
    e.w32(L0C, 1);
    call_i(e, kGetByIndex, T, {V, 1});
    if (!nil(V)) {
        do {
            const u32 str = call_i(e, kGetString, V, {});
            e.w32(L14, 0);
            e.w32(L14 + 4, 0);
            u32 len = 0;
            while (e.r8(str + len)) ++len;
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, L14, {len, 1});                              // NativeString_Resize(len, 1)
            const u32 data = e.r32(L14 + 4), size = e.r32(L14);
            if (data) call_v(e, ::game::exe::fn::other::memcpy, 0, {data, str, size + 1});          // memcpy (cdecl)
            call_v(e, ::game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, VS, {L14});                                  // vector<NativeString>::push_back
            if (data) pool_return_block(e, data, size + 1);
            ++i;
            e.w32(L0C, i);
            r = call_i(e, kGetByIndex, T, {TMP, i});
            call_v(e, kAssign, V, {r});
            destruct(TMP);
        } while (!nil(V));
    }
    r = call_i(e, kGetByName, arg, {TMP, ::game::exe::var::text::buoyTypeWeights});
    call_v(e, kAssign, T, {r});
    destruct(TMP);
    u32 j = 1;
    r = call_i(e, kGetByIndex, T, {TMP, 1});
    call_v(e, kAssign, V, {r});
    destruct(TMP);
    if (!nil(V)) {
        do {
            e.wf(L0C, st(call_d(e, kGetNumber, V, {})));
            const u32 first = e.r32(VF + 4), last = e.r32(VF + 8);
            if (first != 0 && (u32)((i32)(last - first) >> 2) < (u32)((i32)(e.r32(VF + 12) - first) >> 2)) {
                e.w32(last, e.r32(L0C));
                e.w32(VF + 8, last + 4);
            } else {
                if (first > last) invalid_param(e);
                call_i(e, ::game::exe::fn::other::STL_CheckedFloatVector_InsertOne_0045A120, VF, {L14, VF, last, L0C});              // vector<float>::insert(it, &f)
            }
            ++j;
            r = call_i(e, kGetByIndex, T, {TMP, j});
            call_v(e, kAssign, V, {r});
            destruct(TMP);
        } while (!nil(V));
    }
    r = call_i(e, kGetByName, arg, {TMP, ::game::exe::var::text::buoyGap});
    const float f1 = st(call_d(e, kGetNumber, r, {}));
    destruct(TMP);
    r = call_i(e, kGetByName, arg, {TMP, ::game::exe::var::text::buoyDev});
    e.wf(L0C, st(call_d(e, kGetNumber, r, {})));
    destruct(TMP);
    const u32 p = call_i(e, ::game::exe::fn::crt::newMemory, 0, {0x84});                            // operator new
    e.w32(L14, p);
    u32 field = 0;
    if (p) field = call_i(e, ::game::exe::fn::ships::BuoyField_Construct, p, {e.r32(s + 8), VA, VS, VF, x87copy(bitsf(f1)), x87copy(e.r32(L0C))});
    r = call_i(e, kGetByName, arg, {TMP, ::game::exe::var::text::tempID});
    const bool named = !nil(r);
    destruct(TMP);
    if (named) {
        r = call_i(e, kGetByName, arg, {TMP, ::game::exe::var::text::tempID});
        const u32 str = call_i(e, kGetString, r, {});
        call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, L14, {str});                                     // NativeString_Assign
        const u32 slot = call_i(e, ::game::exe::fn::other::fn_49CB60, s + 0x34, {L14});               // map<NativeString, field*>[name]
        e.w32(slot, field);
        const u32 d = e.r32(L14 + 4);
        if (d) pool_return_block(e, d, e.r32(L14) + 1);
        destruct(TMP);
    }
    destruct(V);
    destruct(T);
    const u32 fa = e.r32(VF + 4);
    if (fa) call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {fa});                                    // free
    e.w32(VF + 4, 0);
    e.w32(VF + 8, 0);
    e.w32(VF + 12, 0);
    const u32 sa = e.r32(VS + 4);
    if (sa) {
        const u32 args[2] = {VS, e.r32(L14)};
        e.call(::game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, sa, args, 2, RET_VOID, e.r32(VS + 8));              // NativeStringRange_Destroy(ecx, edx)
        call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {e.r32(VS + 4)});
    }
    e.w32(VS + 4, 0);
    e.w32(VS + 8, 0);
    e.w32(VS + 12, 0);
    destruct(arg);
    e.local_release(mark);
}

}  // namespace wgeo
