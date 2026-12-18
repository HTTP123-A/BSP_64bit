// port_model_anim_1211: see ma_model.h. Every function: exe address + asm facts in the comment above it.
// Precision: the exe runs x87 PC24 on the device thread; the port computes in float (SSE), CRT fmod/sqrt in double
// (exact / correctly rounded). Accepted by threshold (max_rel_err / ulp), not bit for bit (user rule 11/12).
#include "ma_internal.h"

namespace ma {

// ================================================================================================ IsKindOf (28)
#include "ma_kind_table.h"
template <int I> MA_DEF(kind_fn) {
    MA_X;
    const MaKind& k = kMaKinds[I];
    const u32 id = a[0];
    for (int i = 0; i < k.n; ++i) {
        const u32 t = k.t[i];
        if (t & 0x80000000u) { if (id == x.U(ecx + (t & 0xFFFF))) return 1; }
        else if (id == t) return 1;
    }
    return 0;
}

// 0xABDFE0 BSP_GuiCurve_IsKindOf stdcall(id) ret 4: scan dwords [0xF8BE94, 0xF8BEA0) for id -> AL (EAX upper = ptr).
MA_DEF(gui_curve_iskindof) {
    MA_X;
    u32 p = 0xF8BE94;
    for (; p != 0xF8BEA0; p += 4)
        if (x.U(p) == a[0]) return (p & 0xFFFFFF00u) | 1u;
    return p & 0xFFFFFF00u;
}

// ================================================================================================ accessors
MA_DEF(mesh_get_element) { MA_X; return x.U(x.U(ecx + 0x54) + a[0] * 4); }            // 0xB732C0 ret 4
MA_DEF(mesh_get_count58) { MA_X; return x.U(ecx + 0x58); }                             // 0xB72B40
MA_DEF(genmodel_get_geometry) { MA_X; return x.U(ecx + 0x180); }                        // 0xB74640 ret 4 (arg unused)
MA_DEF(model_get_bone_node) { MA_X; return x.U(x.U(ecx + 0x184) + a[0] * 4); }          // 0xB90620 ret 4
MA_DEF(genmodel_has_geometry) { MA_X; return x.U(ecx + 0x180) != 0 ? 1u : 0u; }         // 0xB74650 setne al, eax=0
MA_DEF(model_get_bone_count) { MA_X; return x.U(ecx + 0x188); }                         // 0xB8FF00
MA_DEF(unit_model_ptr360) { MA_X; return x.U(ecx + 0x360); }                            // 0x6D1DF0
MA_DEF(read_native_mesh_type) { MA_X; return x.U(0x1090444); }                          // 0xB93000

// 0xB74390 BSP_GeneratedModel_SetLocalBounds thiscall(gm, float* s) ret 4: [gm+8..14] = s[0..3];
// [gm+138h] = ([gm+138h] & ~30h) | 0Bh. EAX = the new flags.
MA_DEF(genmodel_set_local_bounds) {
    MA_X;
    for (u32 i = 0; i < 4; ++i) x.U(ecx + 8 + 4 * i) = x.U(a[0] + 4 * i);
    const u32 f = (x.U(ecx + 0x138) & 0xFFFFFFCFu) | 0xBu;
    x.U(ecx + 0x138) = f;
    return f;
}
// 0xB855B0 BSP_MeshElement_SetBounds thiscall(el, float* s) ret 4: [el+24h..30h] = s[0..3]. EAX = s.
MA_DEF(mesh_element_set_bounds) {
    MA_X;
    for (u32 i = 0; i < 4; ++i) x.U(ecx + 0x24 + 4 * i) = x.U(a[0] + 4 * i);
    return a[0];
}
// 0x470D30 BSP_AnimClassRegistry_ClearSingletonPointer: [0xE18688] = 0; [ecx] = 0xCE3818 (vtable). void.
MA_DEF(anim_registry_clear_singleton) {
    MA_X;
    x.U(0xE18688) = 0;
    x.U(ecx) = 0xCE3818;
    return 0;
}

// 0xB7BED0 BSP_ModelPointers_EraseFirstSwapLast thiscall(vec{data,count}, u32* key) ret 4 -> AL found.
// Finds the first data[i] == *key; if i != count-1 then data[i] = data[count-1]; count -= 1.
MA_DEF(model_ptrs_erase_swap_last) {
    MA_X;
    const u32 data = x.U(ecx), n = x.U(ecx + 4);
    const u32 end = data + n * 4;
    int32_t idx = -1;
    if (data < end) {
        const u32 key = x.U(a[0]);
        for (u32 p = data; p < end; p += 4)
            if (x.U(p) == key) { idx = static_cast<int32_t>(p - data) >> 2; break; }
        if (idx != -1) {
            if (static_cast<u32>(idx) != n - 1) x.U(data + static_cast<u32>(idx) * 4) = x.U(data + n * 4 - 4);
            x.U(ecx + 4) -= 1;
        }
    }
    return idx != -1 ? 1u : 0u;
}

// 0xC0C7A4 BSP_CrtCopyAligned128Chunks cdecl(dst, src, n): n >> 7 chunks of 128 bytes, each as two halves of
// 4 x movdqa load then 4 x store (same overlap result as the exe). n < 128 loops 2^32 times in the exe (callers
// never do it): the port copies nothing. EAX is the caller's (void here).
MA_DEF(crt_copy_aligned128) {
    MA_X;
    u32 dst = a[0], src = a[1];
    for (u32 k = a[2] >> 7; k; --k, dst += 128, src += 128)
        for (u32 h = 0; h < 128; h += 64) {
            u32 t[16];
            for (u32 i = 0; i < 16; ++i) t[i] = x.U(src + h + 4 * i);
            for (u32 i = 0; i < 16; ++i) x.U(dst + h + 4 * i) = t[i];
        }
    return 0;
}

// ================================================================================================ animation
// x87 precision of the caller: x86 game hook reads the live CW; x64 harness / native: PC24 (device thread CW 007F).
// x87_round: the rounding of an x87 result that feeds _ftol (fidiv / fimul / fdivr): PC24 -> 24-bit mantissa.
// Needed where the integer after _ftol depends on it (a product just under an integer rounds up to it in PC24).
static bool ma_caller_pc53() {
#if defined(_M_IX86) && defined(_MSC_VER)
    unsigned short cw;
    __asm fnstcw cw
    return (cw & 0x300) != 0;
#else
    return false;
#endif
}
static double x87_round(double v) {
    if (ma_caller_pc53() || !(v == v) || fabs(v) > 3.0e38) return v;   // NaN / beyond float: same _ftol result
    return static_cast<double>(static_cast<float>(v));
}

// 0xB92500 BSP_AnimationTrack_FrameAddress thiscall(track, int idx, float t) ret 8 -> EAX.
//   e = [track+0Ch] + idx*24; q = t / [e] (float); r = fmod(q, 1) (float);
//   cnt = [e+10h] / [track+8] - 1 (idiv); k = ftol(r * cnt) (fimul: rounded at the caller PC); EAX = k * [track+8] * 48 + [e+0Ch].
static u32 track_frame_address(const X& x, u32 trk, u32 idx, float t) {
    const u32 e = x.U(trk + 0xC) + idx * 24;
    const float q = t / x.F(e);
    const float r = static_cast<float>(crt_fmod(q, 1.0));
    const int32_t stride = x.I(trk + 8);
    const int32_t cnt = (stride == 0) ? 0 : x.I(e + 0x10) / stride - 1;   // exe: #DE when stride == 0
    const int32_t k = ftol(x87_round(static_cast<double>(r) * cnt));
    return static_cast<u32>(k) * static_cast<u32>(stride) * 48u + x.U(e + 0xC);
}
MA_DEF(anim_track_frame_address) { MA_X; return track_frame_address(x, ecx, a[0], bf(a[1])); }

// 0x419010 BSP_Math_InterpolateClamped stdcall(x0, y0, x1, y1, x) (law of MOD\migrate\harness bsp_phys_ref.cpp).
static float interp_clamped(float x0, float y0, float x1, float y1, float xv) {
    if (x1 == x0) return y0;
    const float t = (xv - x0) / (x1 - x0);
    const float v = (y1 - y0) * t + y0;
    const float hi = (y0 > y1) ? y0 : y1;
    const float lo = (y1 > y0) ? y0 : y1;
    if (lo > v) return lo;
    if (v > hi) return hi;
    return v;
}

// 0x7DE7E0 BSP_ActuatorChannel_AnimTime thiscall(ch) -> ST0.
//   s = [ch+4]; if [ch+8] && !([ch+18h] < 0 or NaN): s = [ch+0Ch]*(+1|-1 by [ch+1])*(clock[0xF876A4]-[ch+18h]) + s
//   -> InterpolateClamped(0, [ch+10h], 1, [ch+14h], s).
static float channel_anim_time(const X& x, u32 ch) {
    const float pos = x.F(ch + 4);
    float s = pos;
    if (x.B(ch + 8) != 0) {
        const float st = x.F(ch + 0x18);
        if (!(st < 0.0f) && st == st) {
            const float d = x.F(0xF876A4) - st;
            const float sg = x.B(ch + 1) ? 1.0f : -1.0f;
            const float t = x.F(ch + 0xC) * sg * d;
            s = t + pos;
        }
    }
    return interp_clamped(0.0f, x.F(ch + 0x10), 1.0f, x.F(ch + 0x14), s);
}
MA_DEF(actuator_channel_anim_time) { MA_X; *st0 = channel_anim_time(x, ecx); return 0; }

// 0x7DE9A0 BSP_ActuatorBlock_PushPartAnimFrame thiscall(blk). [[blk+1Ch]+5Dh] != 0 -> nothing. old = t = [blk+7Ch];
//   if [blk+44h] && [blk+48h] != 1 (or NaN): t = AnimTime(blk+44h)
//   else { if [blk+28h]: t = AnimTime(blk+28h), and if [blk+2Ch] != 0 (or NaN) skip the next; if [blk+60h]:
//          t = AnimTime(blk+60h) }
//   if !(old == t): [blk+7Ch] = t; vcall [[blk+20h]]+24h (ecx [blk+20h]; [blk+24h], t, 1).
MA_DEF(actuator_push_part_anim_frame) {
    MA_X;
    if (x.B(x.U(ecx + 0x1C) + 0x5D) != 0) return x.U(ecx + 0x1C);
    const float old = x.F(ecx + 0x7C);
    float t = old;
    bool skip60 = false;
    if (x.B(ecx + 0x44) != 0 && x.F(ecx + 0x48) != 1.0f) {
        t = channel_anim_time(x, ecx + 0x44);
    } else {
        if (x.B(ecx + 0x28) != 0) {
            t = channel_anim_time(x, ecx + 0x28);
            if (x.B(ecx + 0x28) != 0 && x.F(ecx + 0x2C) != 0.0f) skip60 = true;
        }
        if (!skip60 && x.B(ecx + 0x60) != 0) t = channel_anim_time(x, ecx + 0x60);
    }
    if (old == t) return 0;
    const u32 obj = x.U(ecx + 0x20);
    x.F(ecx + 0x7C) = t;
    return x.call(x.vfn(obj, 0x24), obj, {x.U(ecx + 0x24), fb(t), 1});
}

// 0xB6E150 BSP_Node_ApplyAnimation thiscall(node, u32 key, float t, u32 flag) ret 0Ch.
//   an = [node+130h]; if an:
//     if vcall [[an]+18h](an; &buf40, key, t) & FF: vcall [[node]+38h](node; &buf40)
//     if vcall [[an]+1Ch](an; &w, key, 0Ah, t) & FF: v = 1 - w; [node+ACh] = 0 > v ? 0 : (v > 1 ? 1 : v)
//   if [node+134h] && (flag & FF): for each child c = [node+34h], [c+3Ch]...: vcall [[c]+24h](c; key, t, flag)
// (&w is the exe's own arg slot of key: the port uses a separate local, the callee only writes the float.)
MA_DEF(node_apply_animation) {
    MA_X;
    const u32 key = a[0], tb = a[1], flag = a[2];
    const u32 an = x.U(ecx + 0x130);
    u32 eax = an;
    if (an) {
        alignas(16) u8 hb[0x40];
        Local buf(c_, hb, 0x40);
        if (x.call(x.vfn(an, 0x18), an, {buf.addr, key, tb}) & 0xFF)
            x.call(x.vfn(ecx, 0x38), ecx, {buf.addr});
        const u32 an2 = x.U(ecx + 0x130);
        alignas(16) u8 hw[4];
        Local w(c_, hw, 4);
        x.U(w.addr) = key;   // the exe slot still holds key when the callee reads it
        eax = x.call(x.vfn(an2, 0x1C), an2, {w.addr, key, 0xA, tb});
        if (eax & 0xFF) {
            const float v = 1.0f - x.F(w.addr);
            float o;
            if (0.0f > v) o = 0.0f;
            else o = (v > 1.0f) ? 1.0f : v;
            x.F(ecx + 0xAC) = o;
        }
    }
    if (x.B(ecx + 0x134) != 0 && (flag & 0xFF) != 0)
        for (u32 ch = x.U(ecx + 0x34); ch; ch = x.U(ch + 0x3C))
            eax = x.call(x.vfn(ch, 0x24), ch, {key, tb, flag});
    return eax;
}

// 0xB8FDE0 BSP_SkinModel_UpdateAnimator thiscall(node, u32 key, float t, u32 flag) ret 0Ch.
//   an = [node+130h]; frame = 0; if an && vcall [[an]+0Ch](an; [0x10900FC] (type id 0xB75E50)) & FF:
//   frame = FrameAddress([an+34h], key, t); [node+190h] = frame; ApplyAnimation(node, key, t, flag).
MA_DEF(skin_model_update_animator) {
    MA_X;
    const u32 an = x.U(ecx + 0x130);
    u32 frame = 0;
    if (an && (x.call(x.vfn(an, 0xC), an, {x.U(0x10900FC)}) & 0xFF))
        frame = track_frame_address(x, x.U(an + 0x34), a[0], bf(a[1]));
    x.U(ecx + 0x190) = frame;
    return node_apply_animation(r_, n_, c_, ecx, a, st0);
}

// 0x43FF40 BSP_Gun_SyncAnimationToClock thiscall(gun, u32 unused) ret 4.
//   m = [gun+360h]; an = [[[m+160h]+0Ch]+130h]; requires m, an, [[an+2Ch]+10h] != 0.
//   o = [[m+160h]+0Ch]; len = 0xB6DC90(o, 0) = [[[[o+130h]+2Ch]+14h]+0] (AnimatorRegistry_GetFloat, ported);
//   v = (float)fmod((double)clock[0xF876A4], len); vcall [[o]+24h](o; 0, v, 1).
MA_DEF(gun_sync_animation_to_clock) {
    MA_X;
    const u32 m = x.U(ecx + 0x360);
    if (!m) return 0;
    const u32 an = x.U(x.U(x.U(m + 0x160) + 0xC) + 0x130);
    if (!an) return 0;
    if (x.U(x.U(an + 0x2C) + 0x10) == 0) return x.U(an + 0x2C);
    const u32 o = x.U(x.U(m + 0x160) + 0xC);
    const float len = x.F(x.U(x.U(x.U(o + 0x130) + 0x2C) + 0x14));
    const float v = static_cast<float>(crt_fmod(static_cast<double>(x.F(0xF876A4)), len));
    return x.call(x.vfn(o, 0x24), o, {0, fb(v), 1});
}

// 0x4AFCA0 BSP_Soldier_AdvanceAnimationPhase thiscall(s), tail call 0x484940(s) (SceneEntity_RefreshVisibilityFactor).
static float vec3_length_threshold(float vx, float vy, float vz);
MA_DEF(soldier_advance_animation_phase) {
    MA_X;
    if (x.B(ecx + 0x18C) != 0) {
        const float sp = x.F(ecx + 0x198);
        float st;
        if (sp == 0.0f) {
            st = x.F(x.U(0xE188A8) + 0x21F0);
        } else {
            const float dx = x.F(ecx + 0xA4) - x.F(ecx + 0x19C);
            const float dy = x.F(ecx + 0xA8) - x.F(ecx + 0x1A0);
            const float dz = x.F(ecx + 0xAC) - x.F(ecx + 0x1A4);
            st = vec3_length_threshold(dx, dy, dz) / sp;
        }
        float ph = st + x.F(ecx + 0x1A8);
        x.F(ecx + 0x1A8) = ph;
        if (x.B(ecx + 0x1AD) != 0) {
            ph = static_cast<float>(crt_fmod(ph, x.F(ecx + 0x194)));
        } else {
            const float lim = static_cast<float>(static_cast<double>(x.F(ecx + 0x194)) - 0.0010000000474974513);
            ph = (lim > ph) ? ph : lim;
        }
        x.F(ecx + 0x1A8) = ph;
        const int32_t i190 = x.I(ecx + 0x190);
        const u32 anim = i190 > 0 ? static_cast<u32>(i190) : 0u;
        const u32 o = x.U(x.U(x.U(ecx + 0x178) + 0x160) + 0xC);
        x.call(x.vfn(o, 0x24), o, {anim, fb(ph), 1});
        x.U(ecx + 0x19C) = x.U(ecx + 0xA4);
        x.U(ecx + 0x1A0) = x.U(ecx + 0xA8);
        x.U(ecx + 0x1A4) = x.U(ecx + 0xAC);
    }
    return x.call(0x484940, ecx);
}

// ================================================================================================ geometry helpers
// 0x42B2F0 BSP_Vector3_LengthFloatThreshold thiscall(v) -> ST0: s = (x*x + y*y) + z*z; s > 1e-10 ? sqrt(s) : 0.
static float vec3_length_threshold(float vx, float vy, float vz) {
    const float s = (vx * vx + vy * vy) + vz * vz;
    if (s > 1e-10) return static_cast<float>(sqrt(static_cast<double>(s)));
    return 0.0f;
}
MA_DEF(vec3_length_threshold_fn) { MA_X; *st0 = vec3_length_threshold(x.F(ecx), x.F(ecx + 4), x.F(ecx + 8)); return 0; }

// 0x42B260 BSP_Geometry_NormalizeVectorWithFloor thiscall(v): l = s > 1e-10 ? sqrt(s) : 1e-5; v /= l.
static void normalize_with_floor(const X& x, u32 v) {
    const float vx = x.F(v), vy = x.F(v + 4), vz = x.F(v + 8);
    const float s = (vx * vx + vy * vy) + vz * vz;
    const float l = (s > 1e-10) ? static_cast<float>(sqrt(static_cast<double>(s))) : 1e-5f;
    x.F(v) = vx / l;
    x.F(v + 4) = vy / l;
    x.F(v + 8) = vz / l;
}
MA_DEF(normalize_with_floor_fn) { MA_X; normalize_with_floor(x, ecx); return 0; }

// 0x7BB620 BSP_Matrix_GetMaximumBasisLengthSquared thiscall(m) -> ST0: a,b,c = |row0|^2,|row1|^2,|row2|^2;
// !(a >= b) ? (!(b >= c) ? c : b) : (!(a >= c) ? c : a)  (fcomi/jb: NaN takes the "less" branch).
static float max_basis_len_sq(const X& x, u32 m) {
    auto sq = [&](u32 r) { const float px = x.F(r), py = x.F(r + 4), pz = x.F(r + 8); return (px * px + py * py) + pz * pz; };
    const float A = sq(m), B = sq(m + 0x10), C = sq(m + 0x20);
    if (!(A >= B)) return !(B >= C) ? C : B;
    return !(A >= C) ? C : A;
}
// 0x4142E0 BSP_Vector3f_TransformAffinePoint thiscall(v, out, m) ret 8: out = x*row0 + y*row1 + z*row2 + row3.
static void transform_affine_point(const X& x, u32 v, u32 m, float o[3]) {
    const float px = x.F(v), py = x.F(v + 4), pz = x.F(v + 8);
    for (u32 k = 0; k < 3; ++k)
        o[k] = ((x.F(m + 4 * k) * px + x.F(m + 0x10 + 4 * k) * py) + x.F(m + 0x20 + 4 * k) * pz) + x.F(m + 0x30 + 4 * k);
}
// 0x7C1180 BSP_Sphere_TransformAffine thiscall(sphere, out, m) ret 8 -> EAX out:
//   out.xyz = TransformAffinePoint(center, m); out.r = sqrt(maxBasisLenSq(m)) * r.
static void sphere_transform_affine(const X& x, u32 sph, u32 m, float o[4]) {
    const float s = static_cast<float>(sqrt(static_cast<double>(max_basis_len_sq(x, m))));
    o[3] = s * x.F(sph + 0xC);
    transform_affine_point(x, sph, m, o);
}
MA_DEF(sphere_transform_affine_fn) {
    MA_X;
    float o[4];
    sphere_transform_affine(x, ecx, a[1], o);
    for (u32 i = 0; i < 4; ++i) x.F(a[0] + 4 * i) = o[i];
    return a[0];
}
MA_DEF(transform_affine_point_fn) {
    MA_X;
    float o[3];
    transform_affine_point(x, ecx, a[1], o);
    for (u32 i = 0; i < 3; ++i) x.F(a[0] + 4 * i) = o[i];
    return a[0];
}
MA_DEF(max_basis_len_sq_fn) { MA_X; *st0 = max_basis_len_sq(x, ecx); return 0; }

// 0xB6E8C0 BSP_Model_GetWorldSphere thiscall(model) -> EAX model+13Ch.
//   if !([+138h] & 30h): if !([+5Ch] & 2) Transform_RefreshWorldMatrix 0xB6DB70(model) (exe call);
//   [+13Ch..148h] = Sphere_TransformAffine(model+8, world matrix model+F0h); [+138h] |= 30h.
MA_DEF(model_get_world_sphere) {
    MA_X;
    if ((x.B(ecx + 0x138) & 0x30) == 0) {
        if ((x.B(ecx + 0x5C) & 2) == 0) x.call(0xB6DB70, ecx);
        float o[4];
        sphere_transform_affine(x, ecx + 8, ecx + 0xF0, o);
        for (u32 i = 0; i < 4; ++i) x.F(ecx + 0x13C + 4 * i) = o[i];
        x.U(ecx + 0x138) |= 0x30;
    }
    return ecx + 0x13C;
}

// ================================================================================================ flag cloth
// 0x709CF0 BSP_GameGrid_CalculateNormals thiscall(f): rows [f+40h], cols [f+3Ch], P [f+8], N [f+1Ch] (vec3 arrays).
//   inner r=1..rows-2, c=1..cols-2: A = P[r-1][c]-P[r+1][c], B = P[r][c-1]-P[r][c+1], N = A x B, normalize (floor);
//   then N[r][0]=N[r][1], N[r][cols-1]=N[r][cols-2] for all r; N[0][c]=N[1][c], N[rows-1][c]=N[rows-2][c] for all c.
static void flag_calc_normals(const X& x, u32 f) {
    for (int32_t r = 1; r < x.I(f + 0x40) - 1; ++r)
        for (int32_t c = 1; c < x.I(f + 0x3C) - 1; ++c) {
            const int32_t cols = x.I(f + 0x3C);
            const u32 P = x.U(f + 8);
            const u32 up = P + static_cast<u32>((r - 1) * cols + c) * 12, dn = P + static_cast<u32>((r + 1) * cols + c) * 12;
            const u32 me = P + static_cast<u32>(r * cols + c) * 12;
            const float Ax = x.F(up) - x.F(dn), Ay = x.F(up + 4) - x.F(dn + 4), Az = x.F(up + 8) - x.F(dn + 8);
            const float Bx = x.F(me - 12) - x.F(me + 12), By = x.F(me - 8) - x.F(me + 16), Bz = x.F(me - 4) - x.F(me + 20);
            const u32 n = x.U(f + 0x1C) + static_cast<u32>(r * cols + c) * 12;
            x.F(n) = Ay * Bz - Az * By;
            x.F(n + 4) = Az * Bx - Ax * Bz;
            x.F(n + 8) = Ax * By - Ay * Bx;
            normalize_with_floor(x, x.U(f + 0x1C) + static_cast<u32>(x.I(f + 0x3C) * r + c) * 12);
        }
    auto cp = [&](u32 d, u32 s) { x.U(d) = x.U(s); x.U(d + 4) = x.U(s + 4); x.U(d + 8) = x.U(s + 8); };
    for (int32_t r = 0; r < x.I(f + 0x40); ++r) {
        const int32_t cols = x.I(f + 0x3C);
        const u32 N = x.U(f + 0x1C);
        const u32 row = N + static_cast<u32>(cols * r) * 12;
        cp(row, row + 12);
        const u32 e = static_cast<u32>(cols * 12 * (r + 1)) + N;
        cp(e - 12, e - 24);
    }
    for (int32_t c = 0; c < x.I(f + 0x3C); ++c) {
        const int32_t rows = x.I(f + 0x40), cols = x.I(f + 0x3C);
        const u32 N = x.U(f + 0x1C);
        cp(N + static_cast<u32>(c) * 12, N + static_cast<u32>(cols + c) * 12);
        cp(N + static_cast<u32>((rows - 1) * cols + c) * 12, N + static_cast<u32>((rows - 2) * cols + c) * 12);
    }
}
MA_DEF(flag_calc_normals_fn) { MA_X; flag_calc_normals(x, ecx); return 0; }

// 0x70A450 BSP_FlagCloth_Integrate thiscall(f, d0, d1, p, q, acc, float k) ret 18h, n = [f+4], cols = [f+3Ch]:
//   d0[i] = p[i] + acc[i]*k;  w = (float)((i % cols) / (cols-1)) * k;  d1[i] = q[i] + w * W[i]  (W = [f+18h]).
static void flag_integrate(const X& x, u32 f, u32 d0, u32 d1, u32 p, u32 q, u32 acc, float k) {
    const int32_t n = x.I(f + 4);
    const u32 W = x.U(f + 0x18);
    for (int32_t i = 0; i < n; ++i) {
        const u32 o = static_cast<u32>(i) * 12;
        const float t0 = x.F(acc + o) * k, t1 = x.F(acc + o + 4) * k, t2 = x.F(acc + o + 8) * k;
        const float n0 = x.F(p + o) + t0, n1 = x.F(p + o + 4) + t1, n2 = x.F(p + o + 8) + t2;
        x.F(d0 + o) = n0;
        x.F(d0 + o + 4) = n1;
        x.F(d0 + o + 8) = n2;
        const int32_t cols = x.I(f + 0x3C);
        const int32_t rem = (cols == 0) ? 0 : i % cols;               // exe: #DE when cols == 0
        const float wr = static_cast<float>(static_cast<double>(rem) / static_cast<double>(cols - 1));
        const float w = wr * k;
        const float m0 = x.F(q + o) + w * x.F(W + o);
        const float m1 = x.F(q + o + 4) + w * x.F(W + o + 4);
        const float m2 = x.F(q + o + 8) + w * x.F(W + o + 8);
        x.F(d1 + o) = m0;
        x.F(d1 + o + 4) = m1;
        x.F(d1 + o + 8) = m2;
    }
}
MA_DEF(flag_integrate_fn) { MA_X; flag_integrate(x, ecx, a[0], a[1], a[2], a[3], a[4], bf(a[5])); return 0; }

// 0x70AA70 BSP_FlagModel_UpdateWave thiscall(f, float dt) ret 4.
//   [f+74h] = [0xE19B10] = [[0xE188A8]+648h]; dt = dt > 0.5 ? 0.5 : dt; steps = 1 - ftol(dt / -0.025); h = dt/steps;
//   c = cos([f+2Ch]), s = sin([f+2Ch]); [f+20h] = Random(-0.01, 0.01) (0xBD2F10, exe); [f+24h] = s; [f+28h] = -c;
//   normalize(f+20h); [f+20h..28h] *= 100;
//   steps times: CalculateNormals; ApplyWind(0x709EF0, exe)(f; [f+8], [f+10h]);
//     Integrate(f; [f+0Ch], [f+14h], [f+8], [f+10h], [f+10h], h*0.5); CalculateNormals; ApplyWind(f; [f+0Ch], [f+14h]);
//     Integrate(f; [f+8], [f+10h], [f+8], [f+10h], [f+14h], h).
MA_DEF(flag_update_wave) {
    MA_X;
    const u32 g = x.U(x.U(0xE188A8) + 0x648);
    x.U(ecx + 0x74) = g;
    x.U(0xE19B10) = g;
    float dt = bf(a[0]);
    if (dt > 0.5f) dt = 0.5f;
    // fdivr rounded at the caller PC: dt = 0.5 -> -19.9999997 (PC53) but -20.0 (PC24) -> 20 vs 21 steps.
    // 1 - ftol in u32 (ftol NaN = 80000000h -> 80000001h, no loop like the exe's jle).
    const int32_t steps = static_cast<int32_t>(1u - static_cast<u32>(ftol(x87_round(static_cast<double>(dt) / -0.02500000037252903))));
    const float h = static_cast<float>(static_cast<double>(dt) / steps);
    const float ang = x.F(ecx + 0x2C);
    const float cs = static_cast<float>(cos(static_cast<double>(ang)));
    const float sn = static_cast<float>(sin(static_cast<double>(ang)));
    const float rnd = x.callf(0xBD2F10, 0, {fb(-0.00999999978f), fb(0.00999999978f)});
    x.F(ecx + 0x20) = rnd;
    x.F(ecx + 0x24) = sn;
    x.F(ecx + 0x28) = -0.0f - cs;
    normalize_with_floor(x, ecx + 0x20);
    for (u32 i = 0; i < 3; ++i) x.F(ecx + 0x20 + 4 * i) = static_cast<float>(static_cast<double>(x.F(ecx + 0x20 + 4 * i)) * 100.0);
    for (int32_t s = steps; s > 0; --s) {
        const float half = static_cast<float>(static_cast<double>(h) * 0.5);
        flag_calc_normals(x, ecx);
        x.call(0x709EF0, ecx, {x.U(ecx + 8), x.U(ecx + 0x10)});
        flag_integrate(x, ecx, x.U(ecx + 0xC), x.U(ecx + 0x14), x.U(ecx + 8), x.U(ecx + 0x10), x.U(ecx + 0x10), half);
        flag_calc_normals(x, ecx);
        x.call(0x709EF0, ecx, {x.U(ecx + 0xC), x.U(ecx + 0x14)});
        flag_integrate(x, ecx, x.U(ecx + 8), x.U(ecx + 0x10), x.U(ecx + 8), x.U(ecx + 0x10), x.U(ecx + 0x14), h);
    }
    return 0;
}

// ================================================================================================ model / gun / misc
// 0xB75170 BSP_GeneratedModel_SetGeometry thiscall(gm, u32 unused, geom, float near, float far) ret 10h.
//   old = [gm+180h]; if old != geom: [gm+180h] = geom; geom: InterlockedIncrement(geom+4); old: if
//   InterlockedDecrement(old+4) == 0: vcall [[old]+0](old). near != -1 -> [gm+178h]; far != -1 -> [gm+17Ch].
static long atomic_add(const X& x, u32 addr, long d) {
    volatile long* p = &x.at<long>(addr);
#ifdef _MSC_VER
    return _InterlockedExchangeAdd(p, d) + d;
#else
    return __sync_add_and_fetch(p, d);
#endif
}
MA_DEF(genmodel_set_geometry) {
    MA_X;
    const u32 geom = a[1], old = x.U(ecx + 0x180);
    if (old != geom) {
        x.U(ecx + 0x180) = geom;
        if (geom) atomic_add(x, geom + 4, 1);
        if (old && atomic_add(x, old + 4, -1) == 0) x.call(x.vfn(old, 0), old);
    }
    if (bf(a[2]) != -1.0f) x.U(ecx + 0x178) = a[2];
    if (bf(a[3]) != -1.0f) x.U(ecx + 0x17C) = a[3];
    return 0;
}

// 0xB75030 BSP_GeneratedModel_Construct thiscall(gm, a0) ret 4: Node_Construct 0xB6F5A0(gm; a0) (exe);
//   vtable 0xD62DE8; [174h]=0, [178h]=-1e10, [17Ch]=1e10, [180h]=0; [18h..20h]=-0.0; [24h..2Ch]=0; [8..14h]=0. EAX gm.
MA_DEF(genmodel_construct) {
    MA_X;
    x.call(0xB6F5A0, ecx, {a[0]});
    x.U(ecx) = 0xD62DE8;
    x.U(ecx + 0x174) = 0;
    x.F(ecx + 0x178) = -1e10f;
    x.F(ecx + 0x17C) = 1e10f;
    x.U(ecx + 0x180) = 0;
    for (u32 o : {0x18u, 0x1Cu, 0x20u}) x.U(ecx + o) = 0x80000000u;
    for (u32 o : {0x24u, 0x28u, 0x2Cu, 0x8u, 0xCu, 0x10u, 0x14u}) x.U(ecx + o) = 0;
    return ecx;
}

// 0x4707F0 BSP_AnimClass_Construct thiscall(o): NamedClassBase_Construct 0x489E60(o); vtable 0xCE5B44; EAX o.
MA_DEF(anim_class_construct) { MA_X; x.call(0x489E60, ecx); x.U(ecx) = 0xCE5B44; return ecx; }

// 0xB74280 BSP_MeshObject_ScalarDeletingDestructor / 0xB75290 BSP_Model_DeletingDestructor thiscall(o, flags) ret 4:
//   Destroy(o) (0xB73E60 / 0xB750C0, exe); flags & 1: pool ReturnSlot (0xB72DA0 ecx 0x108FFF8 / 0xB74750 ecx 0x1090054).
MA_DEF(mesh_object_deleting_dtor) {
    MA_X;
    x.call(0xB73E60, ecx);
    if (a[0] & 1) x.call(0xB72DA0, 0x108FFF8, {ecx});
    return ecx;
}
MA_DEF(model_deleting_dtor) {
    MA_X;
    x.call(0xB750C0, ecx);
    if (a[0] & 1) x.call(0xB74750, 0x1090054, {ecx});
    return ecx;
}

// 0x729870 BSP_Gun_ShowOnlyMeshHolder thiscall(gun): n = [gun+3C0h]; SetVisibilityFactor 0xB6DA70(n; 0.0, 0);
//   for c = [[n+30h]+34h], [c+3Ch]...: name = [GetNameHeader 0xB6D800(c) + 4]; name && !stricmp(name, "MeshHolder")
//   (0xCFDEA4) -> SetVisibilityFactor(c; 1.0, 0).
static int ascii_stricmp(const X& x, u32 s1, u32 s2) {
    for (;; ++s1, ++s2) {
        int c1 = x.B(s1), c2 = x.B(s2);
        if (c1 >= 'A' && c1 <= 'Z') c1 += 32;
        if (c2 >= 'A' && c2 <= 'Z') c2 += 32;
        if (c1 != c2) return c1 - c2;
        if (!c1) return 0;
    }
}
MA_DEF(gun_show_only_mesh_holder) {
    MA_X;
    const u32 n = x.U(ecx + 0x3C0);
    const u32 par = x.U(n + 0x30);
    u32 eax = x.call(0xB6DA70, n, {fb(0.0f), 0});
    for (u32 ch = x.U(par + 0x34); ch; ch = x.U(ch + 0x3C)) {
        const u32 name = x.U(x.call(0xB6D800, ch) + 4);
        eax = name;
        if (name && ascii_stricmp(x, name, 0xCFDEA4) == 0) eax = x.call(0xB6DA70, ch, {fb(1.0f), 0});
    }
    return eax;
}

// 0xBA9960 BSP_SkinedWaterTracer_SetAlpha thiscall(wt, float a) ret 4:
//   m = [wt+1BCh]: GetDiffuseColor 0xB179F0(m; 0)[3] = a;  g = [wt+254h]: el = [[[g+180h]+54h]+0] (GetGeometry,
//   GetElement ported); GetDiffuseColor([el+20h]; 0)[3] = a.
MA_DEF(skined_water_tracer_set_alpha) {
    MA_X;
    u32 eax = 0;
    if (const u32 m = x.U(ecx + 0x1BC)) { eax = x.call(0xB179F0, m, {0}); x.U(eax + 0xC) = a[0]; }
    if (const u32 g = x.U(ecx + 0x254)) {
        const u32 el = x.U(x.U(x.U(g + 0x180) + 0x54));
        eax = x.call(0xB179F0, x.U(el + 0x20), {0});
        x.U(eax + 0xC) = a[0];
    }
    return eax;
}

// 0x606000 BSP_Unit_AsKind25hOrNull thiscall(u): u && (vcall [[u]+5Ch](u; 25h) & FF) ? u : 0.
MA_DEF(unit_as_kind25_or_null) {
    MA_X;
    if (ecx && (x.call(x.vfn(ecx, 0x5C), ecx, {0x25}) & 0xFF)) return ecx;
    return 0;
}

// 0x545E50 BSP_HudWeaponGroup_HoldsKindRole thiscall(g) -> AL. k = [g+44h]: 0 -> 1; 1 -> 0x545B80(g; 2);
//   2 -> 0x545B80(g; 2) || 0x545B80(g; 3); 3 -> (g; 4); 4 -> (g; 5); 5 -> (g; 7); else AL = 0 (EAX upper = k).
MA_DEF(hud_weapon_group_holds_kind_role) {
    MA_X;
    const u32 k = x.U(ecx + 0x44);
    switch (k) {
    case 0: return 1;
    case 1: return x.call(0x545B80, ecx, {2});
    case 2:
        if (x.call(0x545B80, ecx, {2}) & 0xFF) return 1;
        if (x.call(0x545B80, ecx, {3}) & 0xFF) return 1;
        return 0;
    case 3: return x.call(0x545B80, ecx, {4});
    case 4: return x.call(0x545B80, ecx, {5});
    case 5: return x.call(0x545B80, ecx, {7});
    default: return k & 0xFFFFFF00u;
    }
}

// 0xAD2FF0 BSP_GuiAnimIcon_LoadedHook thiscall(i): GuiIcon_ResetToFirstState 0xAB10F0(i);
//   [i+142h] == 0: b = [i+F4h]; n = b ? ([i+F8h] - b) >> 6 (sar) : 0; vcall [[i]+88h](i; n-1, 0, 1.0).
MA_DEF(gui_anim_icon_loaded_hook) {
    MA_X;
    const u32 r0 = x.call(0xAB10F0, ecx);
    if (x.B(ecx + 0x142) != 0) return r0;
    const u32 b = x.U(ecx + 0xF4);
    const int32_t n = b ? (static_cast<int32_t>(x.U(ecx + 0xF8) - b) >> 6) : 0;
    return x.call(x.vfn(ecx, 0x88), ecx, {static_cast<u32>(n - 1), 0, fb(1.0f)});
}

// 0x42DF80 BSP_ShipCaptainCamera_CopyStateIfSameShip thiscall(a, b) ret 4: [a+3ACh] == [b+3ACh] ->
//   ShipCamera_CopyState 0x42DC20(a; b); [a+3F4h..3FCh] = [b+3F4h..3FCh].
MA_DEF(captain_camera_copy_if_same_ship) {
    MA_X;
    const u32 b = a[0];
    if (x.U(ecx + 0x3AC) != x.U(b + 0x3AC)) return x.U(ecx + 0x3AC);
    const u32 eax = x.call(0x42DC20, ecx, {b});
    for (u32 o : {0x3F4u, 0x3F8u, 0x3FCu}) x.U(ecx + o) = x.U(b + o);
    return eax;
}

// ================================================================================================ table
template <int... I> struct KindList {};
#define MA_E(addr, name, fn, pop, nargs, ret) {addr, name, fn, pop, nargs, ret}
static MaEntry g_table[1024];
static int g_n = 0;
template <int... I> static void add_kinds(std::integer_sequence<int, I...>) {
    ((g_table[g_n++] = MaEntry{kMaKinds[I].addr, kMaKinds[I].name, &kind_fn<I>, 4, 1, MA_EAX}), ...);
}
static const MaEntry kFixed[] = {
    MA_E(0x0043FF40, "BSP_Gun_SyncAnimationToClock", gun_sync_animation_to_clock, 4, 1, MA_VOID),
    MA_E(0x00B732C0, "BSP_MeshObject_GetElement", mesh_get_element, 4, 1, MA_EAX),
    MA_E(0x00B6E8C0, "BSP_Model_GetWorldSphere", model_get_world_sphere, 0, 0, MA_EAX),
    MA_E(0x00B72B40, "BSP_MeshObject_GetCount58", mesh_get_count58, 0, 0, MA_EAX),
    MA_E(0x00B74640, "BSP_GeneratedModel_GetGeometry", genmodel_get_geometry, 4, 1, MA_EAX),
    MA_E(0x00B90620, "BSP_Model_GetBoneNode", model_get_bone_node, 4, 1, MA_EAX),
    MA_E(0x004AFCA0, "BSP_Soldier_AdvanceAnimationPhase", soldier_advance_animation_phase, 0, 0, MA_EAX),
    MA_E(0x00B74390, "BSP_GeneratedModel_SetLocalBounds", genmodel_set_local_bounds, 4, 1, MA_EAX),
    MA_E(0x00729870, "BSP_Gun_ShowOnlyMeshHolder", gun_show_only_mesh_holder, 0, 0, MA_VOID),
    MA_E(0x00B75170, "BSP_GeneratedModel_SetGeometry", genmodel_set_geometry, 16, 4, MA_VOID),
    MA_E(0x007DE9A0, "BSP_ActuatorBlock_PushPartAnimFrame", actuator_push_part_anim_frame, 0, 0, MA_VOID),
    MA_E(0x00B92500, "BSP_AnimationTrack_FrameAddress", anim_track_frame_address, 8, 2, MA_EAX),
    MA_E(0x00B8FDE0, "BSP_SkinModel_UpdateAnimator", skin_model_update_animator, 12, 3, MA_VOID),
    MA_E(0x0070AA70, "BSP_FlagModel_UpdateWave", flag_update_wave, 4, 1, MA_VOID),
    MA_E(0x00B855B0, "BSP_MeshElement_SetBounds", mesh_element_set_bounds, 4, 1, MA_EAX),
    MA_E(0x00B74650, "BSP_GeneratedModel_HasGeometry", genmodel_has_geometry, 0, 0, MA_EAX),
    MA_E(0x00C0C7A4, "BSP_CrtCopyAligned128Chunks", crt_copy_aligned128, 0, 3, MA_VOID),
    MA_E(0x00B8FF00, "BSP_Model_GetBoneCount", model_get_bone_count, 0, 0, MA_EAX),
    MA_E(0x00B7BED0, "BSP_ModelPointers_EraseFirstSwapLast", model_ptrs_erase_swap_last, 4, 1, MA_EAX),
    MA_E(0x006D1DF0, "BSP_UnitInstance_ModelPointer360", unit_model_ptr360, 0, 0, MA_EAX),
    MA_E(0x00B74280, "BSP_MeshObject_ScalarDeletingDestructor", mesh_object_deleting_dtor, 4, 1, MA_EAX),
    MA_E(0x00BA9960, "BSP_SkinedWaterTracer_SetAlpha", skined_water_tracer_set_alpha, 4, 1, MA_VOID),
    MA_E(0x00B75030, "BSP_GeneratedModel_Construct", genmodel_construct, 4, 1, MA_EAX),
    MA_E(0x004707F0, "BSP_AnimClass_Construct", anim_class_construct, 0, 0, MA_EAX),
    MA_E(0x00B75290, "BSP_Model_DeletingDestructor", model_deleting_dtor, 4, 1, MA_EAX),
    MA_E(0x00470D30, "BSP_AnimClassRegistry_ClearSingletonPointer", anim_registry_clear_singleton, 0, 0, MA_VOID),
    MA_E(0x00B93000, "BSP_ReadNativeMeshResourceType_00b93000", read_native_mesh_type, 0, 0, MA_EAX),
    MA_E(0x00ABDFE0, "BSP_GuiCurve_IsKindOf", gui_curve_iskindof, 4, 1, MA_EAX),
    MA_E(0x00606000, "BSP_Unit_AsKind25hOrNull", unit_as_kind25_or_null, 0, 0, MA_EAX),
    MA_E(0x00545E50, "BSP_HudWeaponGroup_HoldsKindRole", hud_weapon_group_holds_kind_role, 0, 0, MA_AL),
    MA_E(0x00AD2FF0, "BSP_GuiAnimIcon_LoadedHook", gui_anim_icon_loaded_hook, 0, 0, MA_EAX),
    MA_E(0x0042DF80, "BSP_ShipCaptainCamera_CopyStateIfSameShip", captain_camera_copy_if_same_ship, 4, 1, MA_EAX),
    MA_E(0x007DE7E0, "BSP_ActuatorChannel_AnimTime", actuator_channel_anim_time, 0, 0, MA_ST0),
    MA_E(0x00B6E150, "BSP_Node_ApplyAnimation", node_apply_animation, 12, 3, MA_VOID),
    // children ported with their parents (cluster "khac" in REMAINING_32BIT.md)
    MA_E(0x0042B2F0, "BSP_Vector3_LengthFloatThreshold", vec3_length_threshold_fn, 0, 0, MA_ST0),
    MA_E(0x0042B260, "BSP_Geometry_NormalizeVectorWithFloor", normalize_with_floor_fn, 0, 0, MA_VOID),
    MA_E(0x007BB620, "BSP_Matrix_GetMaximumBasisLengthSquared", max_basis_len_sq_fn, 0, 0, MA_ST0),
    MA_E(0x004142E0, "BSP_Vector3f_TransformAffinePoint", transform_affine_point_fn, 8, 2, MA_EAX),
    MA_E(0x007C1180, "BSP_Sphere_TransformAffine", sphere_transform_affine_fn, 8, 2, MA_EAX),
    MA_E(0x00709CF0, "BSP_GameGrid_CalculateNormals", flag_calc_normals_fn, 0, 0, MA_VOID),
    MA_E(0x0070A450, "BSP_FlagCloth_Integrate", flag_integrate_fn, 0x18, 6, MA_VOID),
};
static void build() {
    if (g_n) return;
    add_kinds(std::make_integer_sequence<int, static_cast<int>(sizeof(kMaKinds) / sizeof(kMaKinds[0]))>{});
    for (const MaEntry& e : kFixed) g_table[g_n++] = e;
    const PartList& p = parts();
    for (int k = 0; k < p.parts; ++k)
        for (int i = 0; i < p.n[k] && g_n < 1024; ++i) g_table[g_n++] = p.e[k][i];
}

}  // namespace ma

MA_API const MaEntry* ma_table(int* n) {
    ma::build();
    *n = ma::g_n;
    return ma::g_table;
}
MA_API uint32_t ma_call(uint32_t addr, const ad::Region* r, int nreg, MaCalls* c, uint32_t ecx, const uint32_t* a,
                        float* st0) {
    ma::build();
    for (int i = 0; i < ma::g_n; ++i)
        if (ma::g_table[i].addr == addr) return ma::g_table[i].fn(r, nreg, c, ecx, a, st0);
    return 0xDEADBEEFu;
}
