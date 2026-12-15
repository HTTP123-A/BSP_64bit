// phy_port6_f4a9bd0.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {

namespace p6f4a9bd0 {
constexpr u32 kGame = 0xE188A8;
constexpr u32 kGetGlobals = 0xB67980, kGetByName = 0xB67800, kGetByIndex = 0xB67720, kDestruct = 0xB67700;
constexpr u32 kGetNumber = 0xB66270, kGetInteger = 0xB66290, kIsNil = 0xB65FB0, kConstruct = 0xB65F50;
constexpr u32 kIterFirst = 0xB67080, kIterNext = 0xB67190, kIsUnbound = 0xB66420, kGetString = 0xB662B0;
constexpr u32 kAssign = 0xB67690;

// Bang doc so Lua sau 2 vong lap (thu tu exe): ten (chuoi .rdata), chi so (0 = doc thang, khong GetByIndex), dich, kieu.
struct ScalarItem { u32 name, idx, dst; bool is_int; };
static constexpr ScalarItem kScalars[] = {
    {0xCE6D90, 1, 0xE18758, true},  {0xCE6D90, 2, 0xE18754, true},
    {0xCE6D7C, 1, 0xE18750, true},  {0xCE6D7C, 2, 0xE1874C, true},
    {0xCE6D68, 1, 0xE18748, false}, {0xCE6D68, 2, 0xE18744, false},
    {0xCE6D58, 1, 0xE18738, false}, {0xCE6D58, 2, 0xE18734, false},
    {0xCE6D3C, 1, 0xE18730, false}, {0xCE6D3C, 2, 0xE1872C, false},
    {0xCE6D24, 1, 0xE18728, false}, {0xCE6D24, 2, 0xE18724, false},
    {0xCE6D14, 1, 0xE1873C, false}, {0xCE6D14, 2, 0xE18740, false},
    {0xCE6CFC, 0, 0xE18720, false}, {0xCE6CE8, 0, 0xE1871C, false},
    {0xCE6CD4, 1, 0xE18718, false}, {0xCE6CD4, 2, 0xE18714, false},
    {0xCE6CC0, 1, 0xE186F8, false}, {0xCE6CC0, 2, 0xE186F4, false},
    {0xCE6CA8, 1, 0xE18710, false}, {0xCE6CA8, 2, 0xE1870C, false},
    {0xCE6C94, 1, 0xE18708, false}, {0xCE6C94, 2, 0xE18704, false},
    {0xCE6C7C, 1, 0xE18700, false}, {0xCE6C7C, 2, 0xE186FC, false},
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
    if (first > last) call_v(e, 0xBF6713, 0, {});
    const u32 mk = e.local_mark();
    const u32 T = e.local(4), R = e.local(8);
    e.w32(T, v);
    call_v(e, 0x441F30, vec, {R, vec, last, T});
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
    call_v(e, 0x4A8FD0, 0xE1875C, {0, 0});
    call_v(e, 0x4A8F10, 0xE1876C, {0, 0});
    call_v(e, 0x4A8F10, 0xE1879C, {0, 0});
    call_v(e, 0x492210, 0xE1878C, {0, 0});
    call_v(e, 0x492210, 0xE187AC, {0, 0});
    call_v(e, 0x4A8F10, 0xE1877C, {0, 0});
    const u32 mk0 = e.local_mark();
    const u32 T = e.local(0x20);
    auto lua_state = [&]() { return e.r32(kGame) + 0x1A0C; };
    {
        const u32 mk = e.local_mark();
        const u32 L = e.local(0x20);
        const u32 g = call_i(e, kGetGlobals, lua_state(), {L});
        call_v(e, kGetByName, g, {T, 0xCE6DBC});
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
            call_v(e, 0x41DD40, S, {len, 1});
            const u32 p = e.r32(S + 4), n = e.r32(S);
            if (p) call_v(e, 0xBF7680, 0, {p, name, n + 1});
            const u32 cls = call_i(e, 0x4A9960, S, {});
            e.w32(C, cls);
            if (p) {
                const u32 pool = call_i(e, 0x419CC0, 0, {});
                call_v(e, 0xBD1510, pool, {p, n + 1, 1});
            }
            if (cls) {
                call_v(e, 0x4A9340, 0xE1875C, {C});
                static constexpr u32 kVec[3] = {0xE1876C, 0xE1879C, 0xE1877C};
                for (u32 i = 0; i < 3; ++i) {
                    const u32 o = call_i(e, kGetByIndex, V, {O, i + 1});
                    e.wf(C, (float)call_d(e, kGetNumber, o, {}));
                    call_v(e, 0x45AFD0, kVec[i], {C});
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
        const u32 r = call_i(e, kGetByName, g, {L2, 0xCE6DA4});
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
            vec_push_int(e, 0xE1878C, call_i(e, kGetInteger, o, {}));
            call_v(e, kDestruct, O, {});
            o = call_i(e, kGetByIndex, V, {O, 2});
            vec_push_int(e, 0xE187AC, call_i(e, kGetInteger, o, {}));
            call_v(e, kDestruct, O, {});
            call_v(e, kIterNext, T, {K, V});
        }
        call_v(e, kDestruct, V, {});
        call_v(e, kDestruct, K, {});
        e.local_release(mk);
    }
    call_v(e, 0x4809F0, 0xE1876C, {});
    call_v(e, 0x4809F0, 0xE1879C, {});
    call_v(e, 0x4809F0, 0xE1877C, {});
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
    const u32 mode = e.r32(e.r32(0xE188A8) + 0x1FE4);
    if (mode != 0 && mode != 1) return;
    if (e.r32(c + 0x34) == 0xFFFFFFFFu) return;
    const u32 sec = call_i(e, 0x8782A0, e.r32(s), {e.r32(c + 0x30), e.r32(c + 0x34)});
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
        const u32 g1 = call_i(e, 0x424C40, 0, {});
        const u32 g2 = call_i(e, 0x424C40, 0, {});
        t = (float)xr(xr((double)e.rf(g1 + 0x3DC) * (double)scale) / (double)e.rf(g2 + 0x3E0));
    }
    const float rnd = (float)call_d(e, 0xBD2F10, 1, {fu(0.0f), fu(1.0f)});
    if (rnd > t) return;
    const u32 kind = e.r32(c + 0x30);
    const u32 gs = call_i(e, 0x424C40, 0, {});
    const u32 row = call_i(e, 0x93AA00, gs, {kind});
    if (!row) return;
    const u32 list = s + 0x14, key = row + 4;
    const u32 mk = e.local_mark();
    const u32 L1 = e.local(8), L2 = e.local(8), L3 = e.local(8), L4 = e.local(8), K = e.local(16), M = e.local(0x40);
    const u32 i1 = call_i(e, 0x93A940, list, {L1});
    const u32 i2 = call_i(e, 0x93A910, list, {L2});
    const u32 i3 = call_i(e, 0x93A940, list, {L3});
    const u32 fa[4] = {e.r32(i2), e.r32(i2 + 4), e.r32(i1), e.r32(i1 + 4)};
    const u32 it = e.call(0x93A9E0, L4, fa, 4, RET_EAX, key).eax;
    if ((call_i(e, 0x93A5D0, it, {i3}) & 0xFF) == 0) {
        e.w32(K + 4, 0);
        e.w32(K + 8, 0);
        e.w32(K + 0xC, x87copy(e.r32(row + 0xC)));
        e.w32(K, e.r32(c + 0x30));
        call_v(e, 0x425F40, K + 4, {key});
        const u32 msg = call_i(e, 0x93A2C0, M, {e.r32(c + 0x30), e.r32(c + 0x34), 1});
        call_v(e, 0x77C2A0, e.r32(s), {msg, 7, 0});
        e.w32(M, 0xCE4974);
        call_v(e, 0x93BC30, list, {K});
        const u32 kf = x87copy(e.r32(K + 0xC));
        call_v(e, 0x982C50, e.r32(0xF8A0C4), {e.r32(s), K + 4, kf});
        call_v(e, 0x913D80, e.r32(e.r32(0xE188A8) + 0x21A0), {e.r32(s), c, e.r32(K)});
        const u32 own = e.r32(s);
        call_v(e, vfn(e, own, 0x21C), own, {key, c});
        e.w8(s + 0x44, 0);
        call_v(e, 0x93AC30, K, {});
    }
    e.local_release(mk);
}

template <class E>
int dispatch6_f4a9bd0(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    (void)e; (void)self; (void)eax; (void)st0; (void)A; (void)F;
    switch (fn) {
    case 0x4A9BD0: plane_part_classes_load_globals(e); return 0;
    case 0x93BED0: ship_roll_component_failure(e, self, A(0), F(1)); return 0;
    default: return 1;
    }
}

}  // namespace phy
