// phy_port6_b81f980.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {

namespace p6b81f980 {
// Tham so LuaKey/LuaRef truyen theo gia tri (8 byte): {kieu, gia tri}. Key: 0 = chuoi (con tro), 1 = so nguyen.
// Dich: 1 = int*, 2 = float*, 3 = bool*, 5/8 = kieu rieng (con tro).
constexpr u32 kEnterKey = ::game::exe::fn::saved::enterKey;        // thiscall(rdr, key{2}) ret 8
constexpr u32 kLeaveKey = ::game::exe::fn::saved::leaveKey;        // thiscall(rdr) (add ecx,4; jmp BD7130) - khong tham so
constexpr u32 kReadField = ::game::exe::fn::saved::readField;       // thiscall(rdr, key{2}, dst{2}) ret 10h
constexpr u32 kReadFieldDef = ::game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault;    // thiscall(rdr, key{2}, dst{2}, def{2}) ret 18h
constexpr u32 kHasKey = ::game::exe::fn::script::BSP_LuaReader_HasKey;          // thiscall(rdr, key{2}) ret 8 -> al

// LuaObject (14h byte) truyen theo gia tri: 9238A0 ghi DIA CHI doi tuong vao danh sach o cua LuaState (B67720), 4425C0
// huy no theo dia chi (B67700 -> B66DE0). Phai dung ngay trong o tham so nhu exe, khong duoc chep 5 dword sang cho khac.
template <class E> inline void saved_lua_reader(E& e, u32 s, u32 R, u32 slot) {
    const u32 T = e.local(0x14);
    e.w32(slot, T);                                                              // exe: mov [esp+40h], esp (= S-14h, bo dem T)
    call_v(e, ::game::exe::fn::saved::data, s, {T});                                                 // SEntity_GetSavedEntityLuaData
    call_v(e, ::game::exe::fn::script::BSP_LuaReader_Construct, R, {e.r32(T), e.r32(T + 4), e.r32(T + 8), e.r32(T + 0xC), e.r32(T + 0x10)});
}
#if defined(_M_IX86)
__declspec(noinline) inline void saved_lua_reader(Game32Env&, u32 s, u32 R, u32) {
    __asm {
        push esi
        push edi
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        mov esi, s
        mov edi, R
        sub esp, 0x14
        mov eax, esp
        push eax
        mov ecx, esi
        mov eax, 0x9238A0
        call eax                 // ret 4 -> ESP = LuaObject
        mov ecx, edi
        mov eax, 0x4425C0
        call eax                 // ret 14h
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 128
        pop edi
        pop esi
    }
}
#endif

// Khoi "neu byte +C8h == 0: dung ma tran the gioi +CCh" (exe lap 3 lan y het; tmp = bien cuc bo 40h).
template <class E> void ensure_world(E& e, u32 s, u32 tmp) {
    if (e.r8(s + 0xC8) != 0) return;
    if (e.r32(s + 0x3C)) call_v(e, ::game::exe::fn::entity::refreshWorld, e.r32(s + 0x3C), {});            // EntityPose_RefreshWorld(parent)
    const u32 par = e.r32(s + 0x3C);
    u32 src;
    if (par) src = call_i(e, ::game::exe::fn::ship::multiplied, s + 0x74, {tmp, par + 0xCC});           // Matrix_Multiply4x4 -> eax
    else src = s + 0x74;
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0xCC, {src});                                       // Matrix_Copy4x4X87
    e.w8(s + 0xC8, 1);
    e.w8(s + 0x10C, 0);
}
}  // namespace p6b81f980

// =====================================================================================================================
// 0081F980 BSP_ShipUnit_BindSectionPoints_Provisional thiscall(self) ret 0 (void). self = ShipUnit. Thu tu nhu exe:
//  95E5B0 ReadCommonLuaProperties; +9F8/+9FC = 1.0; box = [[+538]+50h]: +9CC = 2*max(-box[28h], box[34h]),
//  +9C8 = 2*max(-box[30h], box[3Ch]) (fcompi + jbe: NaN -> lay so dau).
//  +C0 (save data) kieu 3: LuaReader (9238A0 + 4425C0 theo gia tri 14h) doc cac truong (D095B8 ...), vt[10h] (D0956C ->
//    +115C), 6 int (+1134), 40 muc x 18h (kieu 5 +BD8, float +BE8, float +BE4, khoa D094F8/D094EC), 3 bo doc con
//    (vt[4]/vt[8]): WeaponDirector(+738) 8367F0, (+73C) 9D5DF0, LeakManager(+10D4) 74EDC0; huy reader inline
//    (vt CE44FC, B67700 tung LuaObject 14h, _free).
//  kieu 1: ScenePropertyBag_Find(D098B8) -> SetThrottleImmediate(int->float hoac float); kieu 2: vt[5Ch](8) ->
//    SetDepthLevel(+124), vt[1BCh](+120) neu >= 0; kieu 1/2 -> SetTorpedoStock([[+538]+7A0h]).
//  812310/8123A0/812430/8124C0 (st0) -> +103C..+1048; B85200 mau khuech tan (edx = chuoi "CEB6BC", mau 0.5,0.5,0.5,1);
//  ApplyCamo(+115C) neu != 0; RefreshFirepowerRatios; ma tran the gioi (+CC); +1050 = atan2(m[20h], m[28h]);
//  RepairZoneSlot_Load(self, +30, +C0); PoseHistoryRing_Fill(+FC, +1050).
//  3 diem +A68/+A78/+A88 (co +A74/+A84/+A94 = 0) lay tu bien cuc bo CHUA KHOI TAO cua exe (S+34h, rac stack; co = 0
//  nen vo hai) - port lay tu khung cuc bo da xoa 0. Sau do duyet [[+360]+160h]: vector (+40 dau, +44 cuoi) cac con
//  tro luoi, moi luoi mang phan tu 2Ch (+C dau, +10 cuoi): kieu 8 -> +A68 (+A74=1), kieu 6 -> +A78, kieu 5 -> +A88
//  (723030 RootBoxCentre). Kiem iterator (_invalid_parameter BF6713) giu nguyen, goi qua exe, sau do chay tiep.
// Bien cuc bo mo phong khung exe: S = esp sau prologue (S+10h, S+14h reader/mau, S+28h, S+2Ch chuoi, S+34h, S+44h,
// S+48h, S+54h, S+94h). Truoc vt[10h] exe de con tro stack (esp) o S+10h; port ghi S-18h nhu exe.
template <class E>
void ship_bind_section_points(E& e, u32 s) {
    using namespace p6b81f980;
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x100);
    const u32 S = F + 0x20;
    for (u32 o = 0; o < 0x100; o += 4) e.w32(F + o, 0);
    const u32 R = S + 0x14;                 // LuaReader (vt, ?, dau, cuoi mang LuaObject 14h)

    call_v(e, ::game::exe::fn::planes::readUnitProperties, s, {});
    e.w32(s + 0x9F8, 0x3F800000u);
    e.w32(s + 0x9FC, 0x3F800000u);
    {
        const u32 box = e.r32(e.r32(s + 0x538) + 0x50);
        const float a = fbits(x87copy(e.r32(box + 0x28)) ^ 0x80000000u);
        const float b = fbits(x87copy(e.r32(box + 0x34)));
        const float v1 = (b > a) ? b : a;
        e.wf(s + 0x9CC, (float)((double)v1 * 2.0));
        const u32 cb = x87copy(e.r32(box + 0x30)) ^ 0x80000000u;
        e.w32(S + 0x28, cb);
        const float c = fbits(cb);
        const float d = fbits(x87copy(e.r32(box + 0x3C)));
        const float v2 = (d > c) ? d : c;
        e.wf(S + 0x10, v2);
        e.wf(s + 0x9C8, (float)((double)v2 * 2.0));
    }

    const u32 sd = e.r32(s + 0xC0);
    if (sd) {
        if (e.r32(sd + 4) == 3) {
            saved_lua_reader(e, s, R, S + 0x2C);
            call_v(e, kEnterKey, R, {0u, ::game::exe::var::text::ship});
            call_v(e, kReadFieldDef, R, {0u, ::game::exe::var::text::sinkTime, 2u, s + 0x828, 2u, 0u});
            // def bool: exe chi ghi byte thap (= 0); 3 byte cao la o stack cua lan goi truoc (= 0.0f) -> 0
            call_v(e, kReadFieldDef, R, {0u, ::game::exe::var::text::steeringJam, 3u, s + 0x9E4, 3u, 0u});
            call_v(e, kReadFieldDef, R, {0u, ::game::exe::var::text::engineJam, 3u, s + 0x9E5, 3u, 0u});
            call_v(e, kReadFieldDef, R, {0u, ::game::exe::var::text::turnEfficiency, 2u, s + 0x9DC, 2u, 0x3F800000u});
            call_v(e, kReadFieldDef, R, {0u, ::game::exe::var::text::thrustMod, 2u, s + 0x9D8, 2u, 0x3F800000u});
            e.w32(S + 0x10, S - 0x18);                                            // exe: mov [esp+28h], esp
            call_v(e, vfn(e, R, 0x10), R, {0u, ::game::exe::var::text::camoColor, 1u, S + 0x10});
            e.w32(s + 0x115C, e.r32(S + 0x10));
            call_v(e, kReadField, R, {0u, ::game::exe::var::text::camoColorGun, 8u, s + 0x1160});
            call_v(e, kReadField, R, {0u, ::game::exe::var::text::torpedoStock, 1u, s + 0x104C});
            call_v(e, kReadField, R, {0u, ::game::exe::var::text::thrust, 2u, S + 0x28});
            call_v(e, ::game::exe::fn::planes::BSP_UnitOrderRing_SetThrottleImmediate, s + 0x838, {x87copy(e.r32(S + 0x28))});           // UnitOrderRing_SetThrottleImmediate
            call_v(e, kReadField, R, {0u, ::game::exe::var::text::spd, 2u, S + 0x44});
            call_v(e, ::game::exe::fn::other::BSP_UnitController_SetAxialSpeed, e.r32(s + 0x1018), {x87copy(e.r32(S + 0x44))});   // UnitController_SetAxialSpeed
            call_v(e, kReadField, R, {0u, ::game::exe::var::text::toTurn, 2u, S + 0x2C});
            call_v(e, ::game::exe::fn::ships::BSP_UnitOrderRing_SetRudderImmediate, s + 0x838, {x87copy(e.r32(S + 0x2C))});           // UnitOrderRing_SetRudderImmediate
            call_v(e, kReadField, R, {0u, ::game::exe::var::text::maxSpeed, 2u, s + 0x9C0});
            call_v(e, kReadField, R, {0u, ::game::exe::var::text::shipYardLaunch, 1u, s + 0x1130});
            call_v(e, kEnterKey, R, {0u, ::game::exe::var::text::repairPreferences});
            for (u32 i = 0; i < 6; ++i) call_v(e, kReadField, R, {1u, i, 1u, s + 0x1134 + 4 * i});
            call_v(e, kLeaveKey, R, {});
            call_v(e, kReadField, R, {0u, ::game::exe::var::text::repairTimer, 2u, s + 0x114C});
            call_v(e, vfn(e, R, 4), R, {0u, ::game::exe::var::text::helmsmanControl});
            call_v(e, ::game::exe::fn::ships::BSP_HelmCommand_WriteThrustAndTurn, s + 0x9A0, {R});                                  // HelmCommand_WriteThrustAndTurn
            call_v(e, vfn(e, R, 8), R, {});
            if (call_i(e, kHasKey, R, {0u, ::game::exe::var::text::formaciosGenya}) & 0xFFu) {
                call_v(e, kEnterKey, R, {0u, ::game::exe::var::text::formaciosGenya});
                call_v(e, kEnterKey, R, {0u, ::game::exe::var::text::pathstuff});
                for (u32 i = 0; i < 0x28; ++i) {
                    const u32 p = s + 0xBE8 + 0x18 * i;
                    call_v(e, kEnterKey, R, {1u, i});
                    call_v(e, kReadField, R, {0u, ::game::exe::var::text::point, 5u, p - 0x10});
                    call_v(e, kReadField, R, {0u, ::game::exe::var::text::dist, 2u, p});
                    call_v(e, kReadField, R, {0u, ::game::exe::var::text::dir, 2u, p - 4});
                    call_v(e, kLeaveKey, R, {});
                }
                call_v(e, kLeaveKey, R, {});
                call_v(e, kReadField, R, {0u, ::game::exe::var::text::actpoint, 1u, s + 0xF98});
                call_v(e, kLeaveKey, R, {});
            }
            u32 w = e.r32(s + 0x738);
            call_v(e, vfn(e, R, 4), R, {0u, ::game::exe::var::text::gameUnit});
            call_v(e, ::game::exe::fn::weapons::BSP_WeaponDirector_VisitState, w, {R});                                          // WeaponDirector_VisitState
            call_v(e, vfn(e, R, 8), R, {});
            w = e.r32(s + 0x73C);
            call_v(e, vfn(e, R, 4), R, {0u, ::game::exe::var::text::navigatorParams});
            call_v(e, ::game::exe::fn::ships::fn_9D5DF0, w, {R});
            call_v(e, vfn(e, R, 8), R, {});
            call_v(e, vfn(e, R, 4), R, {0u, ::game::exe::var::text::leakManager});
            call_v(e, ::game::exe::fn::other::BSP_LeakManager_ReadZones, s + 0x10D4, {R});                                 // LeakManager_ReadZones
            call_v(e, vfn(e, R, 8), R, {});
            call_v(e, kLeaveKey, R, {});
            // huy LuaReader (inline trong exe)
            e.w32(R, ::game::exe::vtable::LuaReader);
            u32 it = e.r32(R + 8);
            if (it) {
                const u32 end = e.r32(R + 0xC);
                for (; it != end; it += 0x14) call_v(e, ::game::exe::fn::lua::end, it, {});      // LuaObject_Destruct
                call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {e.r32(R + 8)});                           // _free (cdecl)
            }
        } else {
            const u32 k = e.r32(sd + 4);
            bool torp = false;
            if (k == 1) {
                const u32 r = call_i(e, ::game::exe::fn::scenePropertyBag::find, e.r32(sd + 8), {::game::exe::var::text::StartThrust});    // ScenePropertyBag_Find
                if (r) {
                    const u32 v = e.r32(r + 4) == 0 ? bitsf((float)(i32)e.r32(r + 0xC)) : e.r32(r + 0xC);
                    call_v(e, ::game::exe::fn::planes::BSP_UnitOrderRing_SetThrottleImmediate, s + 0x838, {x87copy(v)});
                }
                torp = true;
            } else if (k == 2) {
                const u32 d = e.r32(sd + 8);
                if (call_i(e, vfn(e, s, 0x5C), s, {8u}) & 0xFFu)
                    call_v(e, ::game::exe::fn::shipAi::setDepthLevel, s, {e.r32(d + 0x124)});                   // SubmarineUnit_SetDepthLevel
                const u32 lv = e.r32(d + 0x120);
                if ((i32)lv >= 0) call_v(e, vfn(e, s, 0x1BC), s, {lv});
                torp = true;
            }
            if (torp) call_v(e, ::game::exe::fn::unitInstance::setTorpedoStock, s, {e.r32(e.r32(s + 0x538) + 0x7A0)});   // UnitInstance_SetTorpedoStock
        }
    }

    // 8201BD
    e.wf(s + 0x103C, (float)call_d(e, ::game::exe::fn::other::BSP_Unit_TotalArtilleryBarrels, s, {}));                         // Unit_TotalArtilleryBarrels
    e.wf(s + 0x1040, (float)call_d(e, ::game::exe::fn::other::BSP_Unit_TotalAaBarrels, s, {}));                         // Unit_TotalAaBarrels
    e.wf(s + 0x1044, (float)call_d(e, ::game::exe::fn::weapons::BSP_Unit_TotalTorpedoBarrels, s, {}));                         // Unit_TotalTorpedoBarrels
    e.wf(s + 0x1048, (float)call_d(e, ::game::exe::fn::other::BSP_Unit_TotalDepthChargeBarrels, s, {}));                         // Unit_TotalDepthChargeBarrels
    const u32 str = S + 0x2C;               // NativeString {len, ptr}
    e.w32(str, 0);
    e.w32(str + 4, 0);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, str, {3u, 1u});                                           // NativeString_Resize
    if (e.r32(str + 4)) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(str + 4), ::game::exe::var::text::gun, e.r32(str) + 1u});   // memcpy (cdecl)
    e.w32(S + 0x14, 0x3F000000u);
    e.w32(S + 0x18, 0x3F000000u);
    e.w32(S + 0x1C, 0x3F000000u);
    e.w32(S + 0x20, 0x3F800000u);
    {
        const u32 r = e.r32(s + 0x360);
        const u32 m = r ? e.r32(r + 0x160) : 0u;
        const u32 arg[1] = {S + 0x14};
        e.call(::game::exe::fn::models::BSP_Model_GetDiffuseColorByEffect_Provisional, e.r32(m + 0xC), arg, 1, RET_VOID, str);                 // Model_GetDiffuseColorByEffect, edx = chuoi
    }
    if (e.r32(str + 4)) {
        const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});                              // SizedStoragePool_GetSingleton
        call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {e.r32(str + 4), e.r32(str) + 1u, 1u});       // ReturnBlock
    }
    if (e.r32(s + 0x115C)) call_v(e, ::game::exe::fn::other::BSP_UnitInstance_ApplyCamo, s, {e.r32(s + 0x115C)});           // UnitInstance_ApplyCamo
    call_v(e, ::game::exe::fn::unit::refreshFirepowerRatios, s, {});                                                   // Unit_RefreshFirepowerRatios
    const u32 W = s + 0xCC;
    ensure_world(e, s, S + 0x94);
    ensure_world(e, s, S + 0x54);
    {
        // _CIatan2(st1 = m[20h], st0 = m[28h]); fstp float -> S+2Ch -> +1050h
        const float h = (float)std::atan2((double)e.rf(W + 0x20), (double)e.rf(W + 0x28));
        e.wf(S + 0x2C, h);
        e.wf(s + 0x1050, h);
    }
    call_v(e, ::game::exe::fn::other::BSP_UnitRepairZoneSlot_Load, s + 0x72C, {s, e.r32(s + 0x30), e.r32(s + 0xC0)});      // UnitRepairZoneSlot_Load
    ensure_world(e, s, S + 0x54);
    call_v(e, ::game::exe::fn::other::BSP_UnitPoseHistoryRing_Fill, s + 0xBD0, {s + 0xFC, x87copy(e.r32(s + 0x1050))});      // UnitPoseHistoryRing_Fill
    for (u32 j = 0; j < 3; ++j) {
        const u32 o = 0xA68 + 0x10 * j;
        for (u32 q = 0; q < 3; ++q) e.w32(s + o + 4 * q, e.r32(S + 0x34 + 4 * q));
        e.w8(s + o + 0xC, 0);
    }

    // 82048F: duyet luoi cua model
    const u32 mr = e.r32(s + 0x360);
    const u32 md = mr ? e.r32(mr + 0x160) : 0u;
    if (md) {
        const u32 C = md + 0x3C;            // vector con tro luoi: +4 dau, +8 cuoi
        u32 it = e.r32(md + 0x40);
        if (it > e.r32(md + 0x44)) invalid_param(e);
        for (;;) {
            const u32 end = e.r32(C + 8);
            if (e.r32(C + 4) > end) invalid_param(e);
            if (C == 0) invalid_param(e);
            if (it == end) break;
            if (C == 0) invalid_param(e);
            if (it >= e.r32(C + 8)) invalid_param(e);
            const u32 g = e.r32(it);
            if (g) {
                auto cnt = [&]() -> u32 { return (u32)((i32)(e.r32(g + 0x10) - e.r32(g + 0xC)) / 0x2C); };
                u32 i = 0, off = 0;
                for (;;) {
                    if (e.r32(g + 0xC) == 0) break;
                    if (i >= cnt()) break;
                    if (e.r32(g + 0xC) == 0 || i >= cnt()) invalid_param(e);
                    const u32 typ = e.r32(e.r32(g + 0xC) + off + 4);
                    u32 dst = 0, tmp = 0;
                    if (typ == 8) { dst = 0xA68; tmp = S + 0x48; }
                    else if (typ == 5) { dst = 0xA88; tmp = S + 0x14; }
                    else if (typ == 6) { dst = 0xA78; tmp = S + 0x34; }
                    if (dst) {
                        if (e.r32(g + 0xC) == 0 || i >= cnt()) invalid_param(e);
                        const u32 p = call_i(e, ::game::exe::fn::models::BSP_GeomMeshElement_RootBoxCentre, e.r32(g + 0xC) + off, {tmp});   // GeomMeshElement_RootBoxCentre
                        for (u32 q = 0; q < 3; ++q) e.w32(s + dst + 4 * q, e.r32(p + 4 * q));
                        e.w8(s + dst + 0xC, 1);
                    }
                    ++i;
                    off += 0x2C;
                }
            }
            if (it >= e.r32(C + 8)) invalid_param(e);
            it += 8;
        }
    }
    e.local_release(mk);
}

template <class E>
int dispatch6_b81f980(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    (void)e; (void)self; (void)eax; (void)st0; (void)A; (void)F;
    switch (fn) {
    case ::game::exe::fn::ship::bindSectionPoints: ship_bind_section_points(e, self); return 0;
    default: return 1;
    }
}

}  // namespace phy
