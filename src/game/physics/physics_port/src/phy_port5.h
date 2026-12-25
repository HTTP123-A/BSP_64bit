// phy_port5.h - luot 5 cua port_physics_1211 (11/12/2026). Dich tu ma may bsp_vanilla.exe (capstone, work/asm5).
// Kiem theo NGUONG trong harness Unicorn. CHUA THU trong game.
#pragma once
#include "phy_math.h"
#include "phy_port4.h"

namespace phy {

namespace p5 {
inline double xr(double v) { return pc_mode() == PC24 ? (double)(float)v : v; }   // 1 phep x87 theo PC cua luong goi
}

// =====================================================================================================================
// 007F0030 BSP_PilotControl_HandleMessage(msg) thiscall ret 4 -> al (1 = da xu ly). self = phi doi (+3CCh so may bay,
// +3D0h mang may bay). Loai = msg.b[10h], jump table 7F01E8 / bang byte 7F0204 (chi so = loai - 4Bh, <= 73h):
//   4Bh: moi may bay: 780090(msg) (Session_DispatchEntityMessageToMember); neu msg.b[20h] == 0 && msg[2Ch] == 0
//        -> 7EFFB0 PromoteArmedLeader (goi qua exe).
//   4Ch: moi may bay: vt+148h(msg[20h], msg[24h]).
//   7Fh: self.vt+2Ch(msg[1Ch], self[58h], &o = 0); moi may bay vt+2Ch(msg[1Ch], self[58h], &o = 0).
//   80h: self.vt+2Ch(self[54h], msg[1Ch], &o = 0); moi may bay vt+2Ch(self[54h], msg[1Ch], &o = 0).
//   BCh: self[370h] = msg.b[20h] ? 2 : 0.     BEh: 7ED610(msg[1Ch]) (PromoteFlightLeader, ecx = self).
//   loai khac: al = 0.
// eax tra ve: byte thap nhu exe; 3 byte cao giu theo thanh ghi eax cua exe (chi so bang / ket qua loi goi cuoi).
// KHONG hook (jump table trong than ham; chi native) - xem HOOK_NOTES.
template <class E> u32 squadron_handle_message(E& e, u32 s, u32 msg) {
    const u32 k = (u32)e.r8(msg + 0x10) - 0x4Bu;
    if (k > 0x73u) return k & 0xFFFFFF00u;   // xor al, al
    u32 idx;
    switch (k + 0x4B) {                   // bang byte 7F0204
    case 0x4B: idx = 0; break;
    case 0x4C: idx = 1; break;
    case 0x7F: idx = 2; break;
    case 0x80: idx = 3; break;
    case 0xBC: idx = 4; break;
    case 0xBE: idx = 5; break;
    default: return 0;                    // chi so 6 -> 7F01DA: eax = 6 roi xor al, al
    }
    u32 eax = idx;
    const auto member = [&](u32 i) { return e.r32(s + 0x3D0 + 4 * i); };
    switch (idx) {
    case 0: {
        for (u32 i = 0; (i32)i < (i32)e.r32(s + 0x3CC); ++i) eax = call_i(e, ::game::exe::fn::network::Session_DispatchEntityMessageToMember, member(i), {msg});
        if (e.r8(msg + 0x20) == 0 && e.r32(msg + 0x2C) == 0) eax = call_i(e, ::game::exe::fn::effects::PlaneSquadron_PromoteArmedLeader, s, {});
        break;
    }
    case 1:
        for (u32 i = 0; (i32)i < (i32)e.r32(s + 0x3CC); ++i) {
            const u32 p = member(i);
            eax = call_i(e, vfn(e, p, 0x148), p, {e.r32(msg + 0x20), e.r32(msg + 0x24)});
        }
        break;
    case 2:
    case 3: {
        const u32 mk = e.local_mark();
        const u32 o = e.local(4);
        const bool k7f = idx == 2;
        auto a0 = [&]() { return k7f ? e.r32(msg + 0x1C) : e.r32(s + 0x54); };
        auto a1 = [&]() { return k7f ? e.r32(s + 0x58) : e.r32(msg + 0x1C); };
        e.w32(o, 0);
        eax = call_i(e, vfn(e, s, 0x2C), s, {a0(), a1(), o});
        for (u32 i = 0; (i32)i < (i32)e.r32(s + 0x3CC); ++i) {
            const u32 p = member(i);
            const u32 x0 = a0(), x1 = a1();
            e.w32(o, 0);
            eax = call_i(e, vfn(e, p, 0x2C), p, {x0, x1, o});
        }
        e.local_release(mk);
        break;
    }
    case 4:
        e.w32(s + 0x370, e.r8(msg + 0x20) ? 2u : 0u);
        break;
    case 5:
        eax = call_i(e, ::game::exe::fn::render::BSP_PlaneSquadron_PromoteFlightLeader, s, {e.r32(msg + 0x1C)});
        break;
    }
    return (eax & 0xFFFFFF00u) | 1u;
}

// =====================================================================================================================
// 00434E50 BSP_PlaneChaseCamera_Step(dt) thiscall ret 4. G = [E188A8].
//  1. G.b[635h] -> (self+170h).vt+4(G.f[21ECh]).
//  2. p = self[388h]: +3ECh -= dt*0.08 (kep >= 0, chi khi > 0); p[900h] == 6 -> +3F0h = 0; p.b[911h] == 0 -> (p.b[C8h] == 0
//     -> 414DB0) roi +38Ch..+394h = p+FCh..+104h.
//  3. 431480(dt) UpdateChase. M = self+2B8h (16 dword). G && G[19CCh]: V = M.t; 903860(&V, &h) GroundHeightAt; h += 5;
//     y = V.y > h ? V.y : h; +2E8h..+2F0h = M.t = (V.x, y, V.z). 4134F0(self+74h, &M).
//  4. b[380h]: M = self+2B8h; 10 > M.ty -> w = 2; G && G[19F0h]: w = max(2, 78CF20(M.tx, M.tz) + 2);
//     w > M.ty -> M.ty = w. 4134F0(self+74h, &M); 4329D0(dt); p && self[1BCh] -> self[1BCh]+1B8h = *p.vt+34h(&V).
//  5. +3F8h > 0 -> giam 1.
template <class E> void plane_chase_cam_step(E& e, u32 s, float dt) {
    using p5::xr;
    u32 G = e.r32(::game::exe::var::theGame);
    if (e.r8(G + 0x635)) call_v(e, vfn(e, s + 0x170, 4), s + 0x170, {x87copy(e.r32(G + 0x21EC))});
    const u32 p = e.r32(s + 0x388);
    if (p) {
        const float x = e.rf(s + 0x3EC);
        if (x > 0.0f) {
            const float t = (float)xr((double)x - xr((double)dt * 0.079999998211860657));
            e.wf(s + 0x3EC, 0.0f > t ? 0.0f : t);
        }
        if (e.r32(p + 0x900) == 6) e.w8(s + 0x3F0, 0);
        if (e.r8(p + 0x911) == 0) {
            if (e.r8(p + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, p, {});
            for (u32 i = 0; i < 3; ++i) e.w32(s + 0x38C + 4 * i, x87copy(e.r32(p + 0xFC + 4 * i)));
        }
    }
    call_v(e, ::game::exe::fn::planes::PlaneChaseCamera_UpdateChase, s, {fu(dt)});
    const u32 mk = e.local_mark();
    const u32 M = e.local(0x40), V = e.local(16), H = e.local(4);
    for (u32 i = 0; i < 16; ++i) e.w32(M + 4 * i, e.r32(s + 0x2B8 + 4 * i));
    G = e.r32(::game::exe::var::theGame);
    if (G && e.r32(G + 0x19CC)) {
        e.w32(V, e.r32(M + 0x30));
        e.w32(V + 4, x87copy(e.r32(M + 0x34)));
        e.w32(V + 8, e.r32(M + 0x38));
        call_v(e, ::game::exe::fn::planes::groundHeight, e.r32(G + 0x19CC), {V, H});
        const float h = (float)xr((double)e.rf(H) + 5.0);
        e.wf(H, h);
        const float vy = e.rf(V + 4);
        const u32 y = vy > h ? e.r32(V + 4) : bitsf(h);
        const u32 vx = e.r32(V), vz = e.r32(V + 8);
        e.w32(s + 0x2E8, vx); e.w32(s + 0x2EC, y); e.w32(s + 0x2F0, vz);
        e.w32(M + 0x30, vx); e.w32(M + 0x34, y); e.w32(M + 0x38, vz);
    }
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x74, {M});
    if (e.r8(s + 0x380)) {
        for (u32 i = 0; i < 16; ++i) e.w32(M + 4 * i, e.r32(s + 0x2B8 + 4 * i));
        if (10.0f > e.rf(M + 0x34)) {
            G = e.r32(::game::exe::var::theGame);
            float w = 2.0f;
            if (G && e.r32(G + 0x19F0)) {
                const u32 tx = x87copy(e.r32(M + 0x30)), tz = x87copy(e.r32(M + 0x38));
                w = (float)xr(call_d(e, ::game::exe::fn::sea::waveHeight, e.r32(G + 0x19F0), {tx, tz}) + 2.0);
                if (2.0f > w) w = 2.0f;
            }
            if (w > e.rf(M + 0x34)) e.wf(M + 0x34, w);
        }
        call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x74, {M});
        call_v(e, ::game::exe::fn::camera::BSP_CameraMover_ApplyShakeAndPublishPose, s, {fu(dt)});
        const u32 pl = e.r32(s + 0x388);
        if (pl && e.r32(s + 0x1BC)) {
            const u32 r = call_i(e, vfn(e, pl, 0x34), pl, {V});
            const u32 d = e.r32(s + 0x1BC) + 0x1B8;
            for (u32 i = 0; i < 3; ++i) e.w32(d + 4 * i, x87copy(e.r32(r + 4 * i)));
        }
    }
    e.local_release(mk);
    const u32 c = e.r32(s + 0x3F8);
    if (c) e.w32(s + 0x3F8, c - 1);
}

// =====================================================================================================================
// 007F0BF0 BSP_PilotBotSettings_SaveToArchive(ar) thiscall ret 4. ar.vt+4({0, "ten khoi" D089E4}) mo khoi; ar.vt+0Ch
// ({0, ten}, {kieu, gia tri}) cho tung truong (kieu 2 = float: +1Ch D089D4, +18h D089C4, +20h D089B4, +24h D089A8;
// kieu 3 = byte: +2Dh D08998, +2Eh D08988, +2Fh D08978, +30h D08968, +31h D08958); ar.vt+8() dong khoi.
// Cac cap {.,.} la struct 8 byte truyen theo gia tri (4 dword tren stack). Byte: exe chi ghi byte thap cua o gia tri
// (3 byte cao la rac stack = 3 byte cao cua o gia tri lan goi truoc, tuc float +24h vi callee pop 16 byte) - port
// truyen giong vay (vo hai: callee chi doc byte thap).
template <class E> void pilot_bot_settings_save(E& e, u32 s, u32 ar) {
    call_v(e, vfn(e, ar, 4), ar, {0, ::game::exe::var::text::PilotBotSettings});
    static constexpr u32 kF[4][2] = {{0x1C, ::game::exe::var::text::maxattackalt}, {0x18, ::game::exe::var::text::maxtravelalt}, {0x20, ::game::exe::var::text::maxreleasealt}, {0x24, ::game::exe::var::text::travelspeed}};
    for (const auto& f : kF) call_v(e, vfn(e, ar, 0xC), ar, {0, f[1], 2, e.r32(s + f[0])});
    static constexpr u32 kB[5][2] = {{0x2D, ::game::exe::var::text::newtravelalt}, {0x2E, ::game::exe::var::text::newattackalt}, {0x2F, ::game::exe::var::text::newreleasealt}, {0x30, ::game::exe::var::text::newtravelspd}, {0x31, ::game::exe::var::text::enablealtrnd}};
    const u32 hi = e.r32(s + 0x24) & 0xFFFFFF00u;
    for (const auto& b : kB) call_v(e, vfn(e, ar, 0xC), ar, {0, b[1], 3, hi | e.r8(s + b[0])});
    call_v(e, vfn(e, ar, 8), ar, {});
}

// =====================================================================================================================
// 00C38F90 DYN_ConvexHull_SpliceBackToBack(other) ret 4, ebx = tri (int[3] chi so dinh) - QUY UOC THANH GHI: chi native.
// F = C36730 FindNeighborSlot (stdcall 3 tham so, ret 0Ch, tra int*). T = [109EA00] (mang con tro tam giac).
// Voi k = 2, 3, 4: a = tri[(k-1)%3], b = tri[k%3]:
//   *F(T[*F(tri, a, b)], b, a) = *F(other, b, a);   *F(T[*F(other, b, a)], a, b) = *F(tri, a, b).
template <class E> void hull_splice_back_to_back(E& e, u32 tri, u32 other) {
    for (u32 k = 2; k < 5; ++k) {
        const u32 a = e.r32(tri + 4 * ((k - 1) % 3)), b = e.r32(tri + 4 * (k % 3));
        const u32 r1 = call_i(e, ::game::exe::fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730, 0, {other, b, a});
        const u32 x = call_i(e, ::game::exe::fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730, 0, {tri, a, b});
        const u32 y = call_i(e, ::game::exe::fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730, 0, {e.r32(e.r32(::game::exe::var::data::data_109EA00) + 4 * e.r32(x)), b, a});
        e.w32(y, e.r32(r1));
        const u32 r4 = call_i(e, ::game::exe::fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730, 0, {tri, a, b});
        const u32 z = call_i(e, ::game::exe::fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730, 0, {other, b, a});
        const u32 w = call_i(e, ::game::exe::fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730, 0, {e.r32(e.r32(::game::exe::var::data::data_109EA00) + 4 * e.r32(z)), a, b});
        e.w32(w, e.r32(r4));
    }
}

// =====================================================================================================================
// 007C6F50 BSP_Plane_DetachFromParentKeepWorld(u8 keepDir) thiscall ret 4.
//  b[C49h] != 0 -> thoat. self[3Ch] (cha): 7D9CE0(self+AB0h; 0); (b[C8h] == 0 -> 414DB0); 4134F0(self+74h, self+CCh);
//  42ED50; (self+310h).vt+0Ch(); 924F90(0) SetParent; 42ED50; (self+310h).vt+0Ch(); 7D9C10(self+AB0h);
//  keepDir: R = 419510 Normalize(edx = +AC8h..+AD0h) -> 7D83D0(self+AB0h; &R, 0.8f).
//  s = self[900h]: 7 -> thoat. [E188A8][1FE4h] == 2: s in {4,5,6} -> 7C1430(7). Khac: message C3h (75B430, vt D03504,
//  +4 = 1, +18h w = 0, +1Ah = 0, +1Ch = 0, +20h = (u8)s, +21h = 7) -> 77C2A0(&msg, 7, 0) (khong goi huy msg, nhu exe).
template <class E> void plane_detach_keep_world(E& e, u32 s, u32 keep) {
    if (e.r8(s + 0xC49)) return;
    if (e.r32(s + 0x3C)) {
        const u32 fc = s + 0xAB0;
        call_v(e, ::game::exe::fn::planes::changeParent, fc, {0});
        if (e.r8(s + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, s, {});
        call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x74, {s + 0xCC});
        call_v(e, ::game::exe::fn::entity::forgetWorld, s, {});
        call_v(e, vfn(e, s + 0x310, 0xC), s + 0x310, {});
        call_v(e, ::game::exe::fn::other::BSP_EntitySetParent, s, {0});
        call_v(e, ::game::exe::fn::entity::forgetWorld, s, {});
        call_v(e, vfn(e, s + 0x310, 0xC), s + 0x310, {});
        call_v(e, ::game::exe::fn::planes::refreshLocal, fc, {});
        if (keep & 0xFF) {
            const u32 mk = e.local_mark();
            const u32 V = e.local(16), R = e.local(16);
            for (u32 i = 0; i < 3; ++i) e.w32(V + 4 * i, e.r32(s + 0xAC8 + 4 * i));
            const u32 r = e.call(::game::exe::fn::other::BSP_Vector3f_Normalize, R, nullptr, 0, RET_EAX, V).eax;
            for (u32 i = 0; i < 3; ++i) e.w32(V + 4 * i, e.r32(r + 4 * i));
            call_v(e, ::game::exe::fn::planes::holdDirection, fc, {V, fu(0.800000012f)});
            e.local_release(mk);
        }
    }
    const u32 st = e.r32(s + 0x900);
    if (st == 7) return;
    if (e.r32(e.r32(::game::exe::var::theGame) + 0x1FE4) == 2) {
        if (st == 6 || st == 4 || st == 5) call_v(e, ::game::exe::fn::planes::setState, s, {7});
        return;
    }
    const u32 mk = e.local_mark();
    const u32 m = e.local(0x40);
    call_v(e, ::game::exe::fn::message::construct, m, {0xC3});
    e.w8(m + 0x18, 0); e.w8(m + 0x19, 0);
    e.w8(m + 0x1A, 0);
    e.w32(m + 4, 1);
    e.w8(m + 0x1C, 0);
    e.w32(m, ::game::exe::var::planes::stateMessage);
    e.w8(m + 0x20, (u8)st);
    e.w8(m + 0x21, 7);
    call_v(e, ::game::exe::fn::message::sendToHost, s, {m, 7, 0});
    e.local_release(mk);
}

// =====================================================================================================================
// 00700050 BSP_DummySubmarineClass_ReadLuaFields(LuaObject* t) thiscall ret 4.
//  6E1BE0(t) (BombClass_ReadLuaFields); +D8h = so "CFC878" (mac dinh 1.0); o = t["CFCD08"] (B67800); +DCh = 964790(
//  (int)B66290(o), dl = 1) VehicleClass_GetOrCreate; huy o; chuoi +A0h = chuoi (+DCh)+38h (41DD40 Resize + memcpy).
// 6FE780 ReadNumberOrDefault nhan LuaObject THEO GIA TRI (exe copy-construct B66FA0 len stack roi 6FE780 huy no) -> Env.call
// khong dung duoc ban sao tai cho (danh sach intrusive LuaPlus tro vao dia chi). Port inline 6FE780 tren chinh t:
//  v = t[name] (B67800 vao Env.local); B65FB0 IsNil ? mac dinh : (float)B66270 GetNumber; huy v. Khac exe chi o cap
//  copy/huy ban sao tam (khong de lai trang thai).
template <class E> void lua_read_number_or_default(E& e, u32 t, u32 name, u32 dst, float def) {
    const u32 mk = e.local_mark();
    const u32 v = e.local(0x20);
    call_v(e, ::game::exe::fn::lua::byName, t, {v, name});
    const bool nil = (call_i(e, ::game::exe::fn::planes::luaIsNil, v, {}) & 0xFF) != 0;
    e.wf(dst, nil ? def : (float)call_d(e, ::game::exe::fn::scriptArgs::toNumber, v, {}));
    call_v(e, ::game::exe::fn::lua::end, v, {});
    e.local_release(mk);
}
template <class E> void dummy_sub_class_read_lua(E& e, u32 s, u32 t) {
    call_v(e, ::game::exe::fn::weapons::BSP_BombClass_ReadLuaFields, s, {t});
    lua_read_number_or_default(e, t, ::game::exe::var::text::OpenAfterTime, s + 0xD8, 1.0f);
    const u32 mk = e.local_mark();
    const u32 o = e.local(0x20);
    const u32 r = call_i(e, ::game::exe::fn::lua::byName, t, {o, ::game::exe::var::text::SubmarineClass});
    const u32 id = call_i(e, ::game::exe::fn::scriptArgs::toInteger, r, {});
    const u32 cls = e.call(::game::exe::fn::unitClass::byNumber, id, nullptr, 0, RET_EAX, 1).eax;
    e.w32(s + 0xDC, cls);
    call_v(e, ::game::exe::fn::lua::end, o, {});
    e.local_release(mk);
    if (cls == 0) {                                                       // memreview: a number that no class has, or one whose Type is none
        x32::glog("device classes: SubmarineClass %d is no class", (i32)id);
        return;
    }
    const u32 src = cls + 0x38, dst = s + 0xA0;
    if (dst == src) return;
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, dst, {e.r32(src), 1});
    if (e.r32(src) == 0) return;
    call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
}

// =====================================================================================================================
// 00890EF0 BSP_LuaBinding_GetShipSpeed: ecx = lua_State, ret 0, eax = so ket qua. Exe:
//  chuoi tam S (41DD40 Resize 1Ah, memcpy "D118DC", tra khoi ve pool 419CC0/BD1510 - ten debug bo ngay);
//  static guard F87A8C bit 0: S = "D11294" (41E870), [F87A88] = 0, tra khoi;
//  O (LuaStateOwner 4D0h byte) = B66C00(L); B679B0(O, &R) mo khung goi; A = B677E0(R; &A, 0) doi so 0;
//  h = 888AA0(A) ObjectHandle; huy A; v = (float)h.vt+38h(); B66480(R; v) PushFloat; n = B66400(R); huy R; B669A0(O).
// Cac doi tuong tam o Env.local (exe: stack). CHUA THU trong game.
template <class E> u32 lua_get_ship_speed(E& e, u32 L) {
    const u32 mk = e.local_mark();
    const u32 S = e.local(16), R = e.local(0x20), A = e.local(0x20), O = e.local(0x4D0);
    auto free_s = [&](u32 p) {
        const u32 n = e.r32(S) + 1;
        const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
        call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {p, n, 1});
    };
    e.w32(S, 0);
    e.w32(S + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, S, {0x1A, 1});
    u32 p = e.r32(S + 4);
    if (p) {
        call_v(e, ::game::exe::fn::other::memcpy, 0, {p, ::game::exe::var::text::luaMW_GetShipSpeed_failed, e.r32(S) + 1});
        free_s(p);
    }
    if (!(e.r8(::game::exe::var::data::data_F87A8C) & 1)) {
        e.w32(::game::exe::var::data::data_F87A8C, e.r32(::game::exe::var::data::data_F87A8C) | 1);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, S, {::game::exe::var::text::luakod});
        p = e.r32(S + 4);
        e.w32(::game::exe::var::data::data_F87A88, 0);
        if (p) free_s(p);
    }
    call_v(e, ::game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, O, {L});
    call_v(e, ::game::exe::fn::script::BSP_LuaObject_OpenCallFrame, O, {R});
    const u32 a = call_i(e, ::game::exe::fn::scriptArgs::argument, R, {A, 0});
    const u32 h = call_i(e, ::game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, a, {});
    call_v(e, ::game::exe::fn::lua::end, A, {});
    const float v = h ? (float)call_d(e, vfn(e, h, 0x38), h, {}) : 0.0f;   // memreview: a unit that has died has no speed: the exe read address 0
    call_v(e, ::game::exe::fn::script::BSP_LuaObject_PushFloat, R, {fu(v)});
    const u32 n = call_i(e, ::game::exe::fn::script::BSP_LuaObject_ResultCount, R, {});
    call_v(e, ::game::exe::fn::lua::end, R, {});
    call_v(e, ::game::exe::fn::mission::endScripts, O, {});
    e.local_release(mk);
    return n;
}

// =====================================================================================================================
// 00844610 BSP_Shipyard_CountAvailableOfClass(cls) thiscall ret 4 -> eax. Vector +770h (phan tu 20h: +4 lop*, +8 so luong):
// cong so luong khi lop.+70h == cls; vector +790h (phan tu 4Ch: +4 trang thai, +8 lop*): +1 khi lop && lop.+70h == cls &&
// trang thai == 1. Kiem iterator debug cua exe (BF6713 invalid_parameter, tra ve roi chay tiep) giu dung cho/so lan.
template <class E> u32 shipyard_count_available(E& e, u32 s, u32 cls) {
    auto inv = [&]() { call_v(e, ::game::exe::fn::crt::invalidParameter, 0, {}); };
    u32 cnt = 0;
    const u32 v = s + 0x770;
    u32 it = e.r32(v + 4);
    if (it > e.r32(v + 8)) inv();
    for (;;) {
        const u32 end = e.r32(v + 8);
        if (e.r32(v + 4) > end) inv();
        if (it == end) break;
        if (it >= e.r32(v + 8)) inv();
        if (e.r32(e.r32(it + 4) + 0x70) == cls) cnt += e.r32(it + 8);
        if (it >= e.r32(v + 8)) inv();
        it += 0x20;
    }
    const u32 w = s + 0x790;
    it = e.r32(w + 4);
    if (it > e.r32(w + 8)) inv();
    for (;;) {
        const u32 end = e.r32(w + 8);
        if (e.r32(w + 4) > end) inv();
        if (it == end) break;
        if (it >= e.r32(w + 8)) inv();
        const u32 c = e.r32(it + 8);
        if (c && e.r32(c + 0x70) == cls && e.r32(it + 4) == 1) cnt += 1;
        if (it >= e.r32(w + 8)) inv();
        it += 0x4C;
    }
    return cnt;
}

// =====================================================================================================================
// 00650750 BSP_HudPeriscopeScreen_Enter() thiscall ret 0. 650210 AttachUnit; +34h = -1; (+70h).vt34(0); (+20h).vt34(0);
// u = +24h: u[122Ch] != 2 && u.b[1234h] -> +74h = 2, cam +2Ch: 42CB70(1) + cam.f[388h] = 0, (+70h).vt34(1), +5Ch = 1;
// khac -> +74h = 0, cam: 42CB70(0). Roi self.vt20(0.0f); cam: cam.vtDC(0.0f).
template <class E> void hud_periscope_enter(E& e, u32 s) {
    call_v(e, ::game::exe::fn::ships::BSP_HudPeriscopeScreen_AttachUnit, s, {});
    e.wf(s + 0x34, -1.0f);
    u32 o = e.r32(s + 0x70);
    call_v(e, vfn(e, o, 0x34), o, {0});
    o = e.r32(s + 0x20);
    call_v(e, vfn(e, o, 0x34), o, {0});
    const u32 u = e.r32(s + 0x24);
    if (e.r32(u + 0x122C) != 2 && e.r8(u + 0x1234)) {
        e.w32(s + 0x74, 2);
        if (const u32 c = e.r32(s + 0x2C)) {
            call_v(e, ::game::exe::fn::ships::BSP_SubmarineCamera_SelectMode, c, {1});
            e.wf(e.r32(s + 0x2C) + 0x388, 0.0f);
        }
        o = e.r32(s + 0x70);
        call_v(e, vfn(e, o, 0x34), o, {1});
        e.wf(s + 0x5C, 1.0f);
    } else {
        const u32 c = e.r32(s + 0x2C);
        e.w32(s + 0x74, 0);
        if (c) call_v(e, ::game::exe::fn::ships::BSP_SubmarineCamera_SelectMode, c, {0});
    }
    call_v(e, vfn(e, s, 0x20), s, {0});
    if (const u32 c = e.r32(s + 0x2C)) call_v(e, vfn(e, c, 0xDC), c, {0});
}

}  // namespace phy
