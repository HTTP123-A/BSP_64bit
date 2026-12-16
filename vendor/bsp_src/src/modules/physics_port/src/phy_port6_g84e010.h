// phy_port6_g84e010.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
//   0084E010 BSP_PlaneSquadronCommandBlock_Step()            thiscall ret 0 (SEH, khung 54h)
//   009D8CE0 BSP_ShipAi_PredictTrackCrossing(tgt, other)     thiscall ret 8 (x87, lam tron theo pc_mode)
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {
namespace p6g84e010 {

inline double xr(double v) { return pc_mode() == PC24 ? (double)(float)v : v; }   // 1 phep x87 theo PC luong goi

// 415510 BSP_Math_MinFloatByRef / 415550 MaxFloatByRef (inline): a = *ecx, b = *edx (fld/fstp float -> x87copy).
inline u32 min_ref(u32 a, u32 b) { a = x87copy(a); b = x87copy(b); return fbits(b) > fbits(a) ? a : b; }
inline u32 max_ref(u32 a, u32 b) { a = x87copy(a); b = x87copy(b); return fbits(a) > fbits(b) ? a : b; }

enum : u32 {
    SlotCount = ::game::exe::fn::planes::countOrders, ResolveObject = ::game::exe::fn::crew::orderedTarget, RaiseStage = ::game::exe::fn::weapons::BSP_WeaponDirector_RaiseCommandStage, RaiseOverride = ::game::exe::fn::planes::raiseStage,
    RefreshWorld = ::game::exe::fn::entity::refreshWorld, OptVecGetOrDef = ::game::exe::fn::other::BSP_OptionalVector3_GetOrDefault, WorldPos = ::game::exe::fn::entity::worldPosition, VKindIs1Or2 = ::game::exe::fn::planes::isAttackOrder,
    GameTuning = ::game::exe::fn::settings::tuning, IsAiHeld = ::game::exe::fn::entity::isComputerPlayer, FollowStep = ::game::exe::fn::path::follow, StrAssign = ::game::exe::fn::other::BSP_NativeString_Assign, ReportCommand = ::game::exe::fn::missionScript::reportOrder,
    PoolGet = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, PoolReturn = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, ResolveRTB = ::game::exe::fn::planes::findWayHome, SendClear = ::game::exe::fn::planes::clearOrders, IssueCommand = ::game::exe::fn::planes::issueOrder,
    TargetFromEntity = ::game::exe::fn::planes::targetOfUnit, HeadingToDir = ::game::exe::fn::math::directionOf,
    CmdT68 = ::game::exe::var::ai::moveOrder, CmdT80 = ::game::exe::var::ai::followPath, CmdT88 = ::game::exe::var::ai::patrol, CmdT90 = ::game::exe::var::ai::returnToMap, CmdT98 = ::game::exe::var::returnToBaseOrder, CmdTA0 = ::game::exe::var::ship::moveCommand
};

}  // namespace p6g84e010

// =====================================================================================================================
// 0084E010 BSP_PlaneSquadronCommandBlock_Step() thiscall ret 0. self = WeaponDirector cua phi doi:
//   +38h (b[3Ch]), +48h stage, +50h override, +54h kieu lenh (con tro doi tuong kieu: E08F68/80/88/90/98/A0 hoac khac),
//   +58h CommandTarget, o lenh i: +54h+1Ch*i, +1A4h path cursor, +224h phi doi (p[3D0h] = may bay dan dau, [35Ch], b[368h],
//   b[369h]), b[228h].
// Khung exe -> Env.local(0x60) dat cung offset (F+1Ch = {x, z} cho 7ADD70, F+24h NativeString / Vector3 out,
// F+30h CommandTarget / CommandRecord tu 7F16D0, F+4Ch CommandTarget tu 465080).
// Ham con goi qua exe; inline: 415550 MaxFloatByRef, 71BFF0 CommandPathCursor(0) (= [1A4h] + 10h).
// Doi so 3 cua 7ADD70 = dword [esp+18h] cua exe: byte thap = co vt+0Ch cua [1A4h], 3 byte cao = rac con lai tren stack
// (float da ghi truoc do o nhanh khac, hoac rac chua khoi tao) -> port giu theo mo hinh (0 neu chua ghi), harness mask FF.
template <class E> void plane_squadron_cmd_block_step(E& e, u32 s) {
    using namespace p6g84e010;
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x64);   // 465080 writes 18h bytes at F + 4Ch
    u8 f11 = 0, f12 = 0, f13 = 0;
    u32 l18 = 0;
    auto plane = [&]() { return e.r32(e.r32(s + 0x224) + 0x3D0); };
    auto raise = [&](u32 k) { call_v(e, RaiseStage, s, {k}); };

    if (e.r32(s + 0x54) == 0 && plane() != 0) {
        if (call_i(e, SlotCount, s, {}) == 0) f11 = 1;
    }
    if (e.r32(s + 0x54) == CmdT68) {
        const u32 o = call_i(e, ResolveObject, s + 0x58, {});
        f12 = o == e.r32(s + 0x224) ? 1 : 0;
    }
    const u32 pl = plane();
    const bool al = pl != 0 && e.r8(pl + 0x184) != 0;
    bool blk = false;
    if (f12) {
        if (!al) raise(2); else blk = true;
    } else if (al) {
        blk = true;
    }
    if (blk && e.r32(s + 0x54) == CmdT68 && e.r8(s + 0x59) != 0 && e.r32(s + 0x48) == 0) {
        if (e.r8(pl + 0xC8) == 0) call_v(e, RefreshWorld, pl, {});
        const float px = fbits(x87copy(e.r32(pl + 0xFC)));     // [18h]
        const float pz = fbits(x87copy(e.r32(pl + 0x104)));    // [1Ch]
        const u32 v = call_i(e, OptVecGetOrDef, s + 0x58, {F + 0x24});
        const float ox = fbits(x87copy(e.r32(v))), oz = fbits(x87copy(e.r32(v + 8)));
        const float dx = (float)xr((double)px - ox);
        l18 = bitsf(dx);
        const float dz = (float)xr((double)pz - oz);
        const float d = (float)xr(xr((double)dz * dz) + xr((double)dx * dx));
        if (22500.0f > d) raise(1);
    }
    if (e.r32(s + 0x54) == CmdT88) raise(1);

    const u32 n = call_i(e, SlotCount, s, {});
    if ((i32)n > 1 && (i32)e.r32(s + 0x48) < 1) {
        const u32 c = e.r32(s + 0x54);
        const u32 t = call_i(e, vfn(e, c, 0xC), c, {});
        if (t != 1 && t != 2) {
            const u32 m = n - 1;
            const u32 ty = e.r32(s + 0x1C * (m + 3));
            if (ty) {
                const u32 t2 = call_i(e, vfn(e, ty, 0xC), ty, {});
                if (t2 == 1 || t2 == 2 || ty == CmdT68) {
                    const u32 o = call_i(e, ResolveObject, s + 0x58 + 0x1C * m, {});
                    if (o) {
                        const u32 p = call_i(e, WorldPos, o, {});
                        const float ax = fbits(x87copy(e.r32(p))), az = fbits(x87copy(e.r32(p + 8)));
                        const u32 q = call_i(e, WorldPos, plane(), {});
                        const float bx = fbits(x87copy(e.r32(q))), bz = fbits(x87copy(e.r32(q + 8)));
                        l18 = bitsf(bz);
                        const float dx = (float)xr((double)bx - ax);
                        const float dz = (float)xr((double)bz - az);
                        const float d = (float)xr(xr((double)dz * dz) + xr((double)dx * dx));
                        const bool k = (call_i(e, VKindIs1Or2, ty, {}) & 0xFF) != 0;
                        const u32 tn = call_i(e, GameTuning, 0, {});
                        const float r = k ? fbits(x87copy(e.r32(tn + 0x594)))
                                          : (float)xr((double)e.rf(tn + 0x594) * 0.69999998807907104);
                        if (xr((double)r * r) > d) raise(2);
                    }
                }
            }
        }
    }

    if ((i32)e.r32(s + 0x48) < 2 && e.r32(s + 0x54) == CmdT80 && e.r32(s + 0x1A4) != 0) {
        const u32 ac = e.r32(e.r32(s + 0x224) + 0x35C);
        const float l24 = (float)xr((double)e.rf(ac + 0x26C) * 1.2000000476837158);
        const u32 tn = call_i(e, GameTuning, 0, {});
        u32 rad = max_ref(bitsf(l24), e.r32(tn + 0x370));     // [14h]
        const u32 p1 = plane();
        const u32 slot = e.r32(p1 + 0x1AC);
        if (slot != 8 && (call_i(e, IsAiHeld, p1, {slot}) & 0xFF) == 0)
            rad = bitsf((float)xr((double)fbits(rad) * 1.5));
        const u32 ed = e.r32(s + 0x224);
        if (e.r8(ed + 0xC8) == 0) call_v(e, RefreshWorld, ed, {});
        const u32 c1a4 = e.r32(s + 0x1A4);
        e.w32(F + 0x1C, e.r32(ed + 0xFC));
        e.w32(F + 0x20, e.r32(ed + 0x104));
        u8 flag = 0;
        if (c1a4) flag = (call_i(e, vfn(e, c1a4, 0xC), c1a4, {}) & 0xFF) != 0 ? 1 : 0;
        l18 = (l18 & 0xFFFFFF00u) | flag;
        const u32 p2 = plane();
        const float val = (float)call_d(e, vfn(e, p2, 0x50), p2, {});
        const u32 cur = e.r32(s + 0x1A4) + 0x10;               // 71BFF0(0) inline: [1A4h] (!= 0) + 10h
        const u32 ok = call_i(e, FollowStep, cur, {F + 0x1C, x87copy(rad), l18, bitsf(val), ::game::exe::floatBits(0.4f), 0});
        if (ok & 0xFF) {
            raise(2);
            call_v(e, StrAssign, F + 0x24, {::game::exe::var::text::finished});
            e.w32(F + 0x38, e.r32(::game::exe::var::nowhere));
            e.w32(F + 0x3C, e.r32(::game::exe::var::data::data_F87578));
            e.w32(F + 0x40, e.r32(::game::exe::var::data::data_F8757C));
            e.w16(F + 0x30, 0);
            e.w32(F + 0x34, 0);
            e.w8(F + 0x30, 0);
            e.w16(F + 0x32, 0);
            e.w32(F + 0x44, 0);
            call_v(e, ReportCommand, e.r32(::game::exe::var::missionEvents), {e.r32(s + 0x224), F + 0x30, CmdT80, F + 0x24});
            const u32 sp = e.r32(F + 0x28);
            if (sp) {
                const u32 len = e.r32(F + 0x24) + 1;
                const u32 pool = call_i(e, PoolGet, 0, {});
                call_v(e, PoolReturn, pool, {sp, len, 1});
            }
        }
    }

    if (e.r32(s + 0x48) == 1) {
        if ((i32)call_i(e, SlotCount, s, {}) > 1) {
            raise(2);
        } else {
            const u32 p = plane();
            if (p && e.r8(p + 0x184) && !f12) raise(2);
        }
    }
    if (e.r32(s + 0x50) == 1) call_v(e, RaiseOverride, s, {2});
    if (e.r32(s + 0x48) == 2) {
        if ((i32)call_i(e, SlotCount, s, {}) <= 1) {
            const u32 t = e.r32(s + 0x54);
            if (e.r8(e.r32(s + 0x38) + 0x3C) == 0 && t != CmdT90 && t != CmdT98 && t != CmdTA0) f11 = 1;
            else f13 = 1;
        }
    }
    if (e.r32(s + 0x50) == 2 && e.r8(e.r32(s + 0x38) + 0x3C) != 0) f13 = 1;

    bool at529;
    if (e.r8(e.r32(s + 0x224) + 0x369)) {
        at529 = true;
    } else if (f11) {
        at529 = false;
    } else {
        const u32 c = e.r32(s + 0x54);
        if (!c) {
            at529 = false;
        } else {
            const u32 t = call_i(e, vfn(e, c, 0xC), c, {});
            at529 = t == 1 || t == 2;
        }
    }
    bool to595;
    if (at529 && !f13) {
        if (!f11) { e.local_release(mk); return; }
        to595 = true;
    } else {
        const u32 c = e.r32(s + 0x224);
        if (e.r8(c + 0x369) && e.r8(::game::exe::var::ai::squadronsStayValue)) {
            to595 = true;
        } else if (e.r8(c + 0x368)) {
            to595 = true;
        } else {
            call_i(e, ResolveRTB, c, {F + 0x30});
            if (e.r32(F + 0x30) == 0) {
                to595 = true;
            } else {
                call_v(e, SendClear, s, {});
                call_v(e, IssueCommand, s, {e.r32(F + 0x30), F + 0x34});
                e.w8(s + 0x228, 1);
                e.local_release(mk);
                return;
            }
        }
    }
    if (to595) {
        const u32 cnt = call_i(e, SlotCount, s, {});
        const u32 lim = e.r32(s + 0x48) == 2 ? 1u : 0u;
        if ((i32)cnt <= (i32)lim) {
            const u32 t = call_i(e, TargetFromEntity, F + 0x4C, {e.r32(s + 0x224), 0});
            call_v(e, IssueCommand, s, {CmdT68, t});
        }
    }
    e.local_release(mk);
}

// =====================================================================================================================
// 009D8CE0 BSP_ShipAi_PredictTrackCrossing(tgt, other) thiscall ret 8. self = ShipAi (+14h tau, +20h/+24h vi tri x/z,
// +75h co, +88h dich, +8Ch trang thai 0/1/2); other = ShipAi khac (+14h tau, +20h/+24h, +88h dich).
// Ban ghi duong di cua tau: tau + A98h + [B40h]*54h (+40h, +44h huong, +48h). Huong -> (cos, sin) qua 6BC0C0 (goi exe).
// Tinh diem cat C cua duong di 'other' voi duong thang cua minh, so khoang cach so / sth (chieu len huong) voi ban kinh
// [9C8h]*2.5 (<= 400) -> trang thai 0/1/2; trang thai 2 -> dich = other[88h]. |d| <= 0.001 -> giu trang thai cu.
// Gia tri tren ngan x87 (khong FSTP) giu double o PC53; moi phep xr() theo pc_mode. 415510/415550 inline.
template <class E> void ship_ai_predict_track_crossing(E& e, u32 s, u32 a0, u32 o) {
    using namespace p6g84e010;
    auto fin = [&](u32 tgt) { e.w32(s + 0x88, tgt); e.w8(s + 0x75, 1); };
    if (o == 0 || a0 == 0) { e.w32(s + 0x8C, 0); fin(a0); return; }
    const u32 o88 = e.r32(o + 0x88);
    if (a0 == o88 || o88 == 0 || e.r8(e.r32(o + 0x14) + 0x5D) != 0) { e.w32(s + 0x8C, 0); fin(a0); return; }

    const u32 own = e.r32(s + 0x14);
    const u32 tr = own + e.r32(own + 0xB40) * 0x54u + 0xA98;
    const u32 hdg = x87copy(e.r32(tr + 0x44));
    const u32 oth = e.r32(o + 0x14);
    const u32 tro = oth + e.r32(oth + 0xB40) * 0x54u + 0xA98;
    const u32 mk = e.local_mark();
    const u32 U = e.local(8), V = e.local(8);
    const u32 pu = call_i(e, HeadingToDir, U, {hdg});
    const float ux = e.rf(pu), uy = e.rf(pu + 4);
    const u32 hdo = x87copy(e.r32(tro + 0x44));
    volatile float mz = -0.0f;
    const float nux = mz - ux;                                  // subss [D7A208] = -0.0
    const float Sx = e.rf(s + 0x20), Sz = e.rf(s + 0x24);
    const u32 own40 = e.r32(tr + 0x40), own48 = e.r32(tr + 0x48);
    const u32 pv = call_i(e, HeadingToDir, V, {hdo});
    const float vx = e.rf(pv), vy = e.rf(pv + 4);
    e.local_release(mk);
    const float Ox = fbits(x87copy(e.r32(o + 0x20))), Oz = fbits(x87copy(e.r32(o + 0x24)));
    const u32 oth40 = e.r32(tro + 0x40), oth48 = e.r32(tro + 0x48);

    const float dx = (float)xr((double)Ox - Sx);
    const float dz = (float)xr((double)Oz - Sz);
    const float c = (float)xr(xr((double)dz * nux) + xr((double)dx * uy));
    const u32 absc = bitsf(c) & 0x7FFFFFFFu;
    const float p1x = (float)xr((double)Ox + vx), p1z = (float)xr((double)Oz + vy);
    const float e1 = (float)xr((double)p1x - Sx), e2 = (float)xr((double)p1z - Sz);
    const float c1 = (float)xr(xr((double)e2 * nux) + xr((double)e1 * uy));
    const float d = (float)xr((double)c - c1);
    if (!(fbits(bitsf(d) & 0x7FFFFFFFu) > 0.001f)) { fin(a0); return; }
    const float t = (float)xr((double)c / d);
    const float tx = (float)xr((double)t * vx), tz = (float)xr((double)t * vy);
    const float Cx = (float)xr((double)tx + Ox), Cz = (float)xr((double)tz + Oz);
    const float g1 = (float)xr((double)Cx - Sx), g2 = (float)xr((double)Cz - Sz);
    const float so = (float)xr(xr((double)g2 * uy) + xr((double)g1 * ux));
    const float h1 = (float)xr((double)Cx - Ox), h2 = (float)xr((double)Cz - Oz);
    const float sth = (float)xr(xr((double)vy * h2) + xr((double)h1 * vx));

    const u32 m_oth = min_ref(bitsf((float)xr((double)e.rf(oth + 0x9C8) * 2.5)), bitsf(400.0f));
    const u32 r_own = x87copy(e.r32(own + 0x9C8));
    const u32 m_own = min_ref(bitsf((float)xr((double)fbits(r_own) * 2.5)), bitsf(400.0f));
    const float q = (float)xr((double)e.rf(oth + 0x9CC) * 4.0);

    u32 res = 0;
    bool doX = q > fbits(absc);
    if (!doX) doX = fbits(min_ref(m_oth, own40)) > so && fbits(min_ref(m_own, oth40)) > sth;
    if (doX) {
        const float k = (float)xr((double)fbits(r_own) / 1.7999999523162842);
        const u32 mx = max_ref(bitsf(100.0f), e.r32(oth + 0x9C8));
        bool toY = false;
        if (xr((double)fbits(mx) + sth) > fbits(x87copy(oth48))) {
            res = 1;
        } else if (so > 0.0f) {
            if (xr((double)k + so) > fbits(x87copy(own48))) res = 1;
            else toY = true;
        } else if (sth > 0.0f) {
            toY = true;
        }
        if (toY) {
            float l68 = so;
            if (e.r32(s + 0x8C) == 2) l68 = (float)xr((double)so - xr((double)k * 0.5));
            res = sth > l68 ? 2u : 1u;
        }
    }
    if (res != e.r32(s + 0x8C)) e.w32(s + 0x8C, res);
    fin(e.r32(s + 0x8C) == 2 ? e.r32(o + 0x88) : a0);
}

template <class E>
int dispatch6_g84e010(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    (void)e; (void)self; (void)eax; (void)st0; (void)A; (void)F;
    switch (fn) {
    case ::game::exe::fn::script::PlaneSquadronCommandBlock_Step: plane_squadron_cmd_block_step(e, self); return 0;
    case ::game::exe::fn::ships::BSP_ShipAi_PredictTrackCrossing: ship_ai_predict_track_crossing(e, self, A(0), A(1)); return 0;
    default: return 1;
    }
}

}  // namespace phy
