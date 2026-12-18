// port_ai_1211 lượt 5 (claude3, 11/12/2026): AI cluster ports, batch 17 (DummyTarget / misc).
// Translated from bsp_vanilla.exe machine code (work/asm5/<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b13.h"

namespace aip {

// copy the three "up" floats F8758C..F87594 into matrix row +10h..+18h (movss: bits kept)
template <class M> inline void b17_uprow(M& m, uint32_t mx) {
    m.w32(mx + 0x10, m.u32(::game::exe::var::data::data_F8758C));
    m.w32(mx + 0x14, m.u32(::game::exe::var::data::data_F87590));
    m.w32(mx + 0x18, m.u32(::game::exe::var::data::data_F87594));
}

// 00701460 BSP_DummyTarget_FixedStepTick: thiscall(this = vehicle+3E4h, float dt), RET 4, void.
// Respawn timer +9Ch, controller vt+24h(0, 0.0, 1), up row, BombProjectile tick 6E1300; when the timer ran past the
// class delay (+DCh / -+D8h of [-D0h]) and nothing owns it: property bag (ints CE8EE0/CE5804/CFC840/CF882C, vec3
// CFC85C), DummyTargetVehicle_Create 701170, bag ref (new 0Ch, 922E20) at +C0h, observer +A4h -> 700940.
template <class M> uint32_t dt_fixedtick_701460(M& m, uint32_t t, const uint32_t* a) {
    if (0.0f > m.f32(t + 0x9C)) {
        if (m.call(::game::exe::fn::entity::ancestor, t - 0x3E4, {1}) == 0) m.w32(t + 0x9C, m.u32(::game::exe::var::gameTime));
    }
    uint32_t c = m.u32(m.u32(t + 0x80) + 0xC);
    m.call(m.u32(m.u32(c) + 0x24), c, {0, 0, 1});            // (0, 0.0f, 1)
    uint32_t di = t - 0x370;
    b17_uprow(m, di);
    m.call(::game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, di);
    m.call(::game::exe::fn::bomb::step, t, {x87_pass(a[0])});
    if (m.u32(m.u32(::game::exe::var::theGame) + 0x1FE4) == 2) return 0;
    uint32_t bp = t - 0x3E4;
    if (m.call(::game::exe::fn::entity::ancestor, bp, {1}) != 0) return 0;
    if (m.u32(t + 0xB8) != 0) return 0;
    uint32_t cl = m.u32(t - 0xD0);
    double el = xm_sub(m, dq(m.u32(::game::exe::var::gameTime)), m.f32(t + 0x9C));
    if (!(el > (double)m.f32(cl + 0xDC))) return 0;
    if (!(-(double)m.f32(cl + 0xD8) > (double)m.f32(t - 0xC8))) return 0;
    uint32_t bag = m.local(0x114);
    m.call(::game::exe::fn::bag::make, bag, {0});
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameRace, m.u32(t - 0x38C)});
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameParty, m.u32(t - 0x390) == 0 ? 1u : 0u});
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::text::DummyObjectID, m.u32(t + 0xA0)});
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameOwnerPlayer, 8});
    m.call(::game::exe::fn::bag::addVector, bag, {::game::exe::var::text::Vel3D, x87_pass(m.u32(t - 0xCC)), x87_pass(m.u32(t - 0xC8)), x87_pass(m.u32(t - 0xC4))});
    uint32_t own = m.call(m.u32(m.u32(bp) + 0x10), bp);    // vt+10h(), args of 701170 already pushed
    uint32_t v = m.call(::game::exe::fn::ai::BSP_DummyTargetVehicle_Create, m.u32(m.u32(t - 0xD0) + 0xE0), {0, own, 0, di, bag});
    uint32_t nb = m.call(::game::exe::fn::crt::newMemory, 0, {0xC});
    uint32_t ref = nb ? m.call(::game::exe::fn::bag::keep, nb, {bag}) : 0;
    m.w32(v + 0xC0, ref);
    m.call(::game::exe::fn::ai::BSP_ObserverMember_SetTarget_00700940, t + 0xA4, {v});
    m.call(::game::exe::fn::bag::end, bag);
    return 0;
}

// 00701250 BSP_DummyTargetVehicle_HitOnTheFly: thiscall(vehicle, unused), RET 4 -> AL = 0.
// Under the mission entity lock (4C1570 +4, guard CE37FC: EnterCS + count +18h): self.Lua[CFD208] = true
// (NativeString len 0Bh), point effect from the world pose (868420 fastcall, EDX = [E188A8]+19ECh, smart pointer
// arg from [+538h]+140h by value), effect flag +9 = 1, Kill(2).
template <class M> uint32_t dtv_hitonthefly_701250(M& m, uint32_t t, const uint32_t*) {
    uint32_t lk = m.call(::game::exe::fn::unitLife::unitsLock, t);
    uint32_t cs = m.u32(lk + 4);
    if (cs) { m.call(m.u32(IAT_ENTERCS), 0, {cs}); m.w32(cs + 0x18, m.u32(cs + 0x18) + 1); }
    uint32_t str = m.local(8);                               // NativeString {len, buf}
    m.w32(str, 0);
    m.w32(str + 4, 0);
    m.call(::game::exe::fn::other::BSP_NativeString_Resize, str, {0xB, 1});
    uint32_t buf = m.u32(str + 4);
    if (buf) { uint32_t n1 = m.u32(str) + 1; m.call(::game::exe::fn::other::memcpy, n1, {buf, ::game::exe::var::text::HitOnTheFly, n1}); }
    uint32_t lo = m.local(0x14);                             // LuaObject (destroyed below, never moved)
    uint32_t o = m.call(::game::exe::fn::scriptArgs::thisTableOf, t, {lo});
    m.call(::game::exe::fn::lua::setBool, o, {str, 1});
    m.call(::game::exe::fn::lua::end, lo);
    buf = m.u32(str + 4);
    if (buf) {
        uint32_t n1 = m.u32(str) + 1;
        uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, n1);
        m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {buf, n1, 1});
    }
    if (m.u8(t + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, t);
    uint32_t one = m.u32(::game::exe::var::rdata::rdata_D7A24C);
    uint32_t mx = m.local(64);                               // identity rotation, translation = world pos
    for (uint32_t i = 0; i < 16; ++i) m.w32(mx + 4 * i, 0);
    m.w32(mx, one);
    m.w32(mx + 0x14, one);
    m.w32(mx + 0x28, one);
    m.w32(mx + 0x30, m.u32(t + 0xFC));
    m.w32(mx + 0x34, m.u32(t + 0x100));
    m.w32(mx + 0x38, m.u32(t + 0x104));
    m.w32(mx + 0x3C, one);
    uint32_t fx = m.u32(m.u32(::game::exe::var::theGame) + 0x19EC);
    uint32_t sp = m.u32(m.u32(t + 0x538) + 0x140);
    uint32_t slot = m.local(4);                              // smart pointer passed by value (refcount +4)
    m.w32(slot, 0);
    if (sp) { m.w32(slot, sp); m.call(m.u32(::game::exe::var::imports::interlockedIncrement), slot, {sp + 4}); }
    uint32_t out = m.local(4);
    uint32_t r = m.callr(::game::exe::fn::effect::startAtMatrix, out, fx, {m.u32(slot), mx, 0, 0});
    uint32_t e = m.u32(r);
    uint32_t h = m.u32(out);
    if (h) {
        if (m.call(m.u32(::game::exe::var::imports::interlockedDecrement), 0, {h + 4}) == 0) m.call(m.u32(m.u32(h)), h);
    }
    m.w8(e + 9, 1);
    m.call(::game::exe::fn::entity::remove, t, {2});
    if (cs) { m.w32(cs + 0x18, m.u32(cs + 0x18) - 1); m.call(m.u32(IAT_LEAVECS), 0, {cs}); }
    return 0;
}

// 00700660 BSP_DummyTargetVehicle_TickAdvance: thiscall(vehicle, float dt), RET 4, void.
// UnitGameObject tick 953CC0; ramp +420h += dt / cls+138h (set to [D7A24C] once >= 1); +428h -= dt * double CF9058;
// k = 1 - min(dt * ramp * cls+13Ch, 1) scales +424h/+428h/+42Ch; Kill(2) when [this-268h] < 0.
template <class M> uint32_t dtv_tickadvance_700660(M& m, uint32_t t, const uint32_t* a) {
    m.call(::game::exe::fn::ship::stepShip, t, {x87_pass(a[0])});
    double dt = dq(a[0]);
    uint32_t one = m.u32(::game::exe::var::rdata::rdata_D7A24C);
    float r0 = m.f32(t + 0x420);
    if (a3::bitsf(one) > r0) {
        uint32_t v = fst(xm_add(m, xm_div(m, dt, m.f32(m.u32(t + 0x228) + 0x138)), r0));
        m.w32(t + 0x420, v);
        if (a3::bitsf(v) >= 1.0f) m.w32(t + 0x420, one);
    }
    uint32_t c = m.u32(t + 0x228);
    double k = x87_reg(m, dt * m.f64(::game::exe::var::rdata::rdata_CF9058));
    m.w32(t + 0x428, fst(xr_sub(m, dq(m.u32(t + 0x428)), k)));
    uint32_t b = fst(xm_mul(m, xm_mul(m, dt, m.f32(t + 0x420)), m.f32(c + 0x13C)));
    uint32_t cb = a3::bitsf(b) > 1.0f ? one : b;
    uint32_t d = fst(xm_sub(m, 1.0, a3::bitsf(cb)));
    double dd = dq(d);
    m.w32(t + 0x424, fst(xr_mul(m, dq(m.u32(t + 0x424)), dd)));
    m.w32(t + 0x428, fst(xr_mul(m, dq(m.u32(t + 0x428)), dd)));
    m.w32(t + 0x42C, fst(xm_mul(m, dd, m.f32(t + 0x42C))));
    if (0.0f > m.f32(t - 0x268)) m.call(::game::exe::fn::entity::remove, t - 0x310, {2});
    return 0;
}

// 00700F70 BSP_DummyTargetVehicle_CommitPose: thiscall(vehicle, float dt), RET 4, void.
// Pose matrix (this-29Ch) = copy of +364h, up row, orthonormalize; position (this-26Ch..-264h) += velocity +424h..
// +42Ch * dt; pose flags +C8h/+10Ch of the entity (this-310h) cleared, scene children (+48h, next +44h) invalidated,
// entity vt+D8h().
template <class M> uint32_t dtv_commitpose_700f70(M& m, uint32_t t, const uint32_t* a) {
    uint32_t di = t - 0x29C;
    m.call(::game::exe::fn::other::BSP_Matrix_Copy4x4X87, di, {t + 0x364});
    b17_uprow(m, di);
    m.call(::game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, di);
    double dt = dq(a[0]);
    uint32_t v0 = fst(xr_mul(m, dq(m.u32(t + 0x424)), dt));
    uint32_t v1 = fst(xr_mul(m, dq(m.u32(t + 0x428)), dt));
    uint32_t v2 = fst(xm_mul(m, dt, m.f32(t + 0x42C)));
    m.w32(t - 0x26C, fst(xm_add(m, dq(m.u32(t - 0x26C)), a3::bitsf(v0))));
    m.w32(t - 0x268, fst(xm_add(m, dq(m.u32(t - 0x268)), a3::bitsf(v1))));
    m.w32(t - 0x264, fst(xm_add(m, dq(m.u32(t - 0x264)), a3::bitsf(v2))));
    uint32_t e = t - 0x310;
    uint32_t s = m.u32(e + 0x48);
    m.w8(e + 0xC8, 0);
    m.w8(e + 0x10C, 0);
    for (; s; s = m.u32(s + 0x44)) m.call(::game::exe::fn::entity::forgetWorld, s);
    m.call(m.u32(m.u32(e) + 0xD8), e);
    return 0;
}

// 00700B10 BSP_DummyTarget_RegisterInWorldLists: thiscall(entity), RET 0. Parent list 928560, then the side
// lists +30h, +210h, +234h, +240h of [this+30h] (UnitList_PushBack 484540).
template <class M> uint32_t dt_registerlists_700b10(M& m, uint32_t t, const uint32_t*) {
    m.call(::game::exe::fn::entity::enterWorld, t);
    static const uint32_t OFF[4] = {0x30, 0x210, 0x234, 0x240};
    for (uint32_t o : OFF) m.call(::game::exe::fn::list::append, m.u32(t + 0x30) + o, {t});
    return 0;
}

// 006CD550 BSP_AirOps_SlotStateFromSquadronCommand: thiscall(airops, slot, mode), RET 8 -> AL.
// Slot records +4Ch, 58h bytes {+4 used, +8 count, +28h squadron, +2Ch state, +4Ch ...}; carrier = [+7Ch]
// vt+114h() -> vt+18h() (both no stack args).
template <class M> uint32_t airops_slotstate_6cd550(M& m, uint32_t t, const uint32_t* a) {
    uint32_t c = m.u32(t + 0x7C);
    uint32_t h = m.call(m.u32(m.u32(c) + 0x114), c);
    if (h) h = m.call(m.u32(m.u32(h) + 0x18), h);
    uint32_t idx = a[0], mode = a[1];
    auto want = [&](uint32_t hit) -> uint32_t {
        uint32_t r = m.u32(t + 0x4C) + idx * 0x58;
        uint32_t k = m.u32(r + 0x2C);
        if (k == 1 || k == 5) {
            if ((int32_t)m.u32(r + 8) > 0) return hit;
        }
        return k == 4 ? hit : 2u;
    };
    uint32_t s = 0;
    if (mode == 0) s = want(3);
    else if (mode == 1) s = want(1);
    uint32_t r = m.u32(t + 0x4C) + idx * 0x58;
    if (m.u32(r + 4) == 0) return 0;
    if (s == 3 && h == 0) return 0;
    uint32_t k = m.u32(r + 0x2C);
    if (k == 5) return 1;
    if (k == 1 || k == 4) return s != 2 ? 1u : 0u;
    if (k == 2) {
        if (s == 2) return 1;
        return ((m.u32(r + 0x4C) == 0) != (h == 0)) ? 1u : 0u;
    }
    if (k == 3) {
        uint32_t sq = m.u32(r + 0x28);
        if (s == 2) return 1;
        if ((uint8_t)m.call(::game::exe::fn::ai::BSP_AirOps_SquadronTargetWithinRange, sq)) return s == 3 ? 1u : 0u;
        return s == 1 ? 1u : 0u;
    }
    return 0;
}

// 006C5050 BSP_AirOps_BuildLaunchSquadron: thiscall(airops, bool launch, -, classId, a3, int a4, unit* a5, a6),
// RET 1Ch -> EAX = squadron (0 when !launch and a squadron is already out, +38h).
// Property bag (class, a3, carrier vt+12Ch(), carrier +58h/+54h, a6 (9 -> carrier +188h), reference to the carrier by
// full path name, 7/1, float class+18Ch or 0, 0.0, a4 > 0, a5 +174h), carrier world matrix +CCh (y = random
// [CE3D08, CE3AE8] + tuning+210h when launching), CreatePlaneSquadronGen 4F0AD0 (ECX = class id, EDX = name),
// bag ref at +C0h; !launch: observer pair +24h (target +38h).
template <class M> uint32_t airops_buildlaunch_6c5050(M& m, uint32_t t, const uint32_t* a) {
    uint8_t launch = (uint8_t)a[0];
    if (!launch && m.u32(t + 0x38) != 0) return 0;
    uint32_t cid = a[2];
    uint32_t cls = m.call(::game::exe::fn::plane::classOf, cid);
    uint32_t name = m.u32(cls + 0x13C);
    if (!name) name = ::game::exe::var::planes::emptyText;
    uint32_t bag = m.local(0x114);
    m.call(::game::exe::fn::bag::make, bag, {0});
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameType, cid});
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameWingCount, a[3]});
    uint32_t e = m.u32(t + 0x7C);
    uint32_t v = m.call(m.u32(m.u32(e) + 0x12C), e);
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameSkill, v});
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameRace, m.u32(m.u32(t + 0x7C) + 0x58)});
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameParty, m.u32(m.u32(t + 0x7C) + 0x54)});
    uint32_t n = a[6];
    if (n == 9) n = m.u32(m.u32(t + 0x7C) + 0x188);
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameOwnerPlayer, n});
    uint32_t str = m.local(8);                               // NativeString written by 926420
    uint32_t sp = m.callr(::game::exe::fn::planes::pathOfUnit, str, m.u32(t + 0x7C), {});
    uint32_t p = m.u32(sp + 4);
    if (!p) p = ::game::exe::var::planes::emptyText;
    m.call(::game::exe::fn::planes::addReference, bag, {::game::exe::var::planes::nameHomeBase, p, m.u32(t + 0x7C), 0});
    uint32_t buf = m.u32(str + 4);
    if (buf) {
        uint32_t n1 = m.u32(str) + 1;
        uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, buf);
        m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {buf, n1, 1});
    }
    m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameState, launch ? 7u : 1u});
    uint32_t fv = launch ? m.u32(cls + 0x18C) : 0u;
    m.call(::game::exe::fn::bag::addFloat, bag, {::game::exe::var::planes::nameVelocity, x87_pass(fv)});
    m.call(::game::exe::fn::bag::addFloat, bag, {::game::exe::var::planes::nameInvincible, 0});
    if ((int32_t)a[4] > 0) m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameEquipment, a[4]});
    if (a[5]) m.call(::game::exe::fn::bag::addInt, bag, {::game::exe::var::planes::nameAutoAttack, m.u16(a[5] + 0x174)});
    uint32_t s = m.u32(t + 0x7C);
    if (m.u8(s + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, s);
    uint32_t mx = m.local(64);
    for (uint32_t i = 0; i < 16; ++i) m.w32(mx + 4 * i, m.u32(s + 0xCC + 4 * i));
    if (launch) {
        uint32_t tu = m.call(::game::exe::fn::settings::tuning, 0);                   // ECX = 0 after rep movsd
        float rv = m.callf(::game::exe::fn::random::between, 1, {x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3D08)), x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3AE8))});
        m.w32(mx + 0x34, fst(xm_add(m, (double)rv, m.f32(tu + 0x210))));
    }
    uint32_t sq = m.callr(::game::exe::fn::squadron::create, cid, name, {0, mx, bag, 0});
    uint32_t nb = m.call(::game::exe::fn::crt::newMemory, 0, {0xC});
    uint32_t ref = nb ? m.call(::game::exe::fn::bag::keep, nb, {bag}) : 0;
    m.w32(sq + 0xC0, ref);
    if (!launch) {
        uint32_t c = m.u32(t + 0x38);
        if (c != sq) {
            if (c) m.callr(::game::exe::fn::entity::watchEnds, c, t + 0x24, {});
            m.w32(t + 0x38, sq);
            m.callr(::game::exe::fn::entity::watch, sq, t + 0x24, {});
        }
    }
    m.call(::game::exe::fn::bag::end, bag);
    return sq;
}

// 007AB360 BSP_MParatrooper_UpdateChuteAndTarget: thiscall(this = trooper+3E4h, float dt), RET 4, void.
// Up row + orthonormalize; grounded (+74h == 0): reset +88h/+A8h, controller vt+24h(+B8h, 0.0, 1). Else timer +B0h
// += dt; state +B4h (== +B8h falling: height above ground <= +84h -> +C0h, chute +88h = [D7A24C]; == +C0h: landed
// flags +8Ch/+8Eh -> +C8h); target +A8h: same side -> Kill(2), hostile -> vt+1ACh((x - target+368h) * dt) when > 0;
// always vt+19Ch(cls+5Ch * dt).
template <class M> uint32_t para_update_7ab360(M& m, uint32_t t, const uint32_t* a) {
    uint32_t c = t - 0x370;
    b17_uprow(m, c);
    m.call(::game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, c);
    float dt = a3::bitsf(a[0]);                              // memory operand of fadd/fmul
    if (m.u8(t + 0x74) == 0) {
        uint32_t o = m.u32(t + 0x80);
        m.w32(t + 0x88, 0);
        m.w32(t + 0xA8, 0);
        if (!o) return 0;
        uint32_t x = m.u32(o + 0xC);
        if (!x) return 0;
        uint32_t b8 = m.u32(t + 0xB8);
        m.call(m.u32(m.u32(x) + 0x24), x, {b8, 0, 1});
        return 0;
    }
    uint32_t st = m.u32(t + 0xB4);
    bool fall = st == m.u32(t + 0xB8);
    m.w32(t + 0xB0, fst(xm_add(m, dq(m.u32(t + 0xB0)), dt)));
    if (fall) {
        uint32_t e = t - 0x3E4;
        if (m.u8(t - 0x31C) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
        uint32_t L = m.local(4);
        m.call(::game::exe::fn::planes::groundHeight, m.u32(m.u32(::game::exe::var::theGame) + 0x19CC), {e + 0xFC, L});
        if (0.0f > m.f32(L)) m.w32(L, 0);
        if (m.u8(e + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
        double h = xm_sub(m, dq(m.u32(e + 0x100)), m.f32(L));
        if ((double)m.f32(t + 0x84) >= h) {
            uint32_t c0 = m.u32(t + 0xC0);
            m.w32(t + 0xD0, 0);
            m.w32(t + 0xB4, c0);
            m.w32(t + 0x88, m.u32(::game::exe::var::rdata::rdata_D7A24C));
        }
    } else if (st == m.u32(t + 0xC0)) {
        if (m.u8(t + 0x8C) != 0 || m.u8(t + 0x8E) != 0) {
            m.w32(t + 0xB4, m.u32(t + 0xC8));
            m.w32(t + 0xD0, 0);
        }
    }
    if (m.u32(m.u32(::game::exe::var::theGame) + 0x1FE4) != 2) {
        uint32_t tg = m.u32(t + 0xA8);
        if (tg) {
            uint32_t ps = m.u32(tg + 0x54), my = m.u32(t - 0x390);
            if (ps == my) {
                m.call(::game::exe::fn::entity::remove, t - 0x3E4, {2});
            } else if (m.callr(::game::exe::fn::entity::areHostile, my, ps, {}) == 1) {
                uint32_t tg2 = m.u32(t + 0xA8);
                uint32_t dx = fst(xm_sub(m, dq(m.u32(m.u32(t - 0xD0) + 0xFC)), m.f32(tg2 + 0x368)));
                if (a3::bitsf(dx) > 0.0f) {
                    uint32_t v = fst(xm_mul(m, dq(dx), dt));
                    m.call(m.u32(m.u32(tg2) + 0x1AC), tg2, {x87_pass(v)});
                }
            }
        }
    }
    uint32_t v2 = fst(xm_mul(m, dq(m.u32(m.u32(t - 0xD0) + 0x5C)), dt));
    uint32_t e = t - 0x3E4;
    m.call(m.u32(m.u32(e) + 0x19C), e, {x87_pass(v2)});
    return 0;
}

// 0093C520 BSP_RepairTask_RepairFailures: thiscall(task, float dt), RET 4, void.
// Rate = 0 (+46h == 0) / settings+3D0h (+24h == 1) / [D7A24C], times modifier product 8E6430(3, unit) when the
// modifier system [F88C30] is on. Failure records (vector +14h, 10h bytes {id, NativeString +4, time +0Ch}): time -=
// rate * dt; done (<= 0): unit vt+19Ch(&rec.name, 0), message 9Bh {D03400, +20h = id} routed 77C2A0(&msg, 7, 0),
// record = last (id, string via 41DD40 + memcpy, time), resize 93BA80(count - 1, default rec by value).
template <class M> uint32_t repair_failures_93c520(M& m, uint32_t t, const uint32_t* a) {
    uint32_t rate;
    if (m.u8(t + 0x46) == 0) rate = 0;
    else if (m.u32(t + 0x24) == 1) rate = m.u32(m.call(::game::exe::fn::settings::get, t) + 0x3D0);
    else rate = m.u32(::game::exe::var::rdata::rdata_D7A24C);
    uint32_t g = m.u32(::game::exe::var::modifiers);
    if (g) {
        uint32_t u = m.u32(t);
        uint32_t p;
        if (m.u8(::game::exe::var::modifiersOn) != 0 && m.u32(g + 0xAC) != 0) p = x87_pass(a3::fbits(m.callf(::game::exe::fn::sea::modifierProduct, g, {3, u})));
        else p = m.u32(::game::exe::var::rdata::rdata_D7A24C);
        rate = fst(xm_mul(m, dq(p), a3::bitsf(rate)));
    }
    float dt = a3::bitsf(a[0]);
    uint32_t v = t + 0x14;
    uint32_t i = 0, off = 0;
    for (;;) {
        uint32_t f = m.u32(v + 4);
        if (!f) break;
        if (i >= (uint32_t)((int32_t)(m.u32(v + 8) - f) >> 4)) break;   // the second bounds check is the same test
        uint32_t r = m.u32(v + 4) + off;
        double dec = xm_mul(m, dq(rate), dt);
        uint32_t nv = fst(xr_sub(m, dq(m.u32(r + 0xC)), dec));
        m.w32(r + 0xC, nv);
        if (!(a3::bitsf(nv) <= 0.0f)) { ++i; off += 0x10; continue; }
        uint32_t u = m.u32(t);
        m.call(m.u32(m.u32(u) + 0x19C), u, {r + 4, 0});
        uint32_t id = m.u32(r);
        uint32_t msg = m.local(0x2C);
        m.call(::game::exe::fn::message::construct, msg, {0x9B});
        w16(m, msg + 0x18, 0);
        m.w8(msg + 0x1A, 0);
        m.w32(msg + 4, 1);
        m.w8(msg + 0x1C, 0);
        m.w32(msg, ::game::exe::vtable::RepairOverMessage);
        m.w32(msg + 0x20, id);
        m.w32(msg + 0x24, 0);
        m.w8(msg + 0x28, 0);
        m.call(::game::exe::fn::message::sendToHost, m.u32(t), {msg, 7, 0});
        m.w32(msg, ::game::exe::vtable::Message);                                // inline ~SessionMessage (base vtable)
        uint32_t last = m.u32(v + 8);
        if (m.u32(v + 4) > last) m.call(CRT_INVPARAM, 0);
        uint32_t lp = last - 0x10;
        if (lp > m.u32(v + 8) || lp < m.u32(v + 4)) m.call(CRT_INVPARAM, 0);
        if (lp >= m.u32(v + 8)) m.call(CRT_INVPARAM, 0);
        m.w32(r, m.u32(lp));
        uint32_t sp = lp + 4;
        if (r + 4 != sp) {
            m.call(::game::exe::fn::other::BSP_NativeString_Resize, r + 4, {m.u32(sp), 1});
            if (m.u32(sp) != 0) m.call(::game::exe::fn::other::memcpy, m.u32(r + 4), {m.u32(r + 8), m.u32(sp + 4), m.u32(r + 4)});
        }
        m.w32(r + 0xC, x87_pass(m.u32(lp + 0xC)));
        uint32_t f2 = m.u32(v + 4);
        uint32_t cnt = f2 ? (uint32_t)((int32_t)(m.u32(v + 8) - f2) >> 4) : 0u;
        // default record by value {?, NativeString{0, 0}, ?}: +0 / +0Ch are stack garbage in the exe (unused: shrink)
        m.call(::game::exe::fn::ships::function_93BA80, v, {cnt - 1, 0, 0, 0, 0});
    }
    return 0;
}

// 0093A4F0 BSP_RepairTask_AddWaterSeconds: thiscall(task, float s), RET 4, void.
// s > [D7A218] -> leak warning 9832F0(unit, s) on [F8A0C4]; water +34h += s (also +40h), flag +44h = 0; when
// water * +2Ch + +38h * +30h > unit+370h: tail jump 90E6C0(unit) on [E188A8]+21A0h.
template <class M> uint32_t repair_addwater_93a4f0(M& m, uint32_t t, const uint32_t* a) {
    float s = a3::bitsf(a[0]);
    if (s > m.f32(::game::exe::var::rdata::rdata_D7A218)) m.call(::game::exe::fn::events::reportWater, m.u32(::game::exe::var::missionEvents), {m.u32(t), x87_pass(a[0])});
    uint32_t w = fst(xm_add(m, dq(m.u32(t + 0x34)), s));
    uint32_t u = m.u32(t);
    m.w8(t + 0x44, 0);
    m.w32(t + 0x34, w);
    m.w32(t + 0x40, w);
    double cap = dq(m.u32(u + 0x370));
    double b = xm_mul(m, dq(m.u32(t + 0x38)), m.f32(t + 0x30));
    double x = xr_add(m, xr_mul(m, dq(w), dq(m.u32(t + 0x2C))), b);
    if (x > cap) m.tail(0x90E6C0, m.u32(m.u32(::game::exe::var::theGame) + 0x21A0), {u});
    return 0;
}

// 00744B30 BSP_LandFort_MayFollowTarget: thiscall(fort, command, target), RET 8 -> AL.
// vt+168h(command) must allow; no target: !registry(command)->vt+8(); target with flag 5/18h/1Ah (vt+5Ch), not
// +5Dh, hostile (803510 fastcall(fort side, target side)): true unless flag 8 and not above depth-charge depth.
template <class M> uint32_t fort_mayfollow_744b30(M& m, uint32_t t, const uint32_t* a) {
    uint32_t cmd = a[0], tg = a[1];
    if ((uint8_t)m.call(m.u32(m.u32(t) + 0x168), t, {cmd}) == 0) return 0;
    if (!tg) {
        uint32_t c = m.call(::game::exe::fn::commandRegistry::findByName, cmd);
        return (uint8_t)m.call(m.u32(m.u32(c) + 8), c) ? 0u : 1u;
    }
    auto has = [&](uint32_t f) { return (uint8_t)m.call(m.u32(m.u32(tg) + 0x5C), tg, {f}) != 0; };
    if (!(has(5) || has(0x18) || has(0x1A))) return 0;
    if (m.u8(tg + 0x5D) != 0) return 0;
    if (m.callr(::game::exe::fn::entity::areHostile, m.u32(t + 0x54), m.u32(tg + 0x54), {}) == 0) return 0;
    if (!has(8)) return 1;
    return (uint8_t)m.call(::game::exe::fn::entity::isAtTorpedoDepth, tg) ? 1u : 0u;
}

// 006E1B90 BSP_AttackerHandle_Repoint: thiscall(handle, entity), RET 4 -> EAX = this.
// Observer target +14h (EDX = this), id word +18h = entity +174h (0 when none).
template <class M> uint32_t atkhandle_repoint_6e1b90(M& m, uint32_t t, const uint32_t* a) {
    uint32_t c = m.u32(t + 0x14), e = a[0];
    if (c != e) {
        if (c) m.callr(::game::exe::fn::entity::watchEnds, c, t, {});
        m.w32(t + 0x14, e);
        if (!e) { w16(m, t + 0x18, 0); return t; }
        m.callr(::game::exe::fn::entity::watch, e, t, {});
    }
    w16(m, t + 0x18, e ? m.u16(e + 0x174) : (uint16_t)0);
    return t;
}

// 008438B0 BSP_EntityOrder_ApplyFireTargetOrder: thiscall(unit, order), RET 4, void.
// CommandTarget copy of order +24h..+38h (18h bytes) on the stack; command E08EF8: weapon director (+7A0h)
// SetFireTarget(resolved object, 1); E08F08 / E08F00: SetFireTarget(0, 1).
template <class M> uint32_t order_firetarget_8438b0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t o = a[0];
    uint32_t s = m.local(0x18);
    w16(m, s, m.u16(o + 0x24));
    w16(m, s + 2, m.u16(o + 0x26));
    m.w32(s + 4, m.u32(o + 0x28));
    m.w32(s + 8, m.u32(o + 0x2C));
    m.w32(s + 0xC, m.u32(o + 0x30));
    m.w32(s + 0x10, m.u32(o + 0x34));
    m.w32(s + 0x14, m.u32(o + 0x38));
    uint32_t c = m.call(::game::exe::fn::planes::orderOfMessage, o);
    if (c == ::game::exe::var::orders) {
        uint32_t r = m.call(::game::exe::fn::crew::orderedTarget, s);
        m.call(::game::exe::fn::weaponDirector::setFireTarget, m.u32(t + 0x7A0), {r, 1});
    } else if (c == ::game::exe::var::ai::stopOrder || c == ::game::exe::var::planes::orderCancel) {
        m.call(::game::exe::fn::weaponDirector::setFireTarget, m.u32(t + 0x7A0), {0, 1});
    }
    return 0;
}

// 00C40FF0 DYN_TaskManager_Destroy: stdcall(manager), RET 4, void. The incoming ECX passes through to
// SetWorkerCount C37690(0); CloseHandle [CE225C] on +354h / +350h, free +0, DeleteCriticalSection [CE2214] +18h,
// free +0Ch when set.
template <class M> uint32_t dyn_taskmgr_destroy_c40ff0(M& m, uint32_t ecx, const uint32_t* a) {
    uint32_t s = a[0];
    m.call(::game::exe::fn::ai::DYN_TaskManager_SetWorkerCount_00C37690, ecx, {0});
    uint32_t ch = m.u32(::game::exe::var::imports::closeHandle);
    m.call(ch, 0, {m.u32(s + 0x354)});
    uint32_t h = m.u32(s + 0x350);
    m.call(ch, h, {h});
    m.call(CRT_FREE_C33, 0, {m.u32(s)});
    m.call(m.u32(::game::exe::var::imports::deleteCriticalSection), 0, {s + 0x18});
    uint32_t p = m.u32(s + 0xC);
    if (p) m.call(CRT_FREE_C33, 0, {p});
    return 0;
}

// 00A92840 BSP_InputActions_RetargetMouseBindings: thiscall(actions, int device), RET 4, void.
// Actions {+4 data, +8 count} of 30h bytes {+10h bindings, +14h count}; binding 34h bytes: +4 == 1 -> +0Ch = device;
// sub-lists +18h/+1Ch and +24h/+28h of 14h-byte entries: +0 == 1 -> +8 = device.
template <class M> uint32_t input_retarget_a92840(M& m, uint32_t t, const uint32_t* a) {
    uint32_t v = a[0];
    uint32_t p = m.u32(t + 4);
    if (p == m.u32(t + 8) * 0x30u + p) return 0;
    do {
        if ((int32_t)m.u32(p + 0x14) > 0) {
            uint32_t off = 0;
            int32_t i = 0;
            do {
                uint32_t r = m.u32(p + 0x10) + off;
                if (m.u32(r + 4) == 1) m.w32(r + 0xC, v);
                for (int32_t j = 0; j < (int32_t)m.u32(r + 0x1C); ++j) {
                    uint32_t q2 = m.u32(r + 0x18) + 0x14u * (uint32_t)j;
                    if (m.u32(q2) == 1) m.w32(q2 + 8, v);
                }
                for (int32_t j = 0; j < (int32_t)m.u32(r + 0x28); ++j) {
                    uint32_t q2 = m.u32(r + 0x24) + 0x14u * (uint32_t)j;
                    if (m.u32(q2) == 1) m.w32(q2 + 8, v);
                }
                off += 0x34;
                ++i;
            } while (i < (int32_t)m.u32(p + 0x14));
        }
        p += 0x30;
    } while (p != m.u32(t + 8) * 0x30u + m.u32(t + 4));
    return 0;
}

// 00B70660 BSP_Camera_RefreshWorldDirectionAndTarget: thiscall(camera), RET 0, void.
// World matrix refresh B6DB70 when flag 2 of +5Ch is clear (twice); +1ACh = +110h..+118h (direction), target +1A0h =
// +1ACh + offset +120h..+128h.
template <class M> uint32_t cam_refreshdir_b70660(M& m, uint32_t t, const uint32_t*) {
    if ((m.u8(t + 0x5C) & 2) == 0) m.call(::game::exe::fn::node::refreshWorld, t);
    m.w32(t + 0x1AC, x87_pass(m.u32(t + 0x110)));
    m.w32(t + 0x1B0, x87_pass(m.u32(t + 0x114)));
    m.w32(t + 0x1B4, x87_pass(m.u32(t + 0x118)));
    if ((m.u8(t + 0x5C) & 2) == 0) m.call(::game::exe::fn::node::refreshWorld, t);
    uint32_t o0 = x87_pass(m.u32(t + 0x120)), o1 = x87_pass(m.u32(t + 0x124)), o2 = x87_pass(m.u32(t + 0x128));
    uint32_t s0 = fst(xm_add(m, dq(o0), m.f32(t + 0x1AC)));
    uint32_t s1 = fst(xm_add(m, dq(m.u32(t + 0x1B0)), a3::bitsf(o1)));
    uint32_t s2 = fst(xm_add(m, dq(m.u32(t + 0x1B4)), a3::bitsf(o2)));
    m.w32(t + 0x1A0, s0);
    m.w32(t + 0x1A4, s1);
    m.w32(t + 0x1A8, s2);
    return 0;
}

// 00A08020 BSP_Ai_CollectSpawnPointClassRecords: fastcall(ECX = side context, EDX = vector<20h rec>* out),
// stack (filter*, int mode), RET 8, void. a[0] = filter, a[1] = mode, a[2] = EDX.
// Local list<support site, list<entity>> (head 6599C0, filled by 66E590(ECX, EDX = &list, -1)); for every entity:
// filter != 0 -> inline pose refresh (parent 414DB0 + Matrix_Multiply4x4 413920 or own +74h) then filter vt+0(&pos)
// true skips; entity +340h set: class id list (84D560(&list, ECX, 0)), each class (964790, DL = 1) passing the mode
// test (vt+18h flags 7 / 0Ah + byte +808h / 0Dh / 0Eh / 8 / 0Fh; < 0 or > 6: all) -> record {class, 0.0, 0.0, 0,
// +134h, ClassWeight 9FDF30(vt+1Ch()), uniform(tuning+50h, +54h), 0} pushed by A078F0; class list freed inline.
template <class M> uint32_t ai_spawnclassrecs_a08020(M& m, uint32_t ecx, const uint32_t* a) {
    uint32_t flt = a[0], mode = a[1], outv = a[2];
    uint32_t L = m.local(12);                                // list {alloc, head, size}
    uint32_t CL = m.local(12);                               // class id list
    uint32_t tmp = m.local(64);                              // 4x4 product
    uint32_t rec = m.local(0x20);
    uint32_t head = m.call(::game::exe::fn::other::fn_6599C0, L);
    m.w32(L + 4, head);
    m.w32(L + 8, 0);
    m.callr(::game::exe::fn::supportSites::collectNonEmpty, ecx, L, {0xFFFFFFFFu});
    uint32_t it = m.u32(m.u32(L + 4));
    // the iterator container checks (ebp == &list) and `it == end` checks right after the loop tests never fire
    while (it != m.u32(L + 4)) {
        uint32_t node = m.u32(m.u32(it + 0x10));
        while (node != m.u32(it + 0x10)) {
            uint32_t ent = m.u32(node + 8);
            bool skip = false;
            if (flt) {
                if (m.u8(ent + 0xC8) == 0) {
                    uint32_t par = m.u32(ent + 0x3C);
                    if (par) m.call(::game::exe::fn::entity::refreshWorld, par);
                    par = m.u32(ent + 0x3C);
                    uint32_t src = par ? m.call(::game::exe::fn::ship::multiplied, ent + 0x74, {tmp, par + 0xCC}) : ent + 0x74;
                    for (uint32_t i = 0; i < 16; ++i) m.w32(ent + 0xCC + 4 * i, x87_pass(m.u32(src + 4 * i)));
                    m.w8(ent + 0xC8, 1);
                    m.w8(ent + 0x10C, 0);
                }
                if ((uint8_t)m.call(m.u32(m.u32(flt)), flt, {ent + 0xFC})) skip = true;
            }
            if (!skip && m.u8(ent + 0x340) != 0) {
                m.call(::game::exe::fn::supportSite::buildSupplyClassList, ent, {CL, ecx, 0});
                uint32_t n2 = m.u32(m.u32(CL + 4));
                while (n2 != m.u32(CL + 4)) {
                    uint32_t cls = m.callr(::game::exe::fn::unitClass::byNumber, m.u32(n2 + 8), 1, {});   // DL = 1 (bool), upper EDX bytes unused
                    auto flag = [&](uint32_t f) { return (uint8_t)m.call(m.u32(m.u32(cls) + 0x18), cls, {f}) != 0; };
                    int32_t md = (int32_t)mode;
                    bool acc;
                    if (md < 0) acc = true;
                    else if (md == 0) acc = flag(7);
                    else if (md == 1 || md == 2) acc = flag(0xA) && (m.u8(cls + 0x808) ? md == 2 : md == 1);
                    else if (md == 3) acc = flag(0xD);
                    else if (md == 4) acc = flag(0xE);
                    else if (md == 5) acc = flag(8);
                    else if (md == 6) acc = flag(0xF);
                    else acc = true;
                    if (acc) {
                        uint32_t id = m.call(m.u32(m.u32(cls) + 0x1C), cls);
                        uint32_t w = x87_pass(a3::fbits(m.callf(::game::exe::fn::ai::classWeightForClassId, id)));
                        m.w32(rec + 0x14, x87_pass(w));
                        m.w32(rec, cls);
                        m.w32(rec + 4, 0);
                        m.w32(rec + 8, 0);
                        m.w8(rec + 0xC, 0);
                        m.w32(rec + 0x10, m.u32(cls + 0x134));
                        m.w32(rec + 0x1C, 0);
                        uint32_t tu = m.call(::game::exe::fn::ai::activeModeTuning, 0);                // ECX = +134h (ignored, CRT_ANY)
                        uint32_t hi = x87_pass(m.u32(tu + 0x54));
                        uint32_t tu2 = m.call(::game::exe::fn::ai::activeModeTuning, 0);
                        float rv = m.callf(::game::exe::fn::random::between, 1, {x87_pass(m.u32(tu2 + 0x50)), hi});
                        m.w32(rec + 0x18, x87_pass(a3::fbits(rv)));
                        m.call(::game::exe::fn::other::fn_A078F0, outv, {rec});
                    }
                    uint32_t h2 = m.u32(CL + 4);
                    if (n2 == h2) m.call(CRT_INVPARAM, 0);
                    n2 = m.u32(n2);
                }
                // inline list clear + free of the class list
                uint32_t h2 = m.u32(CL + 4);
                uint32_t x = m.u32(h2);
                m.w32(h2, h2);
                m.w32(m.u32(CL + 4) + 4, m.u32(CL + 4));
                m.w32(CL + 8, 0);
                h2 = m.u32(CL + 4);
                while (x != h2) {
                    uint32_t nx = m.u32(x);
                    m.call(::game::exe::fn::ship::deleteSlot, 0, {x});
                    h2 = m.u32(CL + 4);
                    x = nx;
                }
                m.call(::game::exe::fn::ship::deleteSlot, 0, {h2});
                m.w32(CL + 4, 0);
            }
            if (node == m.u32(it + 0x10)) m.call(CRT_INVPARAM, 0);
            node = m.u32(node);
        }
        it = m.u32(it);
    }
    m.call(::game::exe::fn::other::STL_List_ClearNested_006654C0, L);
    uint32_t hd = m.u32(L + 4);
    m.call(::game::exe::fn::ship::deleteSlot, 0, {hd});
    return 0;
}

// 0080CFB0 BSP_TurnPathPlanner_Plan: thiscall(path, x, y, z, byte startFlag, heading, a5, a6, a7, byte hasGoal,
// goalHeading, float radius, a11, a12), RET 34h, void. Path = Array44 {+0 segments (44h bytes), +4 count, +8 cap,
// +0Ch cost, +10h byte, +14h..+38h copy of the request}. The request goes to the statics F87500..F87524 / E0B510..
// E0B518; turn circles left/right of the start (heading -/+ double CE3830, radius) are offered to 80C8C0
// (fastcall ECX = circle {x, z, r, byte side}, EDX = &candidates); with a goal, four circle-to-circle candidates
// 80CA60(&candidates, circle A, circle B by value: byte +0Ch pushed with 3 garbage bytes). Best candidate: unflagged
// beats flagged, else lower cost +0Ch; a flagged best becomes one straight segment {0, 1, start, start xz, a6}
// (grow 80BC20 cap*2 min 1, copy 80B890), else 80C830 assign; candidates freed; end points 80B1F0 for every segment.
template <class M> inline uint32_t b17_addk(M& m, uint32_t f, double k) { return fst(x87_reg(m, dq(f) + k)); }
template <class M> inline uint32_t b17_circ(M& m, uint32_t trig, uint32_t r, uint32_t base) {
    return fst(xm_add(m, xm_mul(m, dq(trig), a3::bitsf(r)), a3::bitsf(base)));
}
template <class M> uint32_t turnpath_plan_80cfb0(M& m, uint32_t t, const uint32_t* a) {
    if ((int32_t)m.u32(t + 8) < 0) m.call(::game::exe::fn::other::TMPL_Array44_Reserve_0080BC20, t, {0});
    if ((int32_t)m.u32(t + 4) > 0) m.w32(t + 4, 0);          // exe: decrement loop down to 0
    m.w32(t + 0xC, 0);
    m.w32(t + 4, 0);
    m.w8(t + 0x10, 0);
    m.w32(::game::exe::var::data::data_F87500, a[0]);
    m.w32(::game::exe::var::data::data_F87504, a[1]);
    m.w32(::game::exe::var::data::data_F87508, a[2]);
    m.w32(::game::exe::var::data::data_F87510, a[4]);
    m.w32(::game::exe::var::data::data_F87514, a[5]);
    m.w32(::game::exe::var::data::data_F87518, a[6]);
    m.w8(::game::exe::var::data::data_F8750C, (uint8_t)a[3]);
    m.w8(::game::exe::var::data::data_F87520, (uint8_t)a[8]);
    m.w32(::game::exe::var::data::data_F8751C, a[7]);
    m.w32(::game::exe::var::data::data_F87524, a[9]);
    m.w32(::game::exe::var::data::data_E0B510, a[10]);
    m.w32(::game::exe::var::data::data_E0B514, a[11]);
    m.w32(::game::exe::var::data::data_E0B518, a[12]);
    const double K = m.f64(::game::exe::var::rdata::rdata_CE3830);
    uint32_t V = m.local(4);                                 // candidate list pointer
    m.w32(V, 0);
    // start circles: C1 = heading - K (side 0), C2 = [F87510] + K (side 1)
    uint32_t s14 = fst(x87_reg(m, dq(a[4]) - K));
    uint32_t s18 = a3::fbits(m.fcosf(q(s14)));
    uint32_t p60 = b17_circ(m, a[10], s18, a[0]);
    s18 = a3::fbits(m.fsinf(q(s14)));
    uint32_t p64 = b17_circ(m, a[10], s18, a[2]);
    uint32_t r4c = m.u32(::game::exe::var::data::data_E0B510);
    uint32_t s10 = x87_pass(m.u32(::game::exe::var::data::data_E0B510));
    s18 = b17_addk(m, m.u32(::game::exe::var::data::data_F87510), K);
    uint32_t tr = a3::fbits(m.fcosf(q(s18)));
    uint32_t p44 = b17_circ(m, tr, s10, a[0]);
    tr = a3::fbits(m.fsinf(q(s18)));
    uint32_t p48 = b17_circ(m, tr, s10, a[2]);
    uint32_t c1 = m.local(16), c2 = m.local(16);
    m.w32(c1, x87_pass(p60));
    m.w32(c1 + 4, x87_pass(p64));
    m.w32(c1 + 8, a[10]);
    m.w8(c1 + 0xC, 0);
    m.w32(c2, x87_pass(p44));
    m.w32(c2 + 4, x87_pass(p48));
    m.w32(c2 + 8, r4c);
    m.w8(c2 + 0xC, 1);
    m.callr(::game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToPointCandidate, c1, V, {});
    m.callr(::game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToPointCandidate, c2, V, {});
    if (m.u8(::game::exe::var::data::data_F87520) != 0) {
        // goal circles around (a5, a7): B- = goal heading - K, B+ = goal heading + K
        uint32_t s54 = x87_pass(m.u32(::game::exe::var::data::data_F87514));
        uint32_t s58 = m.u32(::game::exe::var::data::data_F8751C);
        uint32_t r2c = m.u32(::game::exe::var::data::data_E0B510);
        uint32_t sr = x87_pass(r2c);
        uint32_t g14 = b17_addk(m, m.u32(::game::exe::var::data::data_F87524), -K);
        uint32_t g10 = a3::fbits(m.fcosf(q(g14)));
        uint32_t p24 = b17_circ(m, g10, sr, s54);
        g10 = a3::fbits(m.fsinf(q(g14)));
        uint32_t r3c = m.u32(::game::exe::var::data::data_E0B510);
        uint32_t p28 = b17_circ(m, g10, sr, s58);
        uint32_t sr2 = x87_pass(m.u32(::game::exe::var::data::data_E0B510));
        g14 = b17_addk(m, m.u32(::game::exe::var::data::data_F87524), K);
        g10 = a3::fbits(m.fcosf(q(g14)));
        uint32_t p34 = b17_circ(m, g10, sr2, s54);
        g10 = a3::fbits(m.fsinf(q(g14)));
        uint32_t p38 = b17_circ(m, g10, sr2, s58);
        m.call(::game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate, V, {p44, p48, r4c, 1, x87_pass(p34), x87_pass(p38), r3c, 1});
        m.call(::game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate, V, {p60, p64, a[10], 0, p34, x87_pass(p38), r3c, 1});
        m.call(::game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate, V, {p44, p48, r4c, 1, p24, p28, r2c, 0});
        m.call(::game::exe::fn::ai::BSP_TurnPathPlanner_AddCircleToCircleCandidate, V, {p60, p64, a[10], 0, p24, p28, r2c, 0});
    }
    uint32_t vo = m.u32(V);
    if (vo) {
        uint32_t best = 0;
        uint8_t bflag = 1;
        uint32_t p = m.u32(vo), end = p + m.u32(vo + 4) * 4;
        for (; p != end; p += 4) {
            uint32_t c = m.u32(p);
            bool take;
            if (!best) {
                take = true;
            } else {
                uint8_t cf = m.u8(c + 0x10), bf = m.u8(best + 0x10);
                if (cf && !bf) take = false;
                else if (!cf && bf) take = true;
                else take = m.f32(best + 0xC) > m.f32(c + 0xC);
            }
            if (take) { best = c; bflag = m.u8(c + 0x10); }
        }
        if (best) {
            if (bflag) {
                uint32_t seg = m.local(0x44);                // straight segment; +20h.. is stack garbage in the exe
                uint32_t x = m.u32(::game::exe::var::data::data_F87500), y = m.u32(::game::exe::var::data::data_F87504), z = m.u32(::game::exe::var::data::data_F87508);
                uint32_t cap = m.u32(t + 8);
                m.w32(seg, 0);
                m.w32(seg + 4, 1);
                m.w32(seg + 8, x);
                m.w32(seg + 0xC, y);
                m.w32(seg + 0x10, z);
                m.w32(seg + 0x14, x);
                m.w32(seg + 0x18, m.u32(::game::exe::var::data::data_F87518));
                m.w32(seg + 0x1C, z);
                if (m.u32(t + 4) == cap) {
                    int32_t n = (int32_t)(cap * 2);
                    if (n <= 1) n = 1;
                    m.call(::game::exe::fn::other::TMPL_Array44_Reserve_0080BC20, t, {(uint32_t)n});
                }
                uint32_t dst = m.u32(t) + m.u32(t + 4) * 0x44u;
                if (dst) m.call(::game::exe::fn::other::BSP_TurnPathSegment_Copy, dst, {seg});
                m.w32(t + 4, m.u32(t + 4) + 1);
                m.w8(t + 0x10, 1);
            } else {
                m.call(::game::exe::fn::other::BSP_TurnPathAssign, t, {best});
            }
        }
        // free the candidates (Array44 dtor inline, then the object)
        vo = m.u32(V);
        p = m.u32(vo);
        end = m.u32(vo) + m.u32(vo + 4) * 4;
        for (; p != end; p += 4) {
            uint32_t c = m.u32(p);
            if (!c) continue;
            if ((int32_t)m.u32(c + 8) < 0) m.call(::game::exe::fn::other::TMPL_Array44_Reserve_0080BC20, c, {0});
            if ((int32_t)m.u32(c + 4) > 0) m.w32(c + 4, 0);
            uint32_t d = m.u32(c);
            m.w32(c + 4, 0);
            m.call(::game::exe::fn::crt::free, 0, {d});
            m.call(::game::exe::fn::ship::deleteSlot, 0, {c});
            m.w32(p, 0);
        }
    }
    uint32_t P = m.local(12);
    m.call(::game::exe::fn::other::BSP_TurnPathSegmentEndPoint, m.u32(t), {P});
    for (int32_t i = 1; i < (int32_t)m.u32(t + 4); ++i) m.call(::game::exe::fn::other::BSP_TurnPathSegmentEndPoint, m.u32(t) + 0x44u * (uint32_t)i, {P});
    m.w32(t + 0x14, m.u32(::game::exe::var::data::data_F87500));
    m.w32(t + 0x18, m.u32(::game::exe::var::data::data_F87504));
    m.w32(t + 0x1C, m.u32(::game::exe::var::data::data_F87508));
    m.w8(t + 0x20, m.u8(::game::exe::var::data::data_F8750C));
    m.w32(t + 0x24, m.u32(::game::exe::var::data::data_F87510));
    m.w32(t + 0x28, m.u32(::game::exe::var::data::data_F87514));
    m.w32(t + 0x2C, m.u32(::game::exe::var::data::data_F87518));
    m.w32(t + 0x30, m.u32(::game::exe::var::data::data_F8751C));
    m.w8(t + 0x34, m.u8(::game::exe::var::data::data_F87520));
    m.w32(t + 0x38, m.u32(::game::exe::var::data::data_F87524));
    m.call(::game::exe::fn::crt::free, 0, {m.u32(V)});
    return 0;
}

}  // namespace aip
