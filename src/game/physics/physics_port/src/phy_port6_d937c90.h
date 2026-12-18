// phy_port6_d937c90.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {

// =====================================================================================================================
// 00937C90 BSP_UnitController_BuildSubObjectsAndHullBody() thiscall ret 0 (self = UnitController, 2128 lenh).
// Khung stack cua exe (esp sau 4 push) duoc dung lai nguyen ven bang 1 khoi Env.local F (0x3B0 byte): moi [esp+X] cua
// exe (da tru so push dang treo) = F+X, nen con tro truyen cho ham con trung offset voi exe.
// Vector cuc bo MSVC (VS2008 checked): obj {alval, begin +4, end +8, cap +0Ch}: V24 (F+24h, node con "fizika_%02d"),
// V70 (F+70h, ten co "ep_fizika"), V40 (F+40h, "roncs_fizika"), V9C (PartNodeEntry 14h), V60 (DebrisNodeEntry 14h),
// VF4 (con "hajobelso"), V50 (DynShapeDesc 48h), VC8 (ban ghi note). Mang con tro shape: F+190h ptr, +194h dem, +198h cap.
// Khoi theo thu tu exe:
//  A. xoa truong self; lvl = vt5C(8) ? 2 : (100 > C.b0 ? 1 : 0); +74h..7Ch = [F87574..]; +68h..70h = ban sao;
//     lvl2 = 100 > C.b0 ? 1 : (vt5C(8) ? 2 : 0)  (C = unit[538h], unit = self[1Ch]).
//  B. tong theo vector C[52Ch] (24h byte): q = |(e.c-e.8)/(e.4-e.c)| ^ GS[50Ch+38h*lvl2] (1 | 2 | 0.5 -> sqrt),
//     sum += e.0 * |e.4-e.c| * q * GS[510h+38h*lvl2] / 10. self[84h] = sum - GS[510h+38h*lvl2]*C.b0.
//  C. "rope": NativeString(4) -> CollectDescendantsMatching(self+4) -> tra khoi.
//  D. self+30Ch = 20 float 0.
//  E. k = 0..19: "fizika_%02d" -> V24; self.b[34Ch+k] = FFh | so nhom; tach "ep_fizika" -> V70, "roncs_fizika" -> V40;
//     float[m] = C.48h / so nhom; PartNodeEntry (V24, an node, toa do note) -> self+31Ch; Debris (V70) -> self+32Ch;
//     Debris (V40, an node, day +1e5) -> self+33Ch.
//  F. front/back -> self[370h]/[374h]; "hajobelso": an + day +1e5; self+30h = note (firstnode/root/front/back);
//     V50 shape desc (co theo loai C.vt1C, jump table 939C90); "periszkop"; tao body (World.CreateBody), quan tinh AABB.
// Ham con deu goi qua exe (STL InsertOne/Resize, strstr, memcpy, memmove_s, new/free); CRT sqrt (BF7030) -> std::sqrt.
// invalid_parameter (BF6713) goi dung cho nhu exe (trong game khong tro ve).
namespace p6d937c90 {
inline double xr(double v) { return pc_mode() == PC24 ? (double)(float)v : v; }
inline u32 sz4(u32 b, u32 e_) { return (u32)((i32)(e_ - b) >> 2); }
inline u32 szd(u32 b, u32 e_, i32 d) { return (u32)((i32)(e_ - b) / d); }

template <class E> struct Ctx {
    E& e;
    u32 s, F;
    u32 r(u32 off) { return e.r32(F + off); }
    void w(u32 off, u32 v) { e.w32(F + off, v); }
    void inv() { invalid_param(e); }
    u32 unit() { return e.r32(s + 0x1C); }
    u32 cls() { return e.r32(unit() + 0x538); }
    u32 model() {
        const u32 a = e.r32(unit() + 0x360);
        return a ? e.r32(a + 0x160) : 0u;
    }
    // vector obj tai F+o (begin F+o+4): exe kiem begin == 0 || j >= size -> invalid
    void chk4(u32 o, u32 j) {
        const u32 b = r(o + 4);
        if (!b || j >= sz4(b, r(o + 8))) inv();
    }
    void chkd(u32 o, u32 j, i32 d) {
        const u32 b = r(o + 4);
        if (!b || j >= szd(b, r(o + 8), d)) inv();
    }
    void free_vec(u32 o) {   // free(begin) neu khac 0; begin/end/cap = 0
        const u32 p = r(o + 4);
        if (p) call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {p});
        w(o + 4, 0); w(o + 8, 0); w(o + 0xC, 0);
    }
    void str_release() {     // NativeString F+34h {len, ptr} -> SizedStoragePool.ReturnBlock(ptr, len+1, 1)
        const u32 p = r(0x38);
        if (p) {
            const u32 n = r(0x34) + 1;
            const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
            call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {p, n, 1});
        }
    }
    // day *elem vao vector 4 byte obj F+o (fast path ghi tai end; day -> InsertOne(&tmp, &vec, end, elem) cua exe)
    void push4(u32 o, u32 elem_addr, u32 fn, u32 tmp) {
        const u32 b = r(o + 4), en = r(o + 8);
        if (b && sz4(b, en) < sz4(b, r(o + 0xC))) {
            e.w32(en, e.r32(elem_addr));
            w(o + 8, en + 4);
        } else {
            if (b > en) inv();
            call_v(e, fn, F + o, {F + tmp, F + o, en, elem_addr});
        }
    }
    // duyet danh sach note cua model (M+4Ch {.., begin +50h, end +54h}, phan tu 8 byte {R, node}); tim node == kf()
    // (kf goi lai moi vong, co the kem kiem tra). Dung chuoi kiem tra cua exe.
    template <class KF> bool note_find(KF kf, u32& R) {
        const u32 M = model();
        u32 it = e.r32(M + 0x50);
        if (it > e.r32(M + 0x54)) inv();
        const u32 cont = M + 0x4C;
        for (;;) {
            const u32 M2 = model();
            const u32 end = e.r32(M2 + 0x54);
            if (e.r32(M2 + 0x50) > end) inv();
            if (!cont || cont != M2 + 0x4C) inv();
            if (it == end) return false;
            if (!cont) inv();
            if (it >= e.r32(cont + 8)) inv();
            const u32 key = kf();
            if (e.r32(it + 4) != key) {
                if (it >= e.r32(cont + 8)) inv();
                it += 8;
                continue;
            }
            if (it >= e.r32(cont + 8)) inv();
            R = e.r32(it);
            return true;
        }
    }
    // P = Node_CopyLocalPosition(&F[21Ch]); node.vt2C(P + 1e5) (manh vo day ra xa)
    void push_far(u32 node_for_pos, u32 node, bool v40) {
        const u32 P = call_i(e, ::game::exe::fn::planes::placeOfPart, node_for_pos, {F + 0x21C});
        const float p4 = (float)xr((double)e.rf(P + 4) + 100000.0);
        const float p8 = (float)xr((double)e.rf(P + 8) + 100000.0);
        const float p0 = (float)xr(100000.0 + (double)e.rf(P));
        if (v40) { e.wf(F + 0x8C, p4); e.wf(F + 0x3C, p8); }
        else { e.wf(F + 0x3C, p4); e.wf(F + 0x8C, p8); }
        e.wf(F + 0xE8, p0); e.wf(F + 0xEC, p4); e.wf(F + 0xF0, p8);
        call_v(e, vfn(e, node, 0x2C), node, {F + 0xE8});
    }
    // mang con tro shape (F+190h ptr, 194h dem, 198h cap): day -> cap = 2cap+2, operator new (BF55BE),
    // chep (bo qua dich null nhu exe), free_00BF6989 cu
    void pa_push(u32 v) {
        const u32 cap = r(0x198);
        if (r(0x194) == cap) {
            const u32 nc = cap * 2 + 2;
            w(0x198, nc);
            const u32 nb = call_i(e, ::game::exe::fn::memory::takeBytes, 0, {nc * 4});
            for (u32 q = 0; q < r(0x194); ++q) {
                const u32 d = nb + 4 * q;
                if (d) e.w32(d, e.r32(r(0x190) + 4 * q));
            }
            const u32 ob = r(0x190);
            if (ob) call_v(e, ::game::exe::fn::crt::free, 0, {ob});
            w(0x190, nb);
        }
        const u32 a = r(0x190) + 4 * r(0x194);
        if (a) e.w32(a, v);
        w(0x194, r(0x194) + 1);
    }
};
}  // namespace p6d937c90

template <class E> void unit_build_subobjects_hull(E& e, u32 s) {
    using namespace p6d937c90;
    const u32 mk = e.local_mark();
    Ctx<E> c{e, s, e.local(0x3B0)};
    const u32 F = c.F;

    // ---- A
    e.w8(s + 0x88, 0);
    for (u32 o : {0x5Cu, 0x58u, 0x4Cu, 0x48u, 0x44u, 0x40u, 0x54u, 0x50u}) e.wf(s + o, 0.0f);
    e.w8(s + 0x60, 0);
    u32 lvl;
    {
        const u32 u = c.unit();
        if (call_i(e, vfn(e, u, 0x5C), u, {8}) & 0xFF) lvl = 2;
        else lvl = 100.0f > e.rf(c.cls() + 0xB0) ? 1u : 0u;
    }
    c.w(0xAC, lvl);
    e.w32(s + 0x74, e.r32(::game::exe::var::nowhere));
    const u32 t74 = x87copy(e.r32(s + 0x74));
    e.w32(s + 0x78, e.r32(::game::exe::var::data::data_F87578));
    e.w32(s + 0x7C, e.r32(::game::exe::var::data::data_F8757C));
    e.w32(s + 0x68, t74);
    e.w32(s + 0x6C, x87copy(e.r32(s + 0x78)));
    e.w32(s + 0x70, x87copy(e.r32(s + 0x7C)));
    float sum = 0.0f;
    e.wf(s + 0x84, 0.0f);
    u32 lvl2 = 0;
    {
        const u32 u = c.unit();
        if (100.0f > e.rf(e.r32(u + 0x538) + 0xB0)) lvl2 = 1;
        else if (call_i(e, vfn(e, u, 0x5C), u, {8}) & 0xFF) lvl2 = 2;
    }

    // ---- B
    {
        const u32 C = c.cls();
        const u32 b = e.r32(C + 0x52C);
        if (!b || szd(b, e.r32(C + 0x530), 36) == 0) c.inv();
        u32 el = e.r32(C + 0x52C);
        u32 r10 = c.r(0x10);   // [esp+10h]: giu gia tri cu neu he so mu khong phai 1 / 2 / 0.5 (nhu exe)
        for (u32 i = 0;; ++i) {
            const u32 C2 = c.cls();
            const u32 bb = e.r32(C2 + 0x52C);
            if (!bb || i >= szd(bb, e.r32(C2 + 0x530), 36)) break;
            const u32 gs = call_i(e, ::game::exe::fn::settings::get, 0, {});
            const float a = e.rf(el + 0xC), bf = e.rf(el + 4);
            const float sel = e.rf(gs + 56 * lvl2 + 0x50C);
            const double q = xr(xr((double)a - (double)e.rf(el + 8)) / xr((double)bf - (double)a));
            const u32 qb = bitsf((float)q) & 0x7FFFFFFFu;
            if (sel == 1.0f) r10 = qb;
            else if (sel == 2.0f) r10 = bitsf((float)xr((double)fbits(qb) * (double)fbits(qb)));
            else if (sel == 0.5f) r10 = bitsf((float)std::sqrt((double)fbits(qb)));
            const u32 db = bitsf((float)xr((double)bf - (double)e.rf(el + 0xC))) & 0x7FFFFFFFu;
            const float p = (float)xr((double)fbits(db) * (double)fbits(r10));
            r10 = bitsf(p);
            const u32 gs2 = call_i(e, ::game::exe::fn::settings::get, 0, {});
            const float v = (float)xr(xr(xr((double)e.rf(el) * (double)p) * (double)e.rf(gs2 + 56 * lvl2 + 0x510)) / 10.0);
            sum = (float)xr((double)v + (double)sum);
            el += 0x24;
        }
        c.w(0x10, r10);
    }

    // ---- C
    {
        const u32 C3 = c.cls();
        const u32 gs3 = call_i(e, ::game::exe::fn::settings::get, 0, {});
        const float g = e.rf(gs3 + 56 * lvl2 + 0x510);
        const float t = (float)xr((double)sum - xr((double)g * (double)e.rf(C3 + 0xB0)));
        c.w(0x34, 0); c.w(0x38, 0);
        e.wf(s + 0x84, t);
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, F + 0x34, {4, 1});
        const u32 p = c.r(0x38);
        if (p) call_v(e, ::game::exe::fn::other::memcpy, 0, {p, ::game::exe::var::text::rope, c.r(0x34) + 1});   // "rope"
        call_v(e, ::game::exe::fn::other::BSP_Node_CollectDescendantsMatching, e.r32(c.unit() + 0x4A4), {s + 4, F + 0x34});
        c.str_release();
    }

    // ---- D
    {
        const u32 fv = s + 0x30C;
        call_v(e, ::game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, fv, {0x14, bitsf(0.0f)});
        for (u32 i = 0;; ++i) {
            const u32 b = e.r32(fv + 4);
            if (!b || i >= sz4(b, e.r32(fv + 8))) break;
            e.wf(e.r32(fv + 4) + 4 * i, 0.0f);
        }
    }

    // ---- E: k = 0..19
    u32 ngrp = 0;
    for (u32 k = 0; (i32)k < 20; ++k) {
        call_v(e, ::game::exe::fn::other::BSP_FormatString128, 0, {F + 0x228, ::game::exe::var::text::fizika_02d, k});   // "fizika_%02d"
        c.w(0x34, 0); c.w(0x38, 0);
        u32 len = 0;
        while (e.r8(F + 0x228 + len)) ++len;
        if (len) {
            const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
            const u32 np = call_i(e, ::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, pool, {len + 1, 1});
            const u32 old = c.r(0x38);
            if (old) {
                const u32 n1 = c.r(0x34) + 1;
                const u32 pl = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
                call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pl, {old, n1, 1});
            }
            c.w(0x38, np); c.w(0x34, len);
            e.w8(len + np, 0);
            if (c.r(0x38)) call_v(e, ::game::exe::fn::other::memcpy, 0, {c.r(0x38), F + 0x228, c.r(0x34)});
        }
        for (u32 o : {0x28u, 0x2Cu, 0x30u, 0x74u, 0x78u, 0x7Cu, 0x44u, 0x48u, 0x4Cu}) c.w(o, 0);
        call_v(e, ::game::exe::fn::other::BSP_Node_CollectDescendantsMatching, e.r32(c.unit() + 0x4A4), {F + 0x24, F + 0x34});
        e.w8(s + k + 0x34C, 0xFF);
        {
            const u32 b24 = c.r(0x28);
            if (!b24 || sz4(b24, c.r(0x2C)) == 0) {
                c.free_vec(0x40);
                c.free_vec(0x70);
                c.free_vec(0x24);
                c.str_release();
                continue;
            }
        }
        e.w8(s + k + 0x34C, (u8)ngrp);
        ++ngrp;
        // ---- tach ten: "ep_fizika" -> V70, "roncs_fizika" -> V40 (xoa khoi V24, khong tang j)
        for (u32 j = 0;;) {
            const u32 b = c.r(0x28);
            if (!b || j >= sz4(b, c.r(0x2C))) break;
            u32 hdr = call_i(e, ::game::exe::fn::node::nameOf, e.r32(b + 4 * j), {});
            u32 dst = 0;
            u32 nm = e.r32(hdr + 4);
            if (nm) {
                const u32 rr = call_i(e, ::game::exe::fn::other::strstr, 0, {nm, ::game::exe::var::text::ep_fizika});
                if (rr && rr - e.r32(hdr + 4) != 0xFFFFFFFFu) dst = 0x70;
            }
            if (!dst) {
                c.chk4(0x24, j);
                hdr = call_i(e, ::game::exe::fn::node::nameOf, e.r32(c.r(0x28) + 4 * j), {});
                nm = e.r32(hdr + 4);
                if (nm) {
                    const u32 rr = call_i(e, ::game::exe::fn::other::strstr, 0, {nm, ::game::exe::var::text::roncs_fizika});
                    if (rr && rr - e.r32(hdr + 4) != 0xFFFFFFFFu) dst = 0x40;
                }
                if (!dst) { ++j; continue; }
            }
            c.chk4(0x24, j);
            c.push4(dst, c.r(0x28) + 4 * j, ::game::exe::fn::other::STL_CheckedDwordVector_InsertOne_00505d50, dst == 0x70 ? 0xDCu : 0xB8u);
            u32 es = c.r(0x28);               // erase V24[j]
            if (es > c.r(0x2C)) c.inv();
            es += 4 * j;
            if (es > c.r(0x2C) || es < c.r(0x28)) c.inv();
            const i32 n = (i32)(c.r(0x2C) - (es + 4)) >> 2;
            if (n > 0) call_v(e, ::game::exe::fn::other::memmove_s, 0, {es, (u32)n * 4, es + 4, (u32)n * 4});
            c.w(0x2C, c.r(0x2C) - 4);
        }
        // ---- float[0..19] = C.48h / so nhom
        {
            const float cnt = (float)(i32)ngrp;
            for (u32 m = 0; (i32)m < 20;) {
                const u32 C = c.cls();
                const u32 fb = e.r32(s + 0x310);
                const float c48 = e.rf(C + 0x48);
                if (!fb || m >= sz4(fb, e.r32(s + 0x314))) c.inv();
                const u32 fb2 = e.r32(s + 0x310);
                const float val = (float)xr((double)c48 / (double)cnt);
                ++m;
                c.w(0x1C, bitsf(val));
                e.wf(fb2 + 4 * m - 4, val);
            }
        }
        // ---- PartNodeEntry (V9C) tu V24. Mau 5 dword truyen theo gia tri = [F+104h..114h] chua khoi tao (nhu exe).
        c.w(0xA0, 0); c.w(0xA4, 0); c.w(0xA8, 0);
        {
            const u32 b = c.r(0x28);
            const u32 n24 = b ? sz4(b, c.r(0x2C)) : 0u;
            call_v(e, ::game::exe::fn::other::BSP_UnitController_PartNodeEntryVector_Resize, F + 0x9C, {n24, c.r(0x104), c.r(0x108), c.r(0x10C), c.r(0x110), c.r(0x114)});
        }
        for (u32 j = 0, off = 0;; ++j, off += 0x14) {
            const u32 b = c.r(0x28);
            if (!b || j >= sz4(b, c.r(0x2C))) break;
            const u32 pe = b + 4 * j;
            c.chkd(0x9C, j, 20);
            e.w32(c.r(0xA0) + off, e.r32(pe));
            c.chk4(0x24, j);
            call_v(e, ::game::exe::fn::node::setVisibility, e.r32(c.r(0x28) + 4 * j), {bitsf(0.0f), 0});
            c.chkd(0x9C, j, 20);
            e.w32(c.r(0xA0) + off + 4, 0);
            u32 R = 0;
            if (c.note_find([&]() { c.chk4(0x24, j); return e.r32(c.r(0x28) + 4 * j); }, R)) {
                const u32 t0 = e.r32(R + 0x14), t1 = e.r32(R + 0x18), t2 = e.r32(R + 0x1C);
                c.chkd(0x9C, j, 20);
                const u32 a = c.r(0xA0) + off + 8;
                e.w32(a, t0); e.w32(a + 4, t1); e.w32(a + 8, t2);
                c.chkd(0x9C, j, 20);
                e.w32(c.r(0xA0) + off + 4, R + 0xC);
            }
            call_v(e, ::game::exe::fn::other::BSP_FormatString256, 0, {F + 0x2A8, ::game::exe::var::text::Hajodarabnak_nincs_utkozoje_fizika_d_kb, k, j + 1});   // chuoi debug (khong dung)
        }
        call_v(e, ::game::exe::fn::other::BSP_UnitController_PartGroupVector_PushBack, s + 0x31C, {F + 0x9C});
        // ---- Debris (V60): luot 0 tu V70 -> self+32Ch, luot 1 tu V40 (an node, day xa) -> self+33Ch
        c.w(0x64, 0); c.w(0x68, 0); c.w(0x6C, 0);
        for (int pass = 0; pass < 2; ++pass) {
            const u32 vo = pass == 0 ? 0x70u : 0x40u;
            {
                const u32 b = c.r(vo + 4);
                const u32 n = b ? sz4(b, c.r(vo + 8)) : 0u;
                call_v(e, ::game::exe::fn::other::BSP_UnitController_DebrisNodeEntryVector_Resize, F + 0x60, {n, 0, c.r(0x108), c.r(0x10C), c.r(0x110), 0});
            }
            for (u32 j = 0, off = 0;; ++j, off += 0x14) {
                const u32 b = c.r(vo + 4);
                if (!b || j >= sz4(b, c.r(vo + 8))) break;
                const u32 pe = b + 4 * j;
                c.chkd(0x60, j, 20);
                e.w32(c.r(0x64) + off, e.r32(pe));
                if (pass == 1) {
                    c.chk4(0x40, j);
                    call_v(e, ::game::exe::fn::node::setVisibility, e.r32(c.r(0x44) + 4 * j), {bitsf(0.0f), 0});
                    c.chk4(0x40, j);
                    const u32 node = e.r32(c.r(0x44) + 4 * j);
                    c.chk4(0x40, j);
                    c.push_far(e.r32(c.r(0x44) + 4 * j), node, true);
                    c.chkd(0x60, j, 20);
                    e.w32(c.r(0x64) + off + 0x10, 0);
                }
                u32 R = 0;
                if (c.note_find([&]() { c.chk4(vo, j); return e.r32(c.r(vo + 4) + 4 * j); }, R)) {
                    const u32 t0 = e.r32(R + 0x14), t1 = e.r32(R + 0x18), t2 = e.r32(R + 0x1C);
                    c.chkd(0x60, j, 20);
                    const u32 a = c.r(0x64) + off + 4;
                    e.w32(a, t0); e.w32(a + 4, t1); e.w32(a + 8, t2);
                }
            }
            call_v(e, ::game::exe::fn::other::BSP_UnitController_DebrisGroupVector_PushBack, s + (pass == 0 ? 0x32Cu : 0x33Cu), {F + 0x60});
        }
        c.free_vec(0x60);
        c.free_vec(0x9C);
        c.free_vec(0x40);
        c.free_vec(0x70);
        c.free_vec(0x24);
        c.str_release();
    }

    // ---- F
    e.w32(s + 0x370, call_i(e, ::game::exe::fn::node::find, c.model(), {::game::exe::var::text::front}));   // "front"
    e.w32(s + 0x374, call_i(e, ::game::exe::fn::node::find, c.model(), {::game::exe::var::text::back}));   // "back"
    call_v(e, ::game::exe::fn::other::BSP_Node_CollectChildrenByNamePrefix, c.model(), {F + 0xF4, ::game::exe::var::text::hajobelso});           // "hajobelso" -> VF4 (tra ve theo gia tri)
    for (u32 i = 0;; ++i) {
        const u32 b = c.r(0xF8);
        if (!b || i >= sz4(b, c.r(0xFC))) break;
        call_v(e, ::game::exe::fn::node::setVisibility, e.r32(b + 4 * i), {bitsf(0.0f), 0});
        c.chk4(0xF4, i);
        const u32 node = e.r32(c.r(0xF8) + 4 * i);
        c.chk4(0xF4, i);
        c.push_far(e.r32(c.r(0xF8) + 4 * i), node, false);
    }
    c.w(0x54, 0); c.w(0x58, 0); c.w(0x5C, 0);
    const u32 first = call_i(e, ::game::exe::fn::node::find, c.model(), {::game::exe::var::text::firstnode});   // "firstnode"
    call_v(e, ::game::exe::fn::other::BSP_UnitController_NodePtrVector_Resize, s + 0x30, {0, 0});
    c.w(0x3C, first);
    c.w(0xCC, 0); c.w(0xD0, 0); c.w(0xD4, 0);
    c.w(0x8C, e.r32(c.model() + 0xC));
    {   // note co node = firstnode / goc model / front / back -> self+30h (R+0Ch) va VC8 (R)
        const u32 M = c.model();
        u32 it = e.r32(M + 0x50);
        if (it > e.r32(M + 0x54)) c.inv();
        const u32 cont = M + 0x4C;
        for (;;) {
            const u32 M2 = c.model();
            const u32 end = e.r32(M2 + 0x54);
            if (e.r32(M2 + 0x50) > end) c.inv();
            if (!cont || cont != M2 + 0x4C) c.inv();
            if (it == end) break;
            if (!cont) c.inv();
            if (it >= e.r32(cont + 8)) c.inv();
            bool add = e.r32(it + 4) == c.r(0x3C);
            if (!add) {
                if (it >= e.r32(cont + 8)) c.inv();
                add = e.r32(it + 4) == c.r(0x8C);
            }
            if (!add) {
                if (it >= e.r32(cont + 8)) c.inv();
                add = e.r32(it + 4) == e.r32(s + 0x370);
            }
            if (!add) {
                if (it >= e.r32(cont + 8)) c.inv();
                add = e.r32(it + 4) == e.r32(s + 0x374);
            }
            if (add) {
                if (it >= e.r32(cont + 8)) c.inv();
                const u32 R = e.r32(it);
                c.w(0xC4, R);
                c.w(0xD8, R + 0xC);
                const u32 vb = e.r32(s + 0x34);
                const u32 sz = vb ? sz4(vb, e.r32(s + 0x38)) : 0u;
                if (vb && sz < sz4(vb, e.r32(s + 0x3C))) {
                    const u32 en = e.r32(s + 0x38);
                    e.w32(en, R + 0xC);
                    e.w32(s + 0x38, en + 4);
                } else {
                    const u32 en = e.r32(s + 0x38);
                    if (vb > en) c.inv();
                    call_v(e, ::game::exe::fn::other::BSP_UnitController_NodePtrVector_InsertOne, s + 0x30, {F + 0xB8, s + 0x30, en, F + 0xD8});
                }
                c.push4(0xC8, F + 0xC4, ::game::exe::fn::files::BSP_GameResource_Type54List_InsertOne, 0xDC);
            }
            if (it >= e.r32(cont + 8)) c.inv();
            it += 8;
        }
    }
    {
        const u32 vb = e.r32(s + 0x34);
        const u32 n30 = vb ? sz4(vb, e.r32(s + 0x38)) : 0u;
        const u32 gb = e.r32(s + 0x330);
        const u32 n330 = gb ? (u32)((i32)(e.r32(s + 0x334) - gb) >> 4) : 0u;
        call_v(e, ::game::exe::fn::other::BSP_DynShapeDescVector_ResizeWithDefault, F + 0x50, {n330 + n30});
    }
    // body desc tai F+118h
    for (u32 o : {0x11Cu, 0x120u, 0x124u, 0x128u, 0x14Cu, 0x13Cu, 0x12Cu}) e.wf(F + o, 1.0f);
    for (u32 o : {0x148u, 0x144u, 0x140u, 0x138u, 0x134u, 0x130u, 0x158u, 0x154u, 0x150u, 0x164u, 0x160u, 0x15Cu,
                  0x170u, 0x16Cu, 0x168u, 0x178u, 0x17Cu})
        e.wf(F + o, 0.0f);
    c.w(0x190, 0); c.w(0x194, 0); c.w(0x198, 0);
    e.w8(F + 0x118, 0);
    c.w(0x174, 0);
    e.wf(F + 0x180, 1000.0f); e.wf(F + 0x184, 1000.0f);
    c.w(0x18C, 0); c.w(0x188, 0);
    for (u32 i = 0, off = 0;; ++i, off += 0x48) {   // shape desc V50 cho moi note trong self+30h
        const u32 vb = e.r32(s + 0x34);
        if (!vb || i >= sz4(vb, e.r32(s + 0x38))) break;
        const u32 gs = call_i(e, ::game::exe::fn::settings::get, 0, {});
        c.chkd(0x50, i, 72);
        e.w32(c.r(0x54) + off + 4, x87copy(e.r32(gs + 56 * lvl + 0x514)));
        {
            const u32 b = e.r32(s + 0x34);
            if (!b || i >= sz4(b, e.r32(s + 0x38))) c.inv();
        }
        const u32 ps = e.r32(s + 0x34) + 4 * i;
        c.chkd(0x50, i, 72);
        e.w32(c.r(0x54) + off + 0x14, e.r32(ps));
        c.chk4(0xC8, i);
        const u32 R = e.r32(c.r(0xCC) + 4 * i);
        const u32 t0 = e.r32(R + 0x14), t1 = e.r32(R + 0x18), t2 = e.r32(R + 0x1C);
        c.chkd(0x50, i, 72);
        {
            const u32 a = c.r(0x54) + off + 0x3C;
            e.w32(a, t0); e.w32(a + 4, t1); e.w32(a + 8, t2);
        }
        c.chkd(0x50, i, 72);
        e.w32(c.r(0x54) + off + 0xC, 0xD);
        c.chkd(0x50, i, 72);
        e.w32(c.r(0x54) + off + 8, 1);
        u32 fl = 0;
        {
            const u32 C = c.cls();
            const u32 ty = call_i(e, vfn(e, C, 0x1C), C, {});
            switch (ty - 7) {   // jump table 939C90
            case 0: fl = 0x40; break;
            case 1: fl = 0x2000; break;
            case 2: fl = 0x20; break;
            case 3: fl = e.r8(c.cls() + 0x808) ? 0x1000u : 0x800u; break;
            case 4: fl = 0x400; break;
            case 5: fl = e.r8(c.cls() + 0x808) ? 0x200u : 0x100u; break;
            case 6: fl = 0x10; break;
            case 7: fl = 0x80; break;
            default: break;
            }
        }
        c.chkd(0x50, i, 72);
        c.chkd(0x50, i, 72);
        const u32 d = c.r(0x54) + off;
        e.w32(d + 0xC, e.r32(d + 0xC) | fl);
        c.chkd(0x50, i, 72);
        c.pa_push(c.r(0x54) + off);
    }
    // ---- kinh tiem vong (shape thu 2: desc tai F+1B8h, con tro F+1B8h vao mang shape)
    {
        const u32 peri = call_i(e, ::game::exe::fn::node::find, c.model(), {::game::exe::var::text::periszkop});   // "periszkop"
        c.w(0x18, peri);
        const u32 C = c.cls();
        if (!(e.rf(C + 0x510) > 0.0f) && !(e.rf(C + 0x514) > 0.0f) && peri) {
            c.w(0x1C8, 4);
            e.wf(F + 0x1B8, 0.0f); e.wf(F + 0x1BC, 0.0f);
            c.w(0x1C0, 0); c.w(0x1C4, 0); c.w(0x1CC, 0);
            e.wf(F + 0x1F0, 1.0f); e.wf(F + 0x1E0, 1.0f); e.wf(F + 0x1D0, 1.0f);
            for (u32 o : {0x1ECu, 0x1E8u, 0x1E4u, 0x1DCu, 0x1D8u, 0x1D4u, 0x1FCu, 0x1F8u, 0x1F4u}) e.wf(F + o, 0.0f);
            u32 R = 0;
            if (c.note_find([&]() { return c.r(0x18); }, R)) {
                e.wf(F + 0x1BC, 1.0f);
                e.w32(s + 0x18, R + 0xC);
                c.w(0x1CC, R + 0xC);
                const u32 mat = call_i(e, ::game::exe::fn::ship::movePeriscope, c.r(0x18), {});
                call_v(e, ::game::exe::fn::planes::makePhysicsPose, F + 0x1D0, {mat});
                const float t0 = e.rf(R + 0x14), t1 = e.rf(R + 0x18), t2 = e.rf(R + 0x1C);
                c.w(0x1C0, 2); c.w(0x1C4, 5);
                e.wf(F + 0x1F4, (float)xr((double)t0 + (double)e.rf(F + 0x1F4)));
                e.wf(F + 0x1F8, (float)xr((double)e.rf(F + 0x1F8) + (double)t1));
                e.wf(F + 0x1FC, (float)xr((double)t2 + (double)e.rf(F + 0x1FC)));
                e.w32(s + 0x390, x87copy(c.r(0x1F8)));
                c.pa_push(F + 0x1B8);
            }
        }
    }
    // ---- than tau: body + quan tinh
    {
        u32 u = c.unit();
        if (e.r8(u + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, u, {});
        call_v(e, ::game::exe::fn::planes::makePhysicsPose, F + 0x12C, {u + 0xCC});
        u = c.unit();
        const u32 C = e.r32(u + 0x538);
        c.w(0x11C, x87copy(e.r32(C + 0xB0)));
        c.w(0x120, 0); c.w(0x124, 0); c.w(0x128, 0);
        e.wf(F + 0x17C, 1.0f);
        c.w(0x18C, u);
        c.w(0x188, s + 0x20);
        if (100.0f > e.rf(F + 0x11C)) e.w8(F + 0x118, 1);
        const u32 G = e.r32(::game::exe::var::theGame);
        const u32 body = call_i(e, ::game::exe::fn::other::Dyn_World_CreateBody, e.r32(G + 0x18), {F + 0x118});
        e.w32(s + 0x2C, body);
        call_v(e, ::game::exe::fn::ship::sprayAbove, body, {F + 0x210, F + 0x204});
        const float a0 = (float)xr((double)e.rf(F + 0x204) - (double)e.rf(F + 0x210));
        const float a1 = (float)xr((double)e.rf(F + 0x208) - (double)e.rf(F + 0x214));
        const float a2 = (float)xr((double)e.rf(F + 0x20C) - (double)e.rf(F + 0x218));
        const float s0 = (float)xr((double)a0 * a0), s1 = (float)xr((double)a1 * a1), s2 = (float)xr((double)a2 * a2);
        const u32 gs = call_i(e, ::game::exe::fn::settings::get, 0, {});
        const u32 ga = gs + 56 * lvl + 0x500;
        float i0 = (float)xr((double)s2 + s1), i1 = (float)xr((double)s2 + s0), i2 = (float)xr((double)s0 + s1);
        const float m = (float)xr((double)e.rf(c.cls() + 0xB0) / 12.0);
        i0 = (float)xr((double)m * i0);
        i1 = (float)xr((double)m * i1);
        i2 = (float)xr((double)m * i2);
        i0 = (float)xr((double)e.rf(ga) * i0);
        i1 = (float)xr((double)e.rf(ga + 4) * i1);
        i2 = (float)xr((double)e.rf(ga + 8) * i2);
        e.wf(F + 0x90, i0); e.wf(F + 0x94, i1); e.wf(F + 0x98, i2);
        call_v(e, ::game::exe::fn::other::Dyn_Body_SetInertia, e.r32(s + 0x2C), {F + 0x90});
    }
    // ---- don dep
    if (c.r(0x190)) call_v(e, ::game::exe::fn::crt::free, 0, {c.r(0x190)});
    if (c.r(0xCC)) call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {c.r(0xCC)});
    if (c.r(0x54)) call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {c.r(0x54)});
    if (c.r(0xF8)) call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {c.r(0xF8)});
    e.local_release(mk);
}

template <class E>
int dispatch6_d937c90(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    (void)e; (void)self; (void)eax; (void)st0; (void)A; (void)F;
    switch (fn) {
    case ::game::exe::fn::ships::BSP_UnitController_BuildSubObjectsAndHullBody: unit_build_subobjects_hull(e, self); return 0;
    default: return 1;
    }
}

}  // namespace phy
