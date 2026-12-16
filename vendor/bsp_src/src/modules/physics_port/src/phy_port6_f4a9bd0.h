// phy_port6_f4a9bd0.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {

namespace p6f4a9bd0 {
constexpr u32 kGame = ::game::exe::var::theGame;
constexpr u32 kGetGlobals = ::game::exe::fn::lua::globals, kGetByName = ::game::exe::fn::lua::byName, kGetByIndex = ::game::exe::fn::lua::byIndex, kDestruct = ::game::exe::fn::lua::end;
constexpr u32 kGetNumber = ::game::exe::fn::scriptArgs::toNumber, kGetInteger = ::game::exe::fn::scriptArgs::toInteger, kIsNil = ::game::exe::fn::planes::luaIsNil, kConstruct = ::game::exe::fn::luaObject::construct;
constexpr u32 kIterFirst = ::game::exe::fn::mission::firstPair, kIterNext = ::game::exe::fn::mission::nextPair, kIsUnbound = ::game::exe::fn::mission::pairsOver, kGetString = ::game::exe::fn::lua::text;
constexpr u32 kAssign = ::game::exe::fn::mission::valueAssign;

// Bang doc so Lua sau 2 vong lap (thu tu exe): ten (chuoi .rdata), chi so (0 = doc thang, khong GetByIndex), dich, kieu.
struct ScalarItem { u32 name, idx, dst; bool is_int; };
static constexpr ScalarItem kScalars[] = {
    {::game::exe::var::text::SmallPlanePartCount, 1, ::game::exe::var::data::data_E18758, true},  {::game::exe::var::text::SmallPlanePartCount, 2, ::game::exe::var::data::data_E18754, true},
    {::game::exe::var::text::LargePlanePartCount, 1, ::game::exe::var::data::data_E18750, true},  {::game::exe::var::text::LargePlanePartCount, 2, ::game::exe::var::data::data_E1874C, true},
    {::game::exe::var::text::PlanePartBornRange, 1, ::game::exe::var::data::data_E18748, false}, {::game::exe::var::text::PlanePartBornRange, 2, ::game::exe::var::data::data_E18744, false},
    {::game::exe::var::text::ExplosionChance, 1, ::game::exe::var::data::data_E18738, false}, {::game::exe::var::text::ExplosionChance, 2, ::game::exe::var::data::data_E18734, false},
    {::game::exe::var::text::ExplosionChanceDistRange, 1, ::game::exe::var::data::data_E18730, false}, {::game::exe::var::text::ExplosionChanceDistRange, 2, ::game::exe::var::data::data_E1872C, false},
    {::game::exe::var::text::ExplosionChanceDistMul, 1, ::game::exe::var::data::data_E18728, false}, {::game::exe::var::text::ExplosionChanceDistMul, 2, ::game::exe::var::data::data_E18724, false},
    {::game::exe::var::text::MaxExplosionNum, 1, ::game::exe::var::data::data_E1873C, false}, {::game::exe::var::text::MaxExplosionNum, 2, ::game::exe::var::data::data_E18740, false},
    {::game::exe::var::text::SpinVSPowerLostChance, 0, ::game::exe::var::data::data_E18720, false}, {::game::exe::var::text::EngineFireChance, 0, ::game::exe::var::data::data_E1871C, false},
    {::game::exe::var::text::DeadEngineFireDelay, 1, ::game::exe::var::planes::longestWreck, false}, {::game::exe::var::text::DeadEngineFireDelay, 2, ::game::exe::var::planes::shortestWreck, false},
    {::game::exe::var::text::SinglePartBornTime, 1, ::game::exe::var::data::data_E186F8, false}, {::game::exe::var::text::SinglePartBornTime, 2, ::game::exe::var::data::data_E186F4, false},
    {::game::exe::var::text::ExplosionExplosionDelay, 1, ::game::exe::var::data::data_E18710, false}, {::game::exe::var::text::ExplosionExplosionDelay, 2, ::game::exe::var::data::data_E1870C, false},
    {::game::exe::var::text::SpinExplosionDelay, 1, ::game::exe::var::data::data_E18708, false}, {::game::exe::var::text::SpinExplosionDelay, 2, ::game::exe::var::data::data_E18704, false},
    {::game::exe::var::text::PowerLostExplosionDelay, 1, ::game::exe::var::data::data_E18700, false}, {::game::exe::var::text::PowerLostExplosionDelay, 2, ::game::exe::var::data::data_E186FC, false},
};

// vector<int> checked (MSVC: +4 first, +8 last, +0Ch end) push_back inline nhu exe 4A9F7F..4A9FD4:
// first != 0 && size < capacity (sar 2, so sanh khong dau) -> *last = v, last += 4; khac: first > last -> BF6713;
// 441F30(ecx = vec; &ret, vec, last, &v) (insert(end(), v), ret 10h).
template <class E> void vec_push_int(E& e, u32 vec, u32 v) {
    const u32 first = e.r32(vec + 4), last = e.r32(vec + 8);
    if (first != 0) {
        const u32 sz = (u32)((i32)(last - first) >> 2);
        const u32 cap = (u32)((i32)(e.r32(vec + 0xC) - first) >> 2);
        if (sz < cap) {
            e.w32(last, v);
            e.w32(vec + 8, last + 4);
            return;
        }
    }
    if (first > last) call_v(e, ::game::exe::fn::crt::invalidParameter, 0, {});
    const u32 mk = e.local_mark();
    const u32 T = e.local(4), R = e.local(8);
    e.w32(T, v);
    call_v(e, ::game::exe::fn::other::fn_441F30, vec, {R, vec, last, T});
    e.local_release(mk);
}
}  // namespace p6f4a9bd0

// =====================================================================================================================
// 004A9BD0 BSP_PlanePartClasses_LoadGlobals() ret 0 (ham tu do, ecx khong dung). Cac LuaObject tam = Env.local.
//  1. Reset vector: 4A8FD0(E1875C; 0, 0), 4A8F10(E1876C; 0, 0.0f), 4A8F10(E1879C), 492210(E1878C; 0, 0), 492210(E187AC),
//     4A8F10(E1877C).
//  2. T = globals["CE6DBC"]; T khong nil: duyet (key, val): ten = key:GetString -> chuoi S {len, ptr} (41DD40 Resize +
//     memcpy; tra khoi ve pool 419CC0/BD1510 sau); cls = 4A9960(&S) PlanePartClass_LoadFromGlobals; cls != 0 ->
//     4A9340(E1875C; &cls) push_back; val[1..3] GetNumber -> 45AFD0 push_back float vao E1876C / E1879C / E1877C.
//  3. T = globals["CE6DA4"] (B67690 Assign); khong nil: duyet: (int)val[1] -> push_back E1878C, (int)val[2] -> E187AC
//     (push_back inline, xem vec_push_int).
//  4. 4809F0 Normalize(E1876C, E1879C, E1877C).
//  5. 26 so vo huong (kScalars): globals[ten][idx] -> int / float vao bien toan cuc E186F4..E18758.
// Khong dung ma tran/dinh manh may bay (chi bang trong so/class part) -> khong lien quan wing stretch.
template <class E> void plane_part_classes_load_globals(E& e) {
    using namespace p6f4a9bd0;
    call_v(e, ::game::exe::fn::other::STL_CheckedClassWordVector_Resize_004a8fd0, ::game::exe::var::data::data_E1875C, {0, 0});
    call_v(e, ::game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, ::game::exe::var::data::data_E1876C, {0, 0});
    call_v(e, ::game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, ::game::exe::var::data::data_E1879C, {0, 0});
    call_v(e, ::game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, ::game::exe::var::data::data_E1878C, {0, 0});
    call_v(e, ::game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, ::game::exe::var::data::data_E187AC, {0, 0});
    call_v(e, ::game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, ::game::exe::var::data::data_E1877C, {0, 0});
    const u32 mk0 = e.local_mark();
    const u32 T = e.local(0x20);
    auto lua_state = [&]() { return e.r32(kGame) + 0x1A0C; };
    {
        const u32 mk = e.local_mark();
        const u32 L = e.local(0x20);
        const u32 g = call_i(e, kGetGlobals, lua_state(), {L});
        call_v(e, kGetByName, g, {T, ::game::exe::var::text::PlanePartClassWeights});
        call_v(e, kDestruct, L, {});
        e.local_release(mk);
    }
    if ((call_i(e, kIsNil, T, {}) & 0xFF) == 0) {
        const u32 mk = e.local_mark();
        const u32 K = e.local(0x20), V = e.local(0x20), O = e.local(0x20), S = e.local(8), C = e.local(4);
        call_v(e, kConstruct, K, {});
        call_v(e, kConstruct, V, {});
        call_v(e, kIterFirst, T, {K, V});
        while ((call_i(e, kIsUnbound, T, {K}) & 0xFF) == 0) {
            const u32 name = call_i(e, kGetString, K, {});
            e.w32(S, 0);
            e.w32(S + 4, 0);
            u32 len = 0;
            while (e.r8(name + len)) ++len;
            call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, S, {len, 1});
            const u32 p = e.r32(S + 4), n = e.r32(S);
            if (p) call_v(e, ::game::exe::fn::other::memcpy, 0, {p, name, n + 1});
            const u32 cls = call_i(e, ::game::exe::fn::planes::BSP_PlanePartClass_LoadFromGlobals, S, {});
            e.w32(C, cls);
            if (p) {
                const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
                call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {p, n + 1, 1});
            }
            if (cls) {
                call_v(e, ::game::exe::fn::other::fn_4A9340, ::game::exe::var::data::data_E1875C, {C});
                static constexpr u32 kVec[3] = {::game::exe::var::data::data_E1876C, ::game::exe::var::data::data_E1879C, ::game::exe::var::data::data_E1877C};
                for (u32 i = 0; i < 3; ++i) {
                    const u32 o = call_i(e, kGetByIndex, V, {O, i + 1});
                    e.wf(C, (float)call_d(e, kGetNumber, o, {}));
                    call_v(e, ::game::exe::fn::shared::fn_45AFD0, kVec[i], {C});
                    call_v(e, kDestruct, O, {});
                }
            }
            call_v(e, kIterNext, T, {K, V});
        }
        call_v(e, kDestruct, V, {});
        call_v(e, kDestruct, K, {});
        e.local_release(mk);
    }
    {
        const u32 mk = e.local_mark();
        const u32 L = e.local(0x20), L2 = e.local(0x20);
        const u32 g = call_i(e, kGetGlobals, lua_state(), {L});
        const u32 r = call_i(e, kGetByName, g, {L2, ::game::exe::var::text::PlanePartClassMaxNum});
        call_v(e, kAssign, T, {r});
        call_v(e, kDestruct, L2, {});
        call_v(e, kDestruct, L, {});
        e.local_release(mk);
    }
    if ((call_i(e, kIsNil, T, {}) & 0xFF) == 0) {
        const u32 mk = e.local_mark();
        const u32 K = e.local(0x20), V = e.local(0x20), O = e.local(0x20);
        call_v(e, kConstruct, K, {});
        call_v(e, kConstruct, V, {});
        call_v(e, kIterFirst, T, {K, V});
        while ((call_i(e, kIsUnbound, T, {K}) & 0xFF) == 0) {
            u32 o = call_i(e, kGetByIndex, V, {O, 1});
            vec_push_int(e, ::game::exe::var::data::data_E1878C, call_i(e, kGetInteger, o, {}));
            call_v(e, kDestruct, O, {});
            o = call_i(e, kGetByIndex, V, {O, 2});
            vec_push_int(e, ::game::exe::var::data::data_E187AC, call_i(e, kGetInteger, o, {}));
            call_v(e, kDestruct, O, {});
            call_v(e, kIterNext, T, {K, V});
        }
        call_v(e, kDestruct, V, {});
        call_v(e, kDestruct, K, {});
        e.local_release(mk);
    }
    call_v(e, ::game::exe::fn::other::BSP_TrafficWeights_Normalize_004809f0, ::game::exe::var::data::data_E1876C, {});
    call_v(e, ::game::exe::fn::other::BSP_TrafficWeights_Normalize_004809f0, ::game::exe::var::data::data_E1879C, {});
    call_v(e, ::game::exe::fn::other::BSP_TrafficWeights_Normalize_004809f0, ::game::exe::var::data::data_E1877C, {});
    for (const auto& it : kScalars) {
        const u32 mk = e.local_mark();
        const u32 L1 = e.local(0x20), L2 = e.local(0x20), L3 = e.local(0x20);
        const u32 g = call_i(e, kGetGlobals, lua_state(), {L1});
        const u32 t = call_i(e, kGetByName, g, {L2, it.name});
        const u32 o = it.idx ? call_i(e, kGetByIndex, t, {L3, it.idx}) : t;
        if (it.is_int) e.w32(it.dst, call_i(e, kGetInteger, o, {}));
        else e.wf(it.dst, (float)call_d(e, kGetNumber, o, {}));
        if (it.idx) call_v(e, kDestruct, L3, {});
        call_v(e, kDestruct, L2, {});
        call_v(e, kDestruct, L1, {});
        e.local_release(mk);
    }
    call_v(e, kDestruct, T, {});
    e.local_release(mk0);
}

// =====================================================================================================================
// 0093BED0 BSP_ShipSystems_RollComponentFailure(comp c, float scale) thiscall ret 8. self[0] = tau (owner), self+14h =
// danh sach hong hien co (container hang), self.b[44h].
//  [E188A8][1FE4h] khong phai 0/1 -> thoat. c[34h] == -1 -> thoat. sec = 8782A0(self[0]; c[30h], c[34h]) FindDamageSection;
//  0 -> thoat. p = *sec: a = p.f[28h], b = p.f[2Ch]; 0 > a || 0 > b -> t = gs.f[3DCh]*scale/gs.f[3E0h] (424C40 goi 2 lan),
//  khac t = a*scale/b (x87, fstp float). rnd = BD2F10(ecx = 1; 0.0f, 1.0f); rnd > t -> thoat.
//  row = 93AA00(gs; c[30h]) FindFailureRowByKind; 0 -> thoat. Tim row+4 trong self+14h: I1 = 93A940(&L1), I2 = 93A910(&L2),
//  I3 = 93A940(&L3); it = 93A9E0(ecx = &L4, edx = row+4; I2[0], I2[4], I1[0], I1[4]); 93A5D0(it; I3) != 0 -> thoat.
//  Chua co: K = {c[30h], chuoi {0,0} <- 425F40(row+4), row.f[0Ch]}; M = 93A2C0(&M; c[30h], c[34h], 1) message 9Bh ->
//  77C2A0(self[0]; M, 7, 0); M.vt = CE4974 (huy tai cho, nhu exe); 93BC30(self+14h; &K) them hang;
//  982C50([F8A0C4]; self[0], &K.str, K.f) WarningManager; 913D80(G[21A0h]; self[0], c, K[0]) MissionScoring;
//  self[0].vt+21Ch(row+4, c); self.b[44h] = 0; 93AC30(&K) giai phong chuoi.
// Tham so stack 0/1 bi exe dung lam bien tam (khong anh huong caller).
template <class E> void ship_roll_component_failure(E& e, u32 s, u32 c, float scale) {
    using p5::xr;
    const u32 mode = e.r32(e.r32(::game::exe::var::theGame) + 0x1FE4);
    if (mode != 0 && mode != 1) return;
    if (e.r32(c + 0x34) == 0xFFFFFFFFu) return;
    const u32 sec = call_i(e, ::game::exe::fn::failure::explosionNode, e.r32(s), {e.r32(c + 0x30), e.r32(c + 0x34)});
    if (!sec) return;
    const u32 p = e.r32(sec);
    const float a = e.rf(p + 0x28);
    bool use_gs = 0.0f > a;
    float b = 0.0f;
    if (!use_gs) {
        b = e.rf(p + 0x2C);
        use_gs = 0.0f > b;
    }
    float t;
    if (!use_gs) {
        t = (float)xr(xr((double)a * (double)scale) / (double)b);
    } else {
        const u32 g1 = call_i(e, ::game::exe::fn::settings::get, 0, {});
        const u32 g2 = call_i(e, ::game::exe::fn::settings::get, 0, {});
        t = (float)xr(xr((double)e.rf(g1 + 0x3DC) * (double)scale) / (double)e.rf(g2 + 0x3E0));
    }
    const float rnd = (float)call_d(e, ::game::exe::fn::random::between, 1, {fu(0.0f), fu(1.0f)});
    if (rnd > t) return;
    const u32 kind = e.r32(c + 0x30);
    const u32 gs = call_i(e, ::game::exe::fn::settings::get, 0, {});
    const u32 row = call_i(e, ::game::exe::fn::ships::BSP_ShipGlobals_FindFailureRowByKind, gs, {kind});
    if (!row) return;
    const u32 list = s + 0x14, key = row + 4;
    const u32 mk = e.local_mark();
    const u32 L1 = e.local(8), L2 = e.local(8), L3 = e.local(8), L4 = e.local(8), K = e.local(16), M = e.local(0x40);
    const u32 i1 = call_i(e, ::game::exe::fn::ships::fn_93A940, list, {L1});
    const u32 i2 = call_i(e, ::game::exe::fn::ships::fn_93A910, list, {L2});
    const u32 i3 = call_i(e, ::game::exe::fn::ships::fn_93A940, list, {L3});
    const u32 fa[4] = {e.r32(i2), e.r32(i2 + 4), e.r32(i1), e.r32(i1 + 4)};
    const u32 it = e.call(::game::exe::fn::other::named_row_find_iterator_0093a9e0, L4, fa, 4, RET_EAX, key).eax;
    if ((call_i(e, ::game::exe::fn::ships::fn_93A5D0, it, {i3}) & 0xFF) == 0) {
        e.w32(K + 4, 0);
        e.w32(K + 8, 0);
        e.w32(K + 0xC, x87copy(e.r32(row + 0xC)));
        e.w32(K, e.r32(c + 0x30));
        call_v(e, ::game::exe::fn::other::BSP_NativeString_AssignHeader, K + 4, {key});
        const u32 msg = call_i(e, ::game::exe::fn::network::BSP_SessionMessage9B_Construct, M, {e.r32(c + 0x30), e.r32(c + 0x34), 1});
        call_v(e, ::game::exe::fn::message::sendToHost, e.r32(s), {msg, 7, 0});
        e.w32(M, ::game::exe::vtable::Message);
        call_v(e, ::game::exe::fn::other::fn_93BC30, list, {K});
        const u32 kf = x87copy(e.r32(K + 0xC));
        call_v(e, ::game::exe::fn::other::BSP_WarningManager_FireFailure, e.r32(::game::exe::var::missionEvents), {e.r32(s), K + 4, kf});
        call_v(e, ::game::exe::fn::script::BSP_MissionScoring_RecordComponentFailure, e.r32(e.r32(::game::exe::var::theGame) + 0x21A0), {e.r32(s), c, e.r32(K)});
        const u32 own = e.r32(s);
        call_v(e, vfn(e, own, 0x21C), own, {key, c});
        e.w8(s + 0x44, 0);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_ReleaseStorage_0093ac30, K, {});
    }
    e.local_release(mk);
}

template <class E>
int dispatch6_f4a9bd0(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    (void)e; (void)self; (void)eax; (void)st0; (void)A; (void)F;
    switch (fn) {
    case ::game::exe::fn::planes::BSP_PlanePartClasses_LoadGlobals: plane_part_classes_load_globals(e); return 0;
    case ::game::exe::fn::shipSystems::rollComponentFailure: ship_roll_component_failure(e, self, A(0), F(1)); return 0;
    default: return 1;
    }
}

}  // namespace phy
