// ma_part_anim.cpp - port_model_anim_1211, nhom "anim" (claude3 subagent, 11/12/2026).
// Plane actuator channels, AnimationNameTree (MSVC STL red-black tree, checked iterators), anim start helpers.
// Every port: exe address + asm summary in the comment. Float math in float (= x87 PC24 of the device thread);
// PC53 callers are accepted by threshold. Reused (NOT rewritten): 0x7C6820 / 0xB76CE0 -> reuse/anim_drive (ad_drive /
// ad_track_sample, PC24/PC53 variant chosen like the *_auto exports). CHUA THU trong game.
#include "ma_internal.h"

namespace ma {
namespace {

// x64 (harness / native64): no caller CW to read -> PC24 variant (device thread, CW 007F) unless
// ma_anim_set_pc53(1) selects the PC53 (worker thread, CW 027F) variant (harness run with --fpcw pc53).
int g_pc53 = 0;
// x87 precision of the caller (x86 game hook: fnstcw at the hook).
inline bool caller_pc53() {
#if defined(_M_IX86) && defined(_MSC_VER)
    unsigned short cw;
    __asm fnstcw cw
    return (cw & 0x300) != 0;
#else
    return g_pc53 != 0;
#endif
}

// fld dword / fstp dword copy: exact except a signalling NaN comes out quiet (x87 load converts it).
inline u32 fcopy(u32 v) {
    if ((v & 0x7F800000u) == 0x7F800000u && (v & 0x7FFFFFu) && !(v & 0x400000u)) v |= 0x400000u;
    return v;
}

// _memcpy 0xBF7680 (non-overlapping uses only) / _memset 0xBF79F0, inline on guest memory.
inline void g_memcpy(const X& x, u32 dst, u32 src, u32 n) {
    for (u32 i = 0; i < n; ++i) x.B(dst + i) = x.B(src + i);
}
inline void g_memset(const X& x, u32 dst, u8 v, u32 n) {
    for (u32 i = 0; i < n; ++i) x.B(dst + i) = v;
}

// __stricmp 0xBF7FBF, C locale path (__locale_changed == 0): ASCII fold A-Z, return difference (sign used).
inline int g_stricmp(const X& x, u32 a, u32 b) {
    for (;;) {
        int ca = x.B(a++), cb = x.B(b++);
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb || ca == 0) return ca - cb;
    }
}

// 0x443D00 BSP_NativeString_LessCaseInsensitive stdcall(a*, b*) ret 8 -> AL. String = {len, char* p}.
//   a.len == 0: b.len != 0;  b.len == 0: false;  else stricmp(a.p, b.p) < 0.
inline bool str_less(const X& x, u32 a, u32 b) {
    if (x.U(a) == 0) return x.U(b) != 0;
    if (x.U(b) == 0) return false;
    return g_stricmp(x, x.U(a + 4), x.U(b + 4)) < 0;
}

// _invalid_parameter_noinfo 0xBF6713 (checked-iterator failure; returns in the harness, terminates in game).
inline void invalid_param(const X& x) { x.call(0xBF6713, 0); }

// Pool free of a NativeString buffer: SizedStoragePool_GetSingleton 0x419CC0() -> ReturnBlock 0xBD1510(pool; p, n, 1).
inline void pool_return(const X& x, u32 p, u32 n) {
    const u32 pool = x.call(0x419CC0, 0);
    x.call(0xBD1510, pool, {p, n, 1});
}

// "dst = src" of NativeString (dst != src checked by the caller): Resize 0x41DD40(dst; src.len, 1);
//   if src.len: memcpy(dst.p, src.p, dst.len).
inline void str_copy(const X& x, u32 dst, u32 src) {
    x.call(0x41DD40, dst, {x.U(src), 1});
    if (x.U(src)) g_memcpy(x, x.U(dst + 4), x.U(src + 4), x.U(dst));
}

// ---------------------------------------------------------------------------------------------- RB tree node
// Node (1Ch): +0 left, +4 parent, +8 right, +0Ch key {len, p}, +14h value, +18h color (0 red, 1 black), +19h isnil.
// Tree: +0 proxy, +4 head (isnil 1; head.parent = root, head.left = min, head.right = max), +8 size.
// Iterator (checked): {+0 container, +4 node}.
inline u32 L(const X& x, u32 n) { return x.U(n); }
inline u32 P(const X& x, u32 n) { return x.U(n + 4); }
inline u32 R(const X& x, u32 n) { return x.U(n + 8); }
inline bool nil(const X& x, u32 n) { return x.B(n + 0x19) != 0; }

// 0xB76970 STL_AnimationNameTree_RotateLeft thiscall(tree, a) ret 4.
inline void rot_left(const X& x, u32 tree, u32 a) {
    const u32 b = R(x, a);
    x.U(a + 8) = L(x, b);
    if (!nil(x, L(x, b))) x.U(L(x, b) + 4) = a;
    x.U(b + 4) = P(x, a);
    const u32 head = x.U(tree + 4);
    if (a == P(x, head)) x.U(head + 4) = b;
    else if (a == L(x, P(x, a))) x.U(P(x, a)) = b;
    else x.U(P(x, a) + 8) = b;
    x.U(b) = a;
    x.U(a + 4) = b;
}
// 0xB769C0 STL_AnimationNameTree_RotateRight thiscall(tree, a) ret 4.
inline void rot_right(const X& x, u32 tree, u32 a) {
    const u32 b = L(x, a);
    x.U(a) = R(x, b);
    if (!nil(x, R(x, b))) x.U(R(x, b) + 4) = a;
    x.U(b + 4) = P(x, a);
    const u32 head = x.U(tree + 4);
    if (a == P(x, head)) x.U(head + 4) = b;
    else if (a == R(x, P(x, a))) x.U(P(x, a) + 8) = b;
    else x.U(P(x, a)) = b;
    x.U(b + 8) = a;
    x.U(a + 4) = b;
}

// 0xB76910 STL_AnimationNameTree_LowerBound thiscall(tree, key*) ret 4 -> first node with !(node.key < key).
inline u32 lower_bound(const X& x, u32 tree, u32 key) {
    u32 res = x.U(tree + 4);
    u32 n = P(x, res);
    while (!nil(x, n)) {
        if (str_less(x, n + 0xC, key)) n = R(x, n);
        else { res = n; n = L(x, n); }
    }
    return res;
}

// 0xB76AE0 (iterator ++, checked) thiscall(it). it.cont == 0 -> invalid_param (continues); node isnil ->
// invalid_param (tail); right subtree -> its leftmost; else climb while node == parent.right.
inline void iter_inc(const X& x, u32 it) {
    if (x.U(it) == 0) invalid_param(x);
    const u32 n = x.U(it + 4);
    if (nil(x, n)) { invalid_param(x); return; }
    u32 r = R(x, n);
    if (!nil(x, r)) {
        while (!nil(x, L(x, r))) r = L(x, r);
        x.U(it + 4) = r;
        return;
    }
    u32 p = P(x, n);
    while (!nil(x, p) && x.U(it + 4) == R(x, p)) {
        x.U(it + 4) = p;
        p = P(x, p);
    }
    x.U(it + 4) = p;
}

}  // namespace

// ================================================================================================ actuator
// 0x7C6820 BSP_Plane_DriveActuatorChannels thiscall(plane, float dt) ret 4 - REUSE ad_drive (reuse/anim_drive, bit
// exact vs exe in Unicorn). The 12 callees go back to the exe through x.call (hooks below); 0x7C1180 out buffer is a
// guest Local. Vanilla 0x7B91C0 call (WINGSWEEP2 patches it in the modded exe; the hybrid hook keeps that patch path).
namespace {
struct DriveCtx { const X* x; MaCalls* c; };
const X& dx(void* ctx) { return *static_cast<DriveCtx*>(ctx)->x; }
void h_base(void* ctx, uint32_t p, float dt) { dx(ctx).call(0x956600, p, {fb(dt)}); }
void h_e80(void* ctx, uint32_t o, float dt) { dx(ctx).call(0x7E27B0, o, {fb(dt)}); }
uint8_t h_v38(void* ctx, uint32_t o) { const X& x = dx(ctx); return static_cast<uint8_t>(x.call(x.vfn(o, 0x38), o)); }
uint32_t h_g(void* ctx) { return dx(ctx).call(0x42E740, 0); }
uint32_t h_b704(void* ctx, uint32_t o) { return dx(ctx).call(0xB70490, o); }
uint32_t h_v48(void* ctx, uint32_t o) { const X& x = dx(ctx); return x.call(x.vfn(o, 0x48), o); }
void h_1180(void* ctx, uint32_t self, float* out4, uint32_t a) {
    DriveCtx* d = static_cast<DriveCtx*>(ctx);
    const X& x = *d->x;
    alignas(16) u8 hb[16];
    Local b(d->c, hb, 16);
    for (u32 i = 0; i < 4; ++i) x.F(b.addr + 4 * i) = out4[i];
    x.call(0x7C1180, self, {b.addr, a});
    for (u32 i = 0; i < 4; ++i) out4[i] = x.F(b.addr + 4 * i);
}
void h_sel(void* ctx, uint32_t blk) { dx(ctx).call(0x7DE9A0, blk); }
uint8_t h_2f(void* ctx, uint32_t p, uint8_t*) { return static_cast<uint8_t>(dx(ctx).call(0x7B91C0, p, {0x2F, 0})); }
void h_4dd0(void* ctx, uint32_t p, float dt) { dx(ctx).call(0x7C4DD0, p, {fb(dt)}); }
void h_414(void* ctx, uint32_t p) { dx(ctx).call(0x414DB0, p); }
void h_3700(void* ctx, uint32_t p) { dx(ctx).call(0x7C3700, p); }
}  // namespace
MA_DEF(plane_drive_actuators) {
    MA_X;
    DriveCtx d{&x, c_};
    const AdDriveHooks h{&d, h_base, h_e80, h_v38, h_g, h_b704, h_v48, h_1180, h_sel, h_2f, h_4dd0, h_414, h_3700};
    if (caller_pc53()) ad_drive_pc53(r_, n_, ecx, bf(a[0]), &h);
    else ad_drive(r_, n_, ecx, bf(a[0]), &h);
    return 0;
}

// 0xB76CE0 BSP_AnimTrack_Sample thiscall(track, float t) ret 4 -> ST0 - REUSE ad_track_sample.
MA_DEF(anim_track_sample) {
    MA_X;
    *st0 = caller_pc53() ? ad_track_sample_pc53(r_, n_, ecx, bf(a[0])) : ad_track_sample(r_, n_, ecx, bf(a[0]));
    return 0;
}

// 0x7DE1E0 BSP_PlaneActuatorChannel_Step thiscall(ch, float dt) ret 4. Same law as anim_drive channel_step (static
// there, not exported) and migrate/anim/actuator_core act_channel_step: pos = [ch+4], target = [ch+1].
//   (pos == 1 ordered && target) || (pos == 0 ordered && !target): [ch+8] = 0, return.
//   [ch+8] = 1; step = fstp(speed[ch+0Ch] * (target ? 1 : -1) * dt); p = fstp(step + pos); clamp [0, 1] (comiss:
//   NaN kept); [ch+4] = p; [ch+18h] = clock [0xF876A4].
template <class Rt> static void act_step(const X& x, u32 ch, float dt) {
    const float pos = x.F(ch + 4);
    const u8 tgt = x.B(ch + 1);
    if ((pos == 1.0f && tgt) || (pos == 0.0f && !tgt)) { x.B(ch + 8) = 0; return; }
    x.B(ch + 8) = 1;
    const float dir = tgt ? 1.0f : -1.0f;
    const float step = static_cast<float>(Rt(x.F(ch + 0xC)) * dir * dt);
    float p = static_cast<float>(Rt(step) + pos);
    if (0.0f > p) p = 0.0f;
    else if (p > 1.0f) p = 1.0f;
    x.F(ch + 4) = p;
    x.U(ch + 0x18) = x.U(0xF876A4);
}
MA_DEF(actuator_channel_step) {
    MA_X;
    if (caller_pc53()) act_step<double>(x, ecx, bf(a[0]));
    else act_step<float>(x, ecx, bf(a[0]));
    return 0;
}

// 0x7B8860 BSP_ActuatorBlock_SetGearChannelInstant thiscall(blk, u8 tgt) ret 4. v = tgt ? 1 : 0;
//   unless ([blk+29h] == tgt && [blk+2Ch] == v ordered): [blk+2Ch] = v, [blk+29h] = tgt, [blk+30h] = 1;
//   [blk+30h] != 0 -> [blk+11h] = 1. EAX untouched (void).
MA_DEF(actuator_set_gear_instant) {
    MA_X;
    const u8 t = static_cast<u8>(a[0]);
    const float v = t ? 1.0f : 0.0f;
    if (!(x.B(ecx + 0x29) == t && x.F(ecx + 0x2C) == v)) {
        x.F(ecx + 0x2C) = v;
        x.B(ecx + 0x29) = t;
        x.B(ecx + 0x30) = 1;
    }
    if (x.B(ecx + 0x30)) x.B(ecx + 0x11) = 1;
    return 0;
}

// 0x7EABC0 BSP_PlaneActuatorBlock_Construct thiscall(blk, plane) ret 4 -> EAX blk (SEH frame: stack only).
//   base: [0] = CFD99Ch, [4..0Ch] = 0, b[10h] = 0, b[11h] = 1, [14h] = 0, [18h] = 2;
//   TickSubnode_Reparent 0x876020(plane ? plane+310h : 0; blk); [0] = D0862Ch; [1Ch] = plane;
//   channels +28h/+44h/+60h: b[ch] = 0, b[ch+8] = 1, f[ch+18h] = -1; f[7Ch] = -1.
//   NativeString S{0,0}: Resize(&S; 7, 1); S.p -> memcpy(S.p, "?" @CE4830h, S.len + 1).
//   [20h] = node = [[[plane+360h] ? +160h : 0] + 0Ch]; an = [node+130h]:
//     0 -> [24h] = -1; else [24h] = 0xB78670([an+2Ch]; &S) and from o = [plane+538h]:
//       b[o+5D4h]: gear  +28h = 1, +29h = 0, f+2Ch = 0, +38h = [o+5CCh], +3Ch = [o+5C8h], f+34h = 1 / f[o+5D0h]
//       b[o+5F4h]: bay   +60h ...  from 5F0h/5ECh/5E8h;   b[o+5E4h]: wing +44h ... from 5E0h/5DCh/5D8h.
//   S.p -> pool_return(S.p, S.len + 1).
MA_DEF(plane_actuator_block_construct) {
    MA_X;
    const u32 s = ecx, plane = a[0];
    x.U(s) = 0xCFD99C;
    x.U(s + 4) = 0; x.U(s + 8) = 0; x.U(s + 0xC) = 0;
    x.B(s + 0x10) = 0; x.B(s + 0x11) = 1;
    x.U(s + 0x14) = 0; x.U(s + 0x18) = 2;
    x.call(0x876020, plane ? plane + 0x310 : 0, {s});
    x.U(s) = 0xD0862C;
    x.U(s + 0x1C) = plane;
    x.B(s + 0x28) = 0; x.B(s + 0x30) = 1; x.F(s + 0x40) = -1.0f;
    x.B(s + 0x44) = 0; x.B(s + 0x4C) = 1; x.F(s + 0x5C) = -1.0f;
    x.B(s + 0x60) = 0; x.B(s + 0x68) = 1; x.F(s + 0x78) = -1.0f;
    x.F(s + 0x7C) = -1.0f;
    alignas(16) u8 hs[8];
    Local S(c_, hs, 8);
    x.U(S.addr) = 0; x.U(S.addr + 4) = 0;
    x.call(0x41DD40, S.addr, {7, 1});
    if (x.U(S.addr + 4)) g_memcpy(x, x.U(S.addr + 4), 0xCE4830, x.U(S.addr) + 1);
    const u32 o360 = x.U(x.U(s + 0x1C) + 0x360);
    const u32 node = x.U((o360 ? x.U(o360 + 0x160) : 0) + 0xC);
    x.U(s + 0x20) = node;
    const u32 an = x.U(node + 0x130);
    if (!an) {
        x.U(s + 0x24) = 0xFFFFFFFFu;
    } else {
        x.U(s + 0x24) = x.call(0xB78670, x.U(an + 0x2C), {S.addr});
        const u32 o = x.U(x.U(s + 0x1C) + 0x538);
        struct Ch { u32 flag, ch, base; };
        static const Ch kCh[3] = {{0x5D4, 0x28, 0x5C8}, {0x5F4, 0x60, 0x5E8}, {0x5E4, 0x44, 0x5D8}};
        for (const Ch& k : kCh) {
            if (!x.B(o + k.flag)) continue;
            const float v = bf(fcopy(x.U(o + k.base + 8)));
            x.B(s + k.ch) = 1;
            x.B(s + k.ch + 1) = 0;
            x.F(s + k.ch + 4) = 0.0f;
            x.U(s + k.ch + 0x10) = x.U(o + k.base + 4);
            x.U(s + k.ch + 0x14) = x.U(o + k.base);
            x.F(s + k.ch + 0xC) = 1.0f / v;
        }
    }
    if (x.U(S.addr + 4)) pool_return(x, x.U(S.addr + 4), x.U(S.addr) + 1);
    return s;
}

// ================================================================================================ anim start
// 0x4B0F80 BSP_Soldier_StartAnimation thiscall(sol, name*, u8 loop, u8 force) ret 0Ch (void).
//   b[sol+18Ch] == 0 -> return. node = [[[sol+178h]+160h]+0Ch]; idx = 0xB78670([[node+130h]+2Ch]; name);
//   idx == [sol+190h] && !force -> skip to the end. [190h] = idx; f[194h] = 0xB6DC90(node; idx) (ST0, AnimatorRegistry
//   GetFloat = length); f[198h] = *0x444BE0([sol+188h]+28h; name); r = (loop && f[194h] > 0) ?
//   Random_UniformFloatRange 0xBD2F10(0; 0, f[194h]) : 0; f[1A8h] = r; vcall [[node]+24h](node; idx, r, 1);
//   [19Ch..1A4h] = [0A4h..0ACh]. End: b[1ADh] = loop.
MA_DEF(soldier_start_animation) {
    MA_X;
    const u32 s = ecx, name = a[0];
    const u8 loop = static_cast<u8>(a[1]);
    if (!x.B(s + 0x18C)) return 0;
    auto node_of = [&]() { return x.U(x.U(x.U(s + 0x178) + 0x160) + 0xC); };
    const u32 idx = x.call(0xB78670, x.U(x.U(node_of() + 0x130) + 0x2C), {name});
    if (!(x.U(s + 0x190) == idx && static_cast<u8>(a[2]) == 0)) {
        x.U(s + 0x190) = idx;
        x.F(s + 0x194) = x.callf(0xB6DC90, node_of(), {idx});
        const u32 pf = x.call(0x444BE0, x.U(s + 0x188) + 0x28, {name});
        x.U(s + 0x198) = fcopy(x.U(pf));
        float r = 0.0f;
        if (loop) {
            const float len = x.F(s + 0x194);
            if (len > 0.0f) r = x.callf(0xBD2F10, 0, {fb(0.0f), fb(len)});
        }
        x.F(s + 0x1A8) = r;
        const u32 nd = node_of();
        x.call(x.vfn(nd, 0x24), nd, {x.U(s + 0x190), fcopy(fb(r)), 1});
        for (u32 i = 0; i < 3; ++i) x.U(s + 0x19C + 4 * i) = fcopy(x.U(s + 0xA4 + 4 * i));
    }
    x.B(s + 0x1AD) = loop;
    return 0;
}

// 0x470C90 BSP_AnimClass_CreateEntity thiscall(cls) -> EAX entity (SEH frame: stack only).
//   p = operator_new 0xBF55BE(194h); memset(p, 0, 194h); p ? (ClassEntity37_ConstructBase 0x489F30(p);
//   [p] = CE5A20h, [p+10h] = CE5A08h, [p+24h] = CE5A00h, [p+0C4h] = 3Eh) : p = 0;
//   ClassEntity_SetClass 0x47B9E0(p; cls); [p+188h] = cls.
MA_DEF(anim_class_create_entity) {
    MA_X;
    u32 p = x.call(0xBF55BE, 0, {0x194});
    g_memset(x, p, 0, 0x194);
    if (p) {
        x.call(0x489F30, p);
        x.U(p) = 0xCE5A20;
        x.U(p + 0x10) = 0xCE5A08;
        x.U(p + 0x24) = 0xCE5A00;
        x.U(p + 0xC4) = 0x3E;
    } else {
        p = 0;
    }
    x.call(0x47B9E0, p, {ecx});
    x.U(p + 0x188) = ecx;
    return p;
}

// 0x471F60 BSP_AnimClassRegistry_Index thiscall(map, key*) ret 4 -> EAX &value (map<NativeString, u32>::operator[]).
//   it = 0x471190(map; key) (lower_bound); map == 0 -> invalid_param; it == head || key < it.key:
//     pair{key copy, 0} (Local: {0,0} + str_copy, value = 0); it = 0x471D20(map; &out, map, it, &pair).node
//     (insert with hint, ret 10h); pair.p -> pool_return(pair.p, pair.len + 1).
//   checks: cont == 0 / node == head -> invalid_param. EAX = node + 14h.
MA_DEF(anim_class_registry_index) {
    MA_X;
    const u32 key = a[0];
    u32 cont = ecx;
    u32 node = x.call(0x471190, ecx, {key});
    if (ecx == 0) invalid_param(x);
    if (node == x.U(ecx + 4) || str_less(x, key, node + 0xC)) {
        alignas(16) u8 hp[12], ho[8];
        Local pr(c_, hp, 12);
        Local out(c_, ho, 8);
        x.U(pr.addr) = 0; x.U(pr.addr + 4) = 0;
        if (pr.addr != key) str_copy(x, pr.addr, key);
        x.U(pr.addr + 8) = 0;
        const u32 r = x.call(0x471D20, ecx, {out.addr, ecx, node, pr.addr});
        cont = x.U(r);
        node = x.U(r + 4);
        if (x.U(pr.addr + 4)) pool_return(x, x.U(pr.addr + 4), x.U(pr.addr) + 1);
    }
    if (cont == 0) invalid_param(x);
    if (node == x.U(cont + 4)) invalid_param(x);
    return node + 0x14;
}

// 0x88B4B0 entity_start_anim thiscall(ent, name*, float t) ret 8 (void). b[ent+70Ch] = 1;
//   ent+714h != name -> str_copy(ent+714h, name); f[ent+710h] = clock [0xF876A4] - t.
MA_DEF(entity_start_anim) {
    MA_X;
    x.B(ecx + 0x70C) = 1;
    if (ecx + 0x714 != a[0]) str_copy(x, ecx + 0x714, a[0]);
    x.F(ecx + 0x710) = x.F(0xF876A4) - bf(a[1]);
    return 0;
}

// 0x8C2E00 BSP_LuaBinding_StartVehicleAnim thiscall(L) -> EAX result count. Lua(ent, [name], [t]).
//   S{0,0}: Resize(&S; 1Eh, 1); S.p -> memcpy(S.p, @D14D64h, S.len+1), pool_return(S.p, S.len+1) (S keeps the stale
//   {len, p}: exe behaviour); owner = LuaStateOwner_ConstructBorrowed 0xB66C00(&own; L); OpenCallFrame 0xB679B0(&own;
//   &cf); ent = ObjectHandle_FromLuaTable 0x888AA0(ArgumentAt 0xB677E0(&cf; &a0, 0)); Destruct 0xB67700(&a0);
//   ReadDword0C 0xB663F0(&cf) >= 2 && IsString 0xB660A0(Arg(&a1, 1)) -> name = GetString 0xB662B0(Arg(&a2, 1)) else
//   "" @CE3A0Ch; Assign 0x41E870(&S; name); destruct a2 / a1 if built; count >= 3 -> t = (float) GetNumber 0xB66270
//   (Arg(&a3, 2)) else 0; destruct a3; 0x88B4B0(ent; &S, t); n = ResultCount 0xB66400(&cf); S.p -> pool_return;
//   Destruct(&cf); LuaStateOwner_Close 0xB669A0(&own). EAX = n.
MA_DEF(lua_start_vehicle_anim) {
    MA_X;
    alignas(16) u8 hS[8], hcf[0x14], h0[0x14], h1[0x14], h2[0x14], h3[0x14], hown[0x4C0];
    Local S(c_, hS, 8), cf(c_, hcf, 0x14), a0(c_, h0, 0x14), a1(c_, h1, 0x14), a2(c_, h2, 0x14), a3(c_, h3, 0x14),
        own(c_, hown, 0x4C0);
    x.U(S.addr) = 0; x.U(S.addr + 4) = 0;
    x.call(0x41DD40, S.addr, {0x1E, 1});
    if (const u32 p = x.U(S.addr + 4)) {
        const u32 n = x.U(S.addr) + 1;
        g_memcpy(x, p, 0xD14D64, n);
        pool_return(x, p, n);
    }
    x.call(0xB66C00, own.addr, {ecx});
    x.call(0xB679B0, own.addr, {cf.addr});
    const u32 ent = x.call(0x888AA0, x.call(0xB677E0, cf.addr, {a0.addr, 0}));
    x.call(0xB67700, a0.addr);
    u32 flags = 0, name = 0xCE3A0C;
    if (static_cast<int32_t>(x.call(0xB663F0, cf.addr)) >= 2) {
        const u32 r1 = x.call(0xB677E0, cf.addr, {a1.addr, 1});
        flags = 1;
        if (x.call(0xB660A0, r1) & 0xFF) {
            const u32 r2 = x.call(0xB677E0, cf.addr, {a2.addr, 1});
            flags = 3;
            name = x.call(0xB662B0, r2);
        }
    }
    x.call(0x41E870, S.addr, {name});
    if (flags & 2) { flags &= ~2u; x.call(0xB67700, a2.addr); }
    if (flags & 1) { flags &= ~1u; x.call(0xB67700, a1.addr); }
    float t = 0.0f;
    if (static_cast<int32_t>(x.call(0xB663F0, cf.addr)) >= 3) {
        const u32 r3 = x.call(0xB677E0, cf.addr, {a3.addr, 2});
        flags |= 4;
        t = x.callf(0xB66270, r3);
    }
    if (flags & 4) x.call(0xB67700, a3.addr);
    x.call(0x88B4B0, ent, {S.addr, fcopy(fb(t))});
    const u32 res = x.call(0xB66400, cf.addr);
    if (const u32 p = x.U(S.addr + 4)) pool_return(x, p, x.U(S.addr) + 1);
    x.call(0xB67700, cf.addr);
    x.call(0xB669A0, own.addr);
    return res;
}

// ================================================================================================ AnimationNameTree
// 0xB78F80 STL_AnimationNameTree_InitializeNode thiscall(node, left, parent, right, val*, u8 color) ret 14h -> EAX node.
//   [0] = left, [4] = parent, [8] = right; key = {0,0}; node+0Ch != val -> str_copy(node+0Ch, val);
//   [14h] = [val+8]; b[18h] = color; b[19h] = 0.
MA_DEF(tree_init_node) {
    MA_X;
    const u32 n = ecx, val = a[3];
    x.U(n) = a[0]; x.U(n + 4) = a[1]; x.U(n + 8) = a[2];
    x.U(n + 0xC) = 0; x.U(n + 0x10) = 0;
    if (n + 0xC != val) str_copy(x, n + 0xC, val);
    x.U(n + 0x14) = x.U(val + 8);
    x.B(n + 0x18) = static_cast<u8>(a[4]);
    x.B(n + 0x19) = 0;
    return n;
}

// 0xB790D0 STL_AnimationNameTree_LinkAndRebalance thiscall(tree, out_it*, u8 addLeft, where, val*) ret 10h -> EAX out.
//   (_Insert of MSVC _Tree) size >= 15555554h -> length_error throw: NOT ported (needs 357M nodes; the port calls
//   _invalid_parameter_noinfo 0xBF6713 instead). nn = NewNode 0xB79010(head, where, head, val, 0); ++size;
//   where == head: head.parent = head.left = head.right = nn; addLeft: where.left = nn (+ head.left if where was min);
//   else where.right = nn (+ head.right). Red-black fix-up (RotateLeft/Right inline); root black; out = {tree, nn}.
MA_DEF(tree_link_rebalance) {
    MA_X;
    const u32 t = ecx, out = a[0], where = a[2], val = a[3];
    if (x.U(t + 8) >= 0x15555554u) invalid_param(x);
    const u32 head0 = x.U(t + 4);
    const u32 nn = x.call(0xB79010, t, {head0, where, head0, val, 0});
    x.U(t + 8) += 1;
    if (where == x.U(t + 4)) {
        x.U(x.U(t + 4) + 4) = nn;
        x.U(x.U(t + 4)) = nn;
        x.U(x.U(t + 4) + 8) = nn;
    } else if (static_cast<u8>(a[1])) {
        x.U(where) = nn;
        if (where == x.U(x.U(t + 4))) x.U(x.U(t + 4)) = nn;
    } else {
        x.U(where + 8) = nn;
        if (where == x.U(x.U(t + 4) + 8)) x.U(x.U(t + 4) + 8) = nn;
    }
    u32 n = nn;
    while (x.B(P(x, n) + 0x18) == 0) {
        const u32 p = P(x, n);
        const u32 g = P(x, p);
        if (p == L(x, g)) {
            const u32 y = R(x, g);
            if (x.B(y + 0x18) == 0) {
                x.B(p + 0x18) = 1; x.B(y + 0x18) = 1;
                x.B(P(x, P(x, n)) + 0x18) = 0;
                n = P(x, P(x, n));
            } else {
                if (n == R(x, p)) { n = p; rot_left(x, t, n); }
                x.B(P(x, n) + 0x18) = 1;
                x.B(P(x, P(x, n)) + 0x18) = 0;
                rot_right(x, t, P(x, P(x, n)));
            }
        } else {
            const u32 y = L(x, g);
            if (x.B(y + 0x18) == 0) {
                x.B(p + 0x18) = 1; x.B(y + 0x18) = 1;
                x.B(P(x, P(x, n)) + 0x18) = 0;
                n = P(x, P(x, n));
            } else {
                if (n == L(x, p)) { n = p; rot_right(x, t, n); }
                x.B(P(x, n) + 0x18) = 1;
                x.B(P(x, P(x, n)) + 0x18) = 0;
                rot_left(x, t, P(x, P(x, n)));
            }
        }
    }
    x.B(P(x, x.U(t + 4)) + 0x18) = 1;
    x.U(out + 4) = nn;
    x.U(out) = t;
    return out;
}

// 0xB78310 STL_AnimationNameTree_Find thiscall(tree, out_it*, key*) ret 8 -> EAX out.
//   lb = LowerBound(tree, key) (inline 0xB76910); tree == 0 -> invalid_param; out = (lb == head || key < lb.key) ?
//   {tree, head} : {tree, lb}.
MA_DEF(tree_find) {
    MA_X;
    const u32 t = ecx, out = a[0], key = a[1];
    const u32 lb = lower_bound(x, t, key);
    if (t == 0) invalid_param(x);
    u32 n = lb;
    if (lb == x.U(t + 4) || str_less(x, key, lb + 0xC)) n = x.U(t + 4);
    x.U(out) = t;
    x.U(out + 4) = n;
    return out;
}

// 0xB77710 STL_AnimationNameTree_AllocateHead cdecl() -> EAX node: p = operator_new 0xBF681B(1Ch);
//   [p] = 0 (if p), [p+4] = 0, [p+8] = 0 (if p+4 / p+8 != 0), b[p+18h] = 1, b[p+19h] = 0.
MA_DEF(tree_alloc_head) {
    MA_X;
    const u32 p = x.call(0xBF681B, 0, {0x1C});
    if (p) x.U(p) = 0;
    if (p + 4) x.U(p + 4) = 0;
    if (p + 8) x.U(p + 8) = 0;
    x.B(p + 0x18) = 1;
    x.B(p + 0x19) = 0;
    return p;
}

// 0xB79B00 BSP_AnimationRegistry_Destroy thiscall(reg) (void; SEH frame stack only). [reg] = D62EF4h;
//   FloatArray_Resize 0x818030(reg+14h; 0); _free 0xBF6989([reg+14h]); tree = reg+8, head = [reg+0Ch]:
//   erase 0xB798C0(tree; &out, tree, head.left, tree, head) (ret 14h); _free 0xBF65AC([tree+4]); [tree+4] = 0;
//   [tree+8] = 0; RefCounted_DestroyBase 0xBD30F0 inline: [reg] = CEB130h.
MA_DEF(anim_registry_destroy) {
    MA_X;
    const u32 r = ecx;
    x.U(r) = 0xD62EF4;
    x.call(0x818030, r + 0x14, {0});
    x.call(0xBF6989, 0, {x.U(r + 0x14)});
    const u32 head = x.U(r + 0xC), tree = r + 8;
    alignas(16) u8 ho[8];
    Local out(c_, ho, 8);
    x.call(0xB798C0, tree, {out.addr, tree, x.U(head), tree, head});
    x.call(0xBF65AC, 0, {x.U(tree + 4)});
    x.U(tree + 4) = 0;
    x.U(tree + 8) = 0;
    x.U(r) = 0xCEB130;
    return 0;
}

// 0xB776D0 BSP_AnimationNameTreeIterator_Increment thiscall(it) -> EAX it. Inline 0xB76AE0 (checked ++).
MA_DEF(tree_iter_increment) {
    MA_X;
    iter_inc(x, ecx);
    return ecx;
}

// ================================================================================================ other
// 0x8E6FB0 BSP_SessionMessage68_ConstructFromModifier thiscall(msg, mod*, u32 k) ret 8 -> EAX msg.
//   SessionMessage_ConstructBase 0x75B430(msg; 44h); [4] = 1; [0] = D03680h; string +3Ch = {0,0};
//   [18h] = [mod+4]; f[20h] = [mod+14h]; w[24h] = w[mod+0Ch]; w[26h] = w[mod+0Eh]; [28h] = [mod+10h]; [30h] = [mod+8];
//   f[34h] = [mod+18h]; [2Ch] = [mod+1Ch]; msg+3Ch != mod+20h -> str_copy(msg+3Ch, mod+20h);
//   w[1Ch] = (k == 0 && (e = [mod]) && (q = [e+8])) ? ([q+4] ? w[[q+4]+174h] : 0) : 0; [38h] = k.
MA_DEF(session_msg68_construct) {
    MA_X;
    const u32 m = ecx, mod = a[0], k = a[1];
    x.call(0x75B430, m, {0x44});
    x.U(m + 4) = 1;
    x.U(m) = 0xD03680;
    x.U(m + 0x3C) = 0; x.U(m + 0x40) = 0;
    x.U(m + 0x18) = x.U(mod + 4);
    x.U(m + 0x20) = fcopy(x.U(mod + 0x14));
    x.at<uint16_t>(m + 0x24) = x.at<uint16_t>(mod + 0xC);
    x.at<uint16_t>(m + 0x26) = x.at<uint16_t>(mod + 0xE);
    x.U(m + 0x28) = x.U(mod + 0x10);
    x.U(m + 0x30) = x.U(mod + 8);
    x.U(m + 0x34) = fcopy(x.U(mod + 0x18));
    x.U(m + 0x2C) = x.U(mod + 0x1C);
    if (m + 0x3C != mod + 0x20) str_copy(x, m + 0x3C, mod + 0x20);
    uint16_t w = 0;
    if (k == 0) {
        const u32 e = x.U(mod);
        if (e) {
            const u32 q = x.U(e + 8);
            if (q) {
                const u32 u = x.U(q + 4);
                w = u ? x.at<uint16_t>(u + 0x174) : 0;
            }
        }
    }
    x.at<uint16_t>(m + 0x1C) = w;
    x.U(m + 0x38) = k;
    return m;
}

// 0x876EC0 BSP_UnitInstance_SetModelGroupState thiscall(u, int st) ret 4 (void).
//   st > [u+358h] (signed) && [0xE188A8] && (g = [u+354h]) && [g+40h] >= 0:
//     !b[u+0C8h] -> EntityPose_RefreshWorld 0x414DB0(u); pos = f[u+0FCh..104h], zero = {0,0,0} (Locals);
//     PointAnnouncement_Create 0x49C940([[0xE188A8]+21D0h]; &pos, &zero, [[u+354h]+40h]).
//   [u+358h] = st; [u+360h] -> ModelGroups_SelectVisibleGroup 0x710BB0([u+360h]; st).
MA_DEF(unit_set_model_group_state) {
    MA_X;
    const u32 u = ecx;
    const int32_t st = static_cast<int32_t>(a[0]);
    if (st > x.I(u + 0x358) && x.U(0xE188A8) && x.U(u + 0x354) && x.I(x.U(u + 0x354) + 0x40) >= 0) {
        if (!x.B(u + 0xC8)) x.call(0x414DB0, u);
        alignas(16) u8 hp[12], hz[12];
        Local pos(c_, hp, 12), zero(c_, hz, 12);
        for (u32 i = 0; i < 3; ++i) {
            x.U(pos.addr + 4 * i) = x.U(u + 0xFC + 4 * i);
            x.F(zero.addr + 4 * i) = 0.0f;
        }
        const u32 id = x.U(x.U(u + 0x354) + 0x40);
        x.call(0x49C940, x.U(x.U(0xE188A8) + 0x21D0), {pos.addr, zero.addr, id});
    }
    x.I(u + 0x358) = st;
    if (const u32 mg = x.U(u + 0x360)) x.call(0x710BB0, mg, {static_cast<u32>(st)});
    return 0;
}

// 0x941C20 BSP_LuaSpawn_ClearMaskInSphere thiscall(sph, float len, ray*, float r, u8* mask) ret 10h (void).
//   f[ray+4] = f[sph+4]; hit = LuaSpawn_RaySphere 0x941AA0(sph; ray, r, &t0, &t1) (out slots = the exe's own arg
//   slots of ray / r: Locals holding those values); !hit -> return. t0, t1 clamped to [0, len] (comiss/fcomi: NaN
//   kept); lo = _ftol(floor(fstp(fstp(t0/len) * 255.0))); hi = fistp64 chop(floor(fstp(fstp(t1/len) * 255.0)));
//   memset(mask + lo, 0, hi - lo + 1).
MA_DEF(lua_spawn_clear_mask) {
    MA_X;
    const u32 len_b = a[0], ray = a[1], rb = a[2], mask = a[3];
    x.U(ray + 4) = fcopy(x.U(ecx + 4));
    alignas(16) u8 h0[4], h1[4];
    Local t0(c_, h0, 4), t1(c_, h1, 4);
    x.U(t0.addr) = ray;
    x.U(t1.addr) = rb;
    const u32 hit = x.call(0x941AA0, ecx, {ray, fcopy(rb), t0.addr, t1.addr});
    if (!(hit & 0xFF)) return 0;
    const float len = bf(len_b);
    float v0 = x.F(t0.addr), v1 = x.F(t1.addr);
    if (0.0f > v0) v0 = 0.0f;
    if (v0 > len) v0 = len;
    if (0.0f > v1) v1 = 0.0f;
    if (v1 > len) v1 = len;
    const float q0 = static_cast<float>(static_cast<float>(v0 / len) * 255.0);
    const int32_t lo = ftol(static_cast<double>(static_cast<float>(floor(static_cast<double>(q0)))));
    const float q1 = static_cast<float>(static_cast<float>(v1 / len) * 255.0);
    const double f1 = static_cast<double>(static_cast<float>(floor(static_cast<double>(q1))));
    const int64_t h64 = (f1 > -9223372036854775808.0 && f1 < 9223372036854775808.0) ? static_cast<int64_t>(f1)
                                                                                     : INT64_MIN;
    const u32 hi = static_cast<u32>(h64);
    g_memset(x, mask + static_cast<u32>(lo), 0, hi - static_cast<u32>(lo) + 1);
    return 0;
}

// 0x4F03C0 BSP_SceneUnit_DeferHierarchyToProperties thiscall(bag, EDX ent, matrix* m) ret 4 (void).
//   for key in (@CEA028h, @CEA018h, @CEA008h): r = PropertyBag_Find 0x8F2260(bag; key); r -> RemoveRecord
//   0x4F01F0(bag+4; r). AddBoolProperty 0x8F3940(bag; @CEA028h, 1). ent: s = EntityFullPathName 0x926420(ECX &str,
//   EDX ent) -> EAX; name = [s+4] ? : @E18B5Dh; AddReferenceProperty 0x8F3AC0(bag; @CEA018h, name, ent, 0);
//   str.p -> pool_return(str.p, str.len + 1). AddMatrixAsFloatArray 0x8F3880(bag; @CEA008h, m[0..15] by value) ret 44h.
//   EDX = a[1] (trailing register arg).
MA_DEF(scene_unit_defer_hierarchy) {
    MA_X;
    const u32 bag = ecx, m = a[0], ent = a[1];
    for (u32 key : {0xCEA028u, 0xCEA018u, 0xCEA008u}) {
        const u32 r = x.call(0x8F2260, bag, {key});
        if (r) x.call(0x4F01F0, bag + 4, {r});
    }
    x.call(0x8F3940, bag, {0xCEA028, 1});
    if (ent) {
        alignas(16) u8 hs[8];
        Local s(c_, hs, 8);
        const u32 sp = x.call(0x926420, s.addr, {}, ent);
        u32 name = x.U(sp + 4);
        if (!name) name = 0xE18B5D;
        x.call(0x8F3AC0, bag, {0xCEA018, name, ent, 0});
        if (const u32 p = x.U(s.addr + 4)) pool_return(x, p, x.U(s.addr) + 1);
    }
    const u32 mv[16] = {x.U(m), x.U(m + 4), x.U(m + 8), x.U(m + 12), x.U(m + 16), x.U(m + 20), x.U(m + 24),
                        x.U(m + 28), x.U(m + 32), x.U(m + 36), x.U(m + 40), x.U(m + 44), x.U(m + 48), x.U(m + 52),
                        x.U(m + 56), x.U(m + 60)};
    x.call(0x8F3880, bag, {0xCEA008, mv[0], mv[1], mv[2], mv[3], mv[4], mv[5], mv[6], mv[7], mv[8], mv[9], mv[10],
                           mv[11], mv[12], mv[13], mv[14], mv[15]});
    return 0;
}

// ================================================================================================ late ports
namespace {
inline u32 g_strlen(const X& x, u32 p) {
    u32 n = 0;
    while (x.B(p + n)) ++n;
    return n;
}
}  // namespace

// 0x49FC80 BSP_SoldierType_ConstructWithAnims thiscall(st, L0, L1) ret 8 -> EAX st (SEH frame: stack only).
//   SoldierType_ConstructFromLua 0x48DC40(st; L0, L1); [st] = CE691Ch; 4 checked vector<NativeString> {proxy, first,
//   last, end} at +3Ch/+4Ch/+5Ch/+6Ch: first/last/end = 0. clear() of +3Ch/+4Ch/+5Ch: last = v.last; v.first > last
//   -> invalid_param; first = v.first; first > v.last -> invalid_param; EraseRange 0x4954F0(v; &out, v, first, v, last)
//   (ret 14h). Then for (name, vec) in (CE6914h, +3Ch), (CE6908h, +4Ch), (CE6900h, +5Ch), (CE68F4h, +6Ch):
//     first: LuaObject_GetByName 0xB67800(L1; &obj, name); others: r = GetByName(L1; &tmp, name), Assign 0xB67690
//     (&obj; r), Destruct 0xB67700(&tmp). IsNil 0xB65FB0(&obj) -> next. Construct 0xB65F50(&k), (&v);
//     IterateFirst 0xB67080(&obj; &k, &v); while !IsUnbound 0xB66420(&obj; &k): s = GetString 0xB662B0(&v);
//     S = {0,0}; Resize(&S; strlen(s), 1); S.p -> memcpy(S.p, s, S.len + 1); Append 0x450540(vec; &S);
//     S.p -> pool_return(S.p, len + 1) (len re-read after Append for the first block, cached before for the others);
//     IterateNext 0xB67190(&obj; &k, &v). Destruct(&v), Destruct(&k).
//   b[st+38h] = 1; Destruct(&obj).
MA_DEF(soldier_type_construct) {
    MA_X;
    const u32 s = ecx, L1 = a[1];
    x.call(0x48DC40, s, {a[0], a[1]});
    x.U(s) = 0xCE691C;
    for (u32 o : {0x40u, 0x44u, 0x48u, 0x50u, 0x54u, 0x58u, 0x60u, 0x64u, 0x68u, 0x70u, 0x74u, 0x78u}) x.U(s + o) = 0;
    alignas(16) u8 hout[8], hobj[0x14], hk[0x14], hv[0x14], htmp[0x14], hS[8];
    Local out(c_, hout, 8), obj(c_, hobj, 0x14), k(c_, hk, 0x14), v(c_, hv, 0x14), tmp(c_, htmp, 0x14),
        S(c_, hS, 8);
    for (u32 vo : {0x3Cu, 0x4Cu, 0x5Cu}) {
        const u32 vec = s + vo;
        const u32 last = x.U(vec + 8);
        if (x.U(vec + 4) > last) invalid_param(x);
        const u32 first = x.U(vec + 4);
        if (first > x.U(vec + 8)) invalid_param(x);
        x.call(0x4954F0, vec, {out.addr, vec, first, vec, last});
    }
    static const u32 kName[4] = {0xCE6914, 0xCE6908, 0xCE6900, 0xCE68F4};
    static const u32 kVec[4] = {0x3C, 0x4C, 0x5C, 0x6C};
    for (int i = 0; i < 4; ++i) {
        if (i == 0) {
            x.call(0xB67800, L1, {obj.addr, kName[i]});
        } else {
            const u32 r = x.call(0xB67800, L1, {tmp.addr, kName[i]});
            x.call(0xB67690, obj.addr, {r});
            x.call(0xB67700, tmp.addr);
        }
        if (x.call(0xB65FB0, obj.addr) & 0xFF) continue;
        x.call(0xB65F50, k.addr);
        x.call(0xB65F50, v.addr);
        x.call(0xB67080, obj.addr, {k.addr, v.addr});
        while (!(x.call(0xB66420, obj.addr, {k.addr}) & 0xFF)) {
            const u32 sp = x.call(0xB662B0, v.addr);
            x.U(S.addr) = 0;
            x.U(S.addr + 4) = 0;
            x.call(0x41DD40, S.addr, {g_strlen(x, sp), 1});
            const u32 p = x.U(S.addr + 4);
            const u32 len = x.U(S.addr);
            if (p) g_memcpy(x, p, sp, len + 1);
            x.call(0x450540, s + kVec[i], {S.addr});
            if (p) pool_return(x, p, (i == 0 ? x.U(S.addr) : len) + 1);
            x.call(0xB67190, obj.addr, {k.addr, v.addr});
        }
        x.call(0xB67700, v.addr);
        x.call(0xB67700, k.addr);
    }
    x.B(s + 0x38) = 1;
    x.call(0xB67700, obj.addr);
    return s;
}

// 0x45E5E0 BSP_MovieAnimation_ReadAction thiscall(anim, tok, track) ret 8 (void; SEH frame: stack only).
//   Tokenizer calls (ecx = tok): ExpectToken 0x8D9930(name) ret 4, ReadToken 0x8D9980(), ReadFloat 0x8D9B40(&slot)
//   ret 4 -> ST0, ReadNonemptyString 0x8D99F0(&slot) ret 4 (slot = the exe's own arg slot of tok: a Local holding tok).
//   Expect CE4E6Ch, CE4D38h, CE4780h; Read; s = Read; S1 = {0,0}; Resize(&S1; s ? strlen(s) : 0, 0); S1.p ->
//   memcpy(S1.p, s, S1.len). Expect CE4E5Ch; Read; t = (float) ReadFloat. Expect CE4E54h; Read; s = Read -> S2 the same.
//   S3 = S4 = {0,0}; act = 0; type table T = [E18554h] .. [E18558h] (58h-byte entries):
//   for i in 0..31: (T == 0 || i >= (int)(end - T) / 58h unsigned) -> invalid_param, T reloaded;
//     nm = [T + 58h*i + 4] ?: E18511h; match = S1.p ? (nm ? !stricmp(S1.p, nm) : !S1.len) : !strlen(nm);
//     match: C = {0,0} (Local = by-value arg); Resize(&C; S2.len, 1); S2.len -> memcpy(C.p, S2.p, C.len);
//     act = MovieAction_Create 0x45DE50(anim; i, t, C.len, C.p) ret 10h (callee owns C).
//   e = T + 58h*[act+10h] (same bounds check before EACH flag):
//     b[e+10h]: Expect CE4E48h; Read; p = ReadNonempty; p && (n = strlen(p)): blk = AllocateBlock 0xBD1120(pool; n+1, 1),
//       S3 = {n, blk}, blk[n] = 0, blk -> memcpy(blk, p, n); Resize(act+18h; S3.len, 1); S3.len -> memcpy(act+18h .p,
//       S3.p, [act+18h]).   b[e+48h]: same with CE4E40h -> S4 -> act+2Ch.
//     b[e+1Ch]: Expect CE4E38h; Read; f[act+20h] = ReadFloat.  b[e+28h]: CE4E30h -> f[act+24h].  b[e+34h]: CE4E28h ->
//     f[act+28h].  b[e+54h]: CE4E20h -> f1, CE4E18h -> f2, CE4E10h -> f3; f[act+34h] = f1, [3Ch] = f2, [38h] = f3.
//   Expect CE4CD4h; MovieTrack_InsertActionSorted 0x45A210(track; act). pool_return S4, S3, S2, S1 (p ? (p, len+1)).
MA_DEF(movie_read_action) {
    MA_X;
    const u32 anim = ecx, tok = a[0], track = a[1];
    alignas(16) u8 h1[8], h2[8], h3[8], h4[8], hc[8], hslot[4];
    Local S1(c_, h1, 8), S2(c_, h2, 8), S3(c_, h3, 8), S4(c_, h4, 8), C(c_, hc, 8), slot(c_, hslot, 4);
    x.U(slot.addr) = tok;
    auto expect = [&](u32 nm) { x.call(0x8D9930, tok, {nm}); };
    auto rd = [&]() { return x.call(0x8D9980, tok); };
    auto rdf = [&]() { return fcopy(fb(x.callf(0x8D9B40, tok, {slot.addr}))); };
    auto rdstr = [&](const Local& S) {
        const u32 sp = rd();
        x.U(S.addr) = 0;
        x.U(S.addr + 4) = 0;
        x.call(0x41DD40, S.addr, {sp ? g_strlen(x, sp) : 0u, 0});
        if (const u32 p = x.U(S.addr + 4)) g_memcpy(x, p, sp, x.U(S.addr));
    };
    for (u32 nm : {0xCE4E6Cu, 0xCE4D38u, 0xCE4780u}) expect(nm);
    rd();
    rdstr(S1);
    expect(0xCE4E5C);
    rd();
    const u32 t = rdf();
    expect(0xCE4E54);
    rd();
    rdstr(S2);
    x.U(S3.addr) = 0; x.U(S3.addr + 4) = 0;
    x.U(S4.addr) = 0; x.U(S4.addr + 4) = 0;
    auto check = [&](u32 idx) {
        const u32 T = x.U(0xE18554);
        if (T == 0 || !(idx < static_cast<u32>(static_cast<int32_t>(x.U(0xE18558) - T) / 0x58))) invalid_param(x);
    };
    u32 act = 0;
    for (u32 i = 0; i < 32; ++i) {
        check(i);
        u32 nm = x.U(x.U(0xE18554) + 0x58 * i + 4);
        if (!nm) nm = 0xE18511;
        bool match;
        if (const u32 p1 = x.U(S1.addr + 4)) match = g_stricmp(x, p1, nm) == 0;
        else match = g_strlen(x, nm) == 0;
        if (!match) continue;
        x.U(C.addr) = 0;
        x.U(C.addr + 4) = 0;
        x.call(0x41DD40, C.addr, {x.U(S2.addr), 1});
        if (x.U(S2.addr)) g_memcpy(x, x.U(C.addr + 4), x.U(S2.addr + 4), x.U(C.addr));
        act = x.call(0x45DE50, anim, {i, t, x.U(C.addr), x.U(C.addr + 4)});
    }
    auto flag = [&](u32 off) {
        const u32 idx = x.U(act + 0x10);
        check(idx);
        return x.B(x.U(0xE18554) + 0x58 * idx + off) != 0;
    };
    auto rdname = [&](u32 nm, const Local& S, u32 dst) {
        expect(nm);
        rd();
        const u32 p = x.call(0x8D99F0, tok, {slot.addr});
        if (p) {
            const u32 n = g_strlen(x, p);
            if (n) {
                const u32 pool = x.call(0x419CC0, 0);
                const u32 blk = x.call(0xBD1120, pool, {n + 1, 1});
                x.U(S.addr + 4) = blk;
                x.U(S.addr) = n;
                x.B(blk + n) = 0;
                if (blk) g_memcpy(x, blk, p, n);
            }
        }
        const u32 len = x.U(S.addr);
        x.call(0x41DD40, dst, {len, 1});
        if (len) g_memcpy(x, x.U(dst + 4), x.U(S.addr + 4), x.U(dst));
    };
    if (flag(0x10)) rdname(0xCE4E48, S3, act + 0x18);
    if (flag(0x48)) rdname(0xCE4E40, S4, act + 0x2C);
    if (flag(0x1C)) { expect(0xCE4E38); rd(); x.U(act + 0x20) = rdf(); }
    if (flag(0x28)) { expect(0xCE4E30); rd(); x.U(act + 0x24) = rdf(); }
    if (flag(0x34)) { expect(0xCE4E28); rd(); x.U(act + 0x28) = rdf(); }
    if (flag(0x54)) {
        expect(0xCE4E20); rd(); const u32 f1 = rdf();
        expect(0xCE4E18); rd(); const u32 f2 = rdf();
        expect(0xCE4E10); rd(); const u32 f3 = rdf();
        x.U(act + 0x34) = f1;
        x.U(act + 0x3C) = f2;
        x.U(act + 0x38) = f3;
    }
    expect(0xCE4CD4);
    x.call(0x45A210, track, {act});
    for (const Local* S : {&S4, &S3, &S2, &S1})
        if (const u32 p = x.U(S->addr + 4)) pool_return(x, p, x.U(S->addr) + 1);
    return 0;
}

// ------------------------------------------------------------------------------------------------ B79BC0
namespace {
// InterlockedIncrement / Decrement (imports [0xCE221C] / [0xCE2220]) inline; Release = Dec == 0 -> vcall [[o]+0](o).
long an_atomic_add(const X& x, u32 addr, long d) {
    volatile long* p = &x.at<long>(addr);
#ifdef _MSC_VER
    return _InterlockedExchangeAdd(p, d) + d;
#else
    return __sync_add_and_fetch(p, d);
#endif
}
void an_release(const X& x, u32 o) {
    if (an_atomic_add(x, o + 4, -1) == 0) x.call(x.vfn(o, 0), o);
}
// checked vector index of 8-byte (pair) / 4-byte elements: begin == 0 || i >= (int)(end - begin) >> k (unsigned
// compare, sar like the exe) -> invalid_param.
void chk_vec(const X& x, u32 v, u32 i, int sh) {
    const u32 b = x.U(v);
    if (!b || !(i < static_cast<u32>(static_cast<int32_t>(x.U(v + 4) - b) >> sh))) invalid_param(x);
}
// 0xB75F00 BSP_Node_HasAncestor(ECX node, EDX anc) -> AL: walk [n+30h] parents.
bool has_ancestor(const X& x, u32 n, u32 anc) {
    for (u32 p = x.U(n + 0x30); p; p = x.U(p + 0x30))
        if (p == anc) return true;
    return false;
}
// "a == b" of two NativeStrings (lengths first, then stricmp; both empty -> equal), as inlined in B79BC0.
bool str_eq_i(const X& x, u32 a, u32 b) {
    if (x.U(a) != x.U(b)) return false;
    if (x.U(a) == 0) return true;
    return g_stricmp(x, x.U(a + 4), x.U(b + 4)) == 0;
}
}  // namespace

// 0xB79BC0 BSP_ResourceInstance_BindAnimatorsSkinAndCameraTargets thiscall(ri) (void, ret 0; SEH frame: stack only).
// Binding ranges R = {?, cont, node, count}: GetCompactTrackBindingRange 0xB78750 / GetTrackBindingRange 0xB78810 /
// GetSkinBindingRange 0xB788D0 / GetCameraBindingRange 0xB78990 (thiscall(&R; ri) ret 4); element i of a range =
// pair [[node+14h] + 8i] (checks: cont == 0, node == [cont+4], index (sar 3) -> invalid_param, repeated as the exe).
// Nodes of ri: vector [ri+14h..18h] (4-byte, checked), count GetNodeCount 0xB76510(ri).
//  A (compact tracks, R1.count != 0): reg1 = new(20h) ? AnimationRegistry_Construct 0xB79A80 : 0;
//    CompactTrackItem_RegisterAnimationNames 0xB925D0(pair.second; reg1) per pair; per node nd: q = new(38h) ->
//    {CEB130h, rc 1, +8..1Ch 0.0, +20h..2Ch 0, vt D62EB0h, b+30h = !(nd && vcall [[nd]+0Ch](nd; [1090344h])),
//    +34h = 0}; first pair with first == nd -> [q+34h] = second; Node_AssignAnimator 0xB6EE80(nd; q); q+2Ch = reg1
//    (AddRef new / Release old); Release(q). Release(reg1).
//  B (tracks, R2.count != 0): reg2 = new(20h) ? Construct : 0; NodeTracks NT {data, count, cap} (Local, 10h-byte
//    entries {node, vector<ptr>}): Resize 0xB78D70(&NT; nodes) ; NT[i].node = nodes[i]; per pair: entry with
//    node == first -> push_back(second) (full: PostprocessItemPointers_Reserve 0xB76830(max(2cap, 1)));
//    TrackItem_RegisterAnimationNames 0xB8A330(second; reg2). Per entry: a = new(30h) -> {CEB130h, rc 1, vt D62E60h,
//    +8..1Ch 0.0, +20h..2Ch 0}; track ptr vector a+20h resized to n = [reg2+10h] (Reserve 0xB76790 when n > cap,
//    new slots 0, then all n zeroed); AssignAnimator(node; a); a+2Ch = reg2 (AddRef/Release); Release(a); for every
//    track item ti, u < TrackItem_GetTrackCount 0xB8A2D0(ti): tr = GetTrackUnchecked 0xB8A370(ti; u);
//    an = [node+130h]; it = find(tree [an+2Ch]+8, key tr+8) (lower_bound 0xB76910 inline + LessCaseInsensitive);
//    [[an+20h] + 4 * (it == end ? -1 : it.value)] = tr.
//  C (skin, GetSkinBindingRange): per NT entry sm = node: vcall [[sm]+0Ch](sm; [1090344h]) (IsKindOf SkinModel):
//    pairs P {data, count, cap} (Local): binding b = pair.first, c = [b+30h]; c && (c == sm || HasAncestor(c, sm))
//    -> push {first, second} (PostprocessPairs_Reserve 0xB76890 when full); SkinModel_ResizeBindings 0xB91590(sm;
//    count); W = Mesh_GetWeightNames 0xB72730(GeneratedModel_GetGeometry 0xB74640(sm; 0)); for every item
//    GetItem 0xB87260(ri; i), i < GetItemCount 0xB87200(ri): vcall [[item]+0Ch](item; [1090278h]) && item is a
//    P.second with first sk != 0 -> for wi < [W+4]: name(W[wi]) == SkinItem_GetName 0xB8A180(item) (case-insens.)
//    && [[sm+184h] + 60h*wi] == 0 -> SkinModel_BindNode 0xB90C30(sm; wi, sk, GetTranslation 0xB8A190(item),
//    GetAngles 0xB8A1A0(item), (float) GetScalar 0xB8A1B0(item)) (ret 14h). FinalizeBindings 0xB91000(sm); free P
//    (_free 0xBF6989; the cap < 0 re-allocation branch of the inlined vector dtor is kept). Not skin && [sm+130h]:
//    M = Node_GetLocalMatrix 0xB6DB60(sm) (copied to a Local); an = [sm+130h]: f[an+8..10h] = M[12..14];
//    f[an+14h..1Ch] = *Matrix_ExtractNodeAnimatorAngles 0xB630F0(&M; &out).
//    Release(reg2); NodeTracks_Resize(&NT; 0); _free(NT.data).
//  D: per node: [node+130h] -> vcall [[an]+20h](an).
//  E (cameras): per pair cam = first, item = second: S = NativeString("") (Resize(&S; 0, 1) + memcpy CE3A0Ch);
//    name [item+10h] != "" -> first node with NameHeader 0xB6D800(node) == name: [cam+438h] = node (Release old,
//    AddRef new); Camera_SetFieldOfView 0xB6FBB0(cam; f[item+8]), SetAspectRatio 0xB6FBD0(cam; f[item+0Ch]).
MA_DEF(bind_animators_skin_cameras) {
    MA_X;
    const u32 ri = ecx;
    alignas(16) u8 h1[16], h2[16], h3[16], h4[16], hnt[16], hp[16], hm[64], hang[16], hS[8];
    Local R1(c_, h1, 16), R2(c_, h2, 16), R3(c_, h3, 16), R4(c_, h4, 16), NT(c_, hnt, 12), P(c_, hp, 12),
        M(c_, hm, 64), ANG(c_, hang, 12), S(c_, hS, 8);
    auto nodes_n = [&]() { return static_cast<int32_t>(x.call(0xB76510, ri)); };
    auto node_at = [&](u32 i) { chk_vec(x, ri + 0x14, i, 2); return x.U(x.U(ri + 0x14) + 4 * i); };
    auto pr = [&](const Local& R) { return x.U(R.addr + 8); };
    auto head_chk = [&](const Local& R) { if (pr(R) == x.U(x.U(R.addr + 4) + 4)) invalid_param(x); };
    auto full_chk = [&](const Local& R, u32 i) {
        if (!x.U(R.addr + 4)) invalid_param(x);
        head_chk(R);
        chk_vec(x, pr(R) + 0x14, i, 3);
    };
    auto pair_at = [&](const Local& R, u32 i, u32 o) { return x.U(x.U(pr(R) + 0x14) + 8 * i + o); };
    auto new_reg = [&]() {
        const u32 p = x.call(0xBF681B, 0, {0x20});
        return p ? x.call(0xB79A80, p) : 0u;
    };
    auto anim_base = [&](u32 o) {   // RefCounted base + 6 zero floats + 4 zero dwords at +20h
        x.U(o) = 0xCEB130;
        x.U(o + 4) = 1;
        for (u32 k = 0; k < 6; ++k) x.F(o + 8 + 4 * k) = 0.0f;
        for (u32 k = 0; k < 4; ++k) x.U(o + 0x20 + 4 * k) = 0;
    };
    auto set_reg = [&](u32 o, u32 reg, bool null_check) {
        const u32 old = x.U(o + 0x2C);
        if (old == reg) return;
        x.U(o + 0x2C) = reg;
        if (!null_check || reg) an_atomic_add(x, reg + 4, 1);
        if (old) an_release(x, old);
    };
    // ---------------------------------------------------------------- A
    x.call(0xB78750, R1.addr, {ri});
    if (x.U(R1.addr + 0xC)) {
        const u32 reg1 = new_reg();
        const u32 cnt = x.U(R1.addr + 0xC);
        for (u32 i = 0; i < cnt; ++i) {
            full_chk(R1, i);
            head_chk(R1);
            chk_vec(x, pr(R1) + 0x14, i, 3);
            x.call(0xB925D0, pair_at(R1, i, 4), {reg1});
        }
        u32 j = 0;
        if (nodes_n() > 0) {
            do {
                const u32 nd = node_at(j);
                const u32 q = x.call(0xBF681B, 0, {0x38});
                if (q) {
                    u32 sk = 0;
                    if (nd) {
                        const u32 vt = x.U(nd);
                        const u32 t = x.U(0x1090344);
                        if (x.call(x.U(vt + 0xC), nd, {t}) & 0xFF) sk = nd;
                    }
                    anim_base(q);
                    x.U(q) = 0xD62EB0;
                    x.B(q + 0x30) = sk == 0;
                    x.U(q + 0x34) = 0;
                }
                for (u32 k = 0; k < x.U(R1.addr + 0xC); ++k) {
                    full_chk(R1, k);
                    if (nd == pair_at(R1, k, 0)) {
                        full_chk(R1, k);
                        x.U(q + 0x34) = pair_at(R1, k, 4);
                        break;
                    }
                }
                x.call(0xB6EE80, nd, {q});
                set_reg(q, reg1, true);
                an_release(x, q);
                ++j;
            } while (static_cast<int32_t>(j) < nodes_n());
        }
        an_release(x, reg1);
    }
    // ---------------------------------------------------------------- B
    x.call(0xB78810, R2.addr, {ri});
    if (x.U(R2.addr + 0xC)) {
        const u32 reg2 = new_reg();
        x.U(NT.addr) = 0; x.U(NT.addr + 4) = 0; x.U(NT.addr + 8) = 0;
        const u32 nb = x.U(ri + 0x14);
        x.call(0xB78D70, NT.addr, {nb ? static_cast<u32>(static_cast<int32_t>(x.U(ri + 0x18) - nb) >> 2) : 0u});
        if (nodes_n() > 0) {
            u32 e = x.U(NT.addr), i = 0;
            do {
                x.U(e) = node_at(i);
                ++i;
                e += 0x10;
            } while (static_cast<int32_t>(i) < nodes_n());
        }
        for (u32 t = 0; t < x.U(R2.addr + 0xC); ++t) {
            full_chk(R2, t);
            const u32 key = pair_at(R2, t, 0);
            head_chk(R2);
            chk_vec(x, pr(R2) + 0x14, t, 3);
            const u32 ti = pair_at(R2, t, 4);
            const int32_t n = x.I(NT.addr + 4);
            const u32 base = x.U(NT.addr);
            for (int32_t e = 0; e < n; ++e) {
                if (x.U(base + 0x10 * e) != key) continue;
                const u32 v = x.U(NT.addr) + 0x10 * e + 4;
                const int32_t cap = x.I(v + 8);
                if (x.I(v + 4) == cap) {
                    int32_t m = cap + cap;
                    if (m <= 1) m = 1;
                    x.call(0xB76830, v, {static_cast<u32>(m)});
                }
                const u32 slot = x.U(v) + 4 * x.U(v + 4);
                if (slot) x.U(slot) = ti;
                x.U(v + 4) += 1;
                break;
            }
            x.call(0xB8A330, ti, {reg2});
        }
        if (x.I(NT.addr + 4) > 0) {
            u32 ptr = x.U(NT.addr), cnt = x.U(NT.addr + 4);
            do {
                const u32 nd = x.U(ptr);
                u32 a2 = x.call(0xBF681B, 0, {0x30});
                if (a2) {
                    anim_base(a2);
                    x.U(a2) = 0xD62E60;
                } else {
                    a2 = 0;
                }
                const int32_t want = x.I(reg2 + 0x10);
                const u32 v = a2 + 0x20;
                if (want > x.I(a2 + 0x28)) x.call(0xB76790, v, {static_cast<u32>(want)});
                for (int32_t c = x.I(v + 4); c < want; ++c) {
                    const u32 sl = x.U(v) + 4 * c;
                    if (sl) x.U(sl) = 0;
                }
                while (want < x.I(v + 4)) x.I(v + 4) -= 1;
                x.I(v + 4) = want;
                for (int32_t z = 0; z < x.I(a2 + 0x24); ++z) x.U(x.U(v) + 4 * z) = 0;
                x.call(0xB6EE80, nd, {a2});
                set_reg(a2, reg2, false);
                an_release(x, a2);
                for (int32_t t = 0; t < x.I(ptr + 8); ++t) {
                    const u32 ti = x.U(x.U(ptr + 4) + 4 * t);
                    for (int32_t u = 0; u < static_cast<int32_t>(x.call(0xB8A2D0, ti)); ++u) {
                        const u32 an = x.U(nd + 0x130);
                        const u32 tr = x.call(0xB8A370, ti, {static_cast<u32>(u)});
                        const u32 tree = x.U(an + 0x2C) + 8;
                        const u32 lb = lower_bound(x, tree, tr + 8);
                        if (tree == 0) invalid_param(x);
                        u32 itn = lb;
                        if (lb == x.U(tree + 4) || str_less(x, tr + 8, lb + 0xC)) itn = x.U(tree + 4);
                        const u32 itc = tree;
                        if (!itc) invalid_param(x);
                        int32_t idx;
                        if (itn == x.U(tree + 4)) {
                            idx = -1;
                        } else {
                            if (itn == x.U(itc + 4)) invalid_param(x);
                            idx = x.I(itn + 0x14);
                        }
                        x.U(x.U(an + 0x20) + 4 * static_cast<u32>(idx)) = tr;
                    }
                }
                ptr += 0x10;
            } while (--cnt != 0);
        }
        // ------------------------------------------------------------ C
        x.call(0xB788D0, R3.addr, {ri});
        if (x.I(NT.addr + 4) > 0) {
            u32 ptr = x.U(NT.addr), cnt = x.U(NT.addr + 4);
            do {
                const u32 sm = x.U(ptr);
                const u32 vt = x.U(sm);
                if (x.call(x.U(vt + 0xC), sm, {x.U(0x1090344)}) & 0xFF) {
                    x.U(P.addr) = 0; x.U(P.addr + 4) = 0; x.U(P.addr + 8) = 0;
                    u32 np = 0;
                    for (u32 s = 0; s < x.U(R3.addr + 0xC); ++s) {
                        full_chk(R3, s);
                        const u32 c = x.U(pair_at(R3, s, 0) + 0x30);
                        if (!c) continue;
                        if (c != sm && !has_ancestor(x, c, sm)) continue;
                        head_chk(R3);
                        chk_vec(x, pr(R3) + 0x14, s, 3);
                        const u32 first = pair_at(R3, s, 0);
                        head_chk(R3);
                        chk_vec(x, pr(R3) + 0x14, s, 3);
                        const u32 second = pair_at(R3, s, 4);
                        const int32_t cap = x.I(P.addr + 8);
                        if (static_cast<int32_t>(np) == cap) {
                            int32_t m = cap + cap;
                            if (m <= 1) m = 1;
                            x.call(0xB76890, P.addr, {static_cast<u32>(m)});
                            np = x.U(P.addr + 4);
                        }
                        const u32 sl = x.U(P.addr) + 8 * np;
                        if (sl) { x.U(sl) = first; x.U(sl + 4) = second; }
                        ++np;
                        x.U(P.addr + 4) = np;
                    }
                    x.call(0xB91590, sm, {np});
                    const u32 W = x.call(0xB72730, x.call(0xB74640, sm, {0}));
                    for (u32 it = 0; it < x.call(0xB87200, ri); ++it) {
                        const u32 item = x.call(0xB87260, ri, {it});
                        const u32 ivt = x.U(item);
                        if (!(x.call(x.U(ivt + 0xC), item, {x.U(0x1090278)}) & 0xFF)) continue;
                        const int32_t n = static_cast<int32_t>(np);
                        if (n <= 0) continue;
                        int32_t e = 0;
                        while (e < n && item != x.U(x.U(P.addr) + 8 * e + 4)) ++e;
                        if (e == n) continue;
                        const u32 sk = x.U(x.U(P.addr) + 8 * e);
                        if (!sk) continue;
                        for (int32_t wi = 0; wi < x.I(W + 4); ++wi) {
                            const u32 wn = x.U(W) + 8 * wi;
                            const u32 nm = x.call(0xB8A180, item);
                            if (!str_eq_i(x, wn, nm)) continue;
                            if (x.U(x.U(sm + 0x184) + 0x60 * wi) != 0) continue;
                            const float sc = x.callf(0xB8A1B0, item);
                            const u32 ag = x.call(0xB8A1A0, item);
                            const u32 tl = x.call(0xB8A190, item);
                            x.call(0xB90C30, sm, {static_cast<u32>(wi), sk, tl, ag, fcopy(fb(sc))});
                        }
                    }
                    x.call(0xB91000, sm);
                    u32 data;
                    if (x.I(P.addr + 8) < 0) {
                        data = x.call(0xBF55BE, 0, {8});
                        for (int32_t k = 0; k < static_cast<int32_t>(np); ++k) {
                            const u32 d = data + 8 * k;
                            if (d) { x.U(d) = x.U(x.U(P.addr) + 8 * k); x.U(d + 4) = x.U(x.U(P.addr) + 8 * k + 4); }
                        }
                        x.call(0xBF6989, 0, {x.U(P.addr)});
                        x.U(P.addr + 8) = 1;
                    } else {
                        data = x.U(P.addr);
                    }
                    for (int32_t k = static_cast<int32_t>(np); k < 0; ++k) {
                        const u32 d = data + 8 * static_cast<u32>(k);
                        if (d) { x.U(d) = 0; x.U(d + 4) = 0; }
                    }
                    x.U(P.addr + 4) = 0;
                    x.call(0xBF6989, 0, {data});
                } else if (x.U(sm + 0x130)) {
                    const u32 mp = x.call(0xB6DB60, sm);
                    for (u32 k = 0; k < 16; ++k) x.U(M.addr + 4 * k) = x.U(mp + 4 * k);
                    const u32 an = x.U(sm + 0x130);
                    x.U(an + 8) = x.U(M.addr + 0x30);
                    x.U(an + 0xC) = x.U(M.addr + 0x34);
                    x.U(an + 0x10) = x.U(M.addr + 0x38);
                    const u32 r = x.call(0xB630F0, M.addr, {ANG.addr});
                    x.U(an + 0x14) = fcopy(x.U(r));
                    x.U(an + 0x18) = fcopy(x.U(r + 4));
                    x.U(an + 0x1C) = fcopy(x.U(r + 8));
                }
                ptr += 0x10;
            } while (--cnt != 0);
        }
        an_release(x, reg2);
        x.call(0xB78D70, NT.addr, {0});
        x.call(0xBF6989, 0, {x.U(NT.addr)});
    }
    // ---------------------------------------------------------------- D
    for (int32_t i = 0; i < nodes_n(); ++i) {
        const u32 an = x.U(node_at(static_cast<u32>(i)) + 0x130);
        if (an) x.call(x.vfn(an, 0x20), an);
    }
    // ---------------------------------------------------------------- E
    x.call(0xB78990, R4.addr, {ri});
    for (u32 i = 0; i < x.U(R4.addr + 0xC); ++i) {
        full_chk(R4, i);
        const u32 cam = pair_at(R4, i, 0);
        head_chk(R4);
        chk_vec(x, pr(R4) + 0x14, i, 3);
        const u32 item = pair_at(R4, i, 4);
        x.U(S.addr) = 0;
        x.U(S.addr + 4) = 0;
        x.call(0x41DD40, S.addr, {0, 1});
        const u32 sp = x.U(S.addr + 4), sl = x.U(S.addr);
        if (sp) g_memcpy(x, sp, 0xCE3A0C, sl + 1);
        int r;
        if (x.U(item + 0x10) == 0) r = sl ? -1 : 0;
        else if (sl == 0) r = 1;
        else r = g_stricmp(x, x.U(item + 0x14), sp);
        if (sp) pool_return(x, sp, sl + 1);
        if (r != 0) {
            for (int32_t n = 0; n < nodes_n(); ++n) {
                const u32 nh = x.call(0xB6D800, node_at(static_cast<u32>(n)));
                if (!str_eq_i(x, item + 0x10, nh)) continue;
                const u32 target = node_at(static_cast<u32>(n));
                if (const u32 old = x.U(cam + 0x438)) {
                    an_release(x, old);
                    x.U(cam + 0x438) = 0;
                }
                x.U(cam + 0x438) = target;
                if (target) an_atomic_add(x, target + 4, 1);
                break;
            }
        }
        x.call(0xB6FBB0, cam, {fcopy(x.U(item + 8))});
        x.call(0xB6FBD0, cam, {fcopy(x.U(item + 0xC))});
    }
    return 0;
}

static const MaEntry kPart_anim[] = {
    {0x007C6820, "BSP_Plane_DriveActuatorChannels", plane_drive_actuators, 4, 1, MA_VOID},
    {0x00B76CE0, "BSP_AnimTrack_Sample", anim_track_sample, 4, 1, MA_ST0},
    {0x007DE1E0, "BSP_PlaneActuatorChannel_Step", actuator_channel_step, 4, 1, MA_VOID},
    {0x007B8860, "BSP_ActuatorBlock_SetGearChannelInstant", actuator_set_gear_instant, 4, 1, MA_VOID},
    {0x007EABC0, "BSP_PlaneActuatorBlock_Construct", plane_actuator_block_construct, 4, 1, MA_EAX},
    {0x004B0F80, "BSP_Soldier_StartAnimation", soldier_start_animation, 12, 3, MA_VOID},
    {0x00470C90, "BSP_AnimClass_CreateEntity", anim_class_create_entity, 0, 0, MA_EAX},
    {0x00471F60, "BSP_AnimClassRegistry_Index", anim_class_registry_index, 4, 1, MA_EAX},
    {0x0088B4B0, "entity_start_anim_0088b4b0", entity_start_anim, 8, 2, MA_VOID},
    {0x008C2E00, "BSP_LuaBinding_StartVehicleAnim", lua_start_vehicle_anim, 0, 0, MA_EAX},
    {0x00B78F80, "STL_AnimationNameTree_InitializeNode", tree_init_node, 0x14, 5, MA_EAX},
    {0x00B790D0, "STL_AnimationNameTree_LinkAndRebalance", tree_link_rebalance, 0x10, 4, MA_EAX},
    {0x00B78310, "STL_AnimationNameTree_Find", tree_find, 8, 2, MA_EAX},
    {0x00B77710, "STL_AnimationNameTree_AllocateHead", tree_alloc_head, 0, 0, MA_EAX},
    {0x00B79B00, "BSP_AnimationRegistry_Destroy", anim_registry_destroy, 0, 0, MA_VOID},
    {0x00B776D0, "BSP_AnimationNameTreeIterator_Increment", tree_iter_increment, 0, 0, MA_EAX},
    {0x008E6FB0, "BSP_SessionMessage68_ConstructFromModifier", session_msg68_construct, 8, 2, MA_EAX},
    {0x00876EC0, "BSP_UnitInstance_SetModelGroupState", unit_set_model_group_state, 4, 1, MA_VOID},
    {0x00941C20, "BSP_LuaSpawn_ClearMaskInSphere", lua_spawn_clear_mask, 0x10, 4, MA_VOID},
    {0x004F03C0, "BSP_SceneUnit_DeferHierarchyToProperties", scene_unit_defer_hierarchy, 4, 1, MA_VOID},
    {0x0049FC80, "BSP_SoldierType_ConstructWithAnims", soldier_type_construct, 8, 2, MA_EAX},
    {0x0045E5E0, "BSP_MovieAnimation_ReadAction", movie_read_action, 8, 2, MA_VOID},
    {0x00B79BC0, "BSP_ResourceInstance_BindAnimatorsSkinAndCameraTargets", bind_animators_skin_cameras, 0, 0, MA_VOID},
};
MA_REGISTER_PART(anim, kPart_anim);

}  // namespace ma

// x64 only meaningful: PC24 (0, default) / PC53 (1) variant of the reused ad_* ports and 0x7DE1E0 (x86 reads the CW).
MA_API void ma_anim_set_pc53(int on) { ma::g_pc53 = on; }
