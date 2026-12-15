// lua_binding turn 2 (claude3, port_lua_binding_1211, 11/12/2026): Lua binding Spawn 0x944680 and its helpers
// LuaSpawn_RingPoints 0x941FA0, LuaSpawn_LineSearch 0x9426D0, LuaSpawn_ClearMaskInSphere 0x941C20,
// LuaSpawn_RaySphere 0x941AA0, Vector3f_Length 0x419440 -- translated from the machine code (capstone,
// MOD\agents\claude3\port_lua_binding_1211\asm\<addr>.txt). CHUA THU in game.
// STATUS turn 3: included by lua_binding_core.h, X(Spawn, 0x944680) in LUABINDING_LIST, harness lb_harness.py (exe
// Spawn + RingPoints + LineSearch + ClearMaskInSphere + RaySphere + Length + CRT sqrt/atan2/floor run as real bytes).
//
// x87: every fadd/fsub/fmul/fdiv of the exe is rounded once to the precision control of the CALLING thread (PC24 on
// the device thread, PC53 on workers; H::Pc53()) and kept in a register until an `fstp dword` (F()). X87 below does
// exactly that: PC24 -> luabind::Add24/Mul24/Div24 (one 24-bit rounding, extended exponent), PC53 -> double. NaN
// operands follow the x87 rule (the NaN operand, quieted; two NaNs -> the larger significand), not SSE's.
// Not PC dependent: CRT sqrt 0xBF7030 (sets 027Fh itself -> double sqrt), CRT floor 0xBF85B0, CRT atan2 0xBF701A
// (fpatan at 027Fh -> double atan2; harness: <= 1 float ulp), fsin/fcos (extended, then stored to float).
//
// Engine calls the port makes (mocked in the harness, real in the DLL; conventions in kSpawnEng):
//   SceneDatabase_FindHiddenEntityRecord 0x4691B0, Random_UniformFloatRange 0xBD2F10, World_GroundHeightAt 0x903860,
//   Matrix_Multiply4x4 0x413920, World_FirstBoxEdgeCrossing 0x4BC120, LuaSpawn_PlaceDirectly 0x942CB0 (686
//   instructions, NOT ported: called as an engine function), CString_CompareInsensitive 0x438E10,
//   Game_SpawnEntityByName 0x4C6BA0, Game_RunExtraFixedStep 0x874D00, SceneDatabase_ResolveDeferredReferences
//   0x46AAB0, EntityPose_RefreshWorld 0x414DB0, entity vtable [vt+118h] SetPosition(&v), [vt+11Ch] SetHeading(f).
// Extra H: void Spin() (harness: fault after 10^6 inner LineSearch steps = the exe's own endless loop; DLL/native:
//          nothing), bool ArgIsEntity(k) (LuaValue_IsEntityHandle 0x8889C0: table, Ptr is light userdata != 0, [vt+5Ch](p, 1)),
//          void Crash(const char*) (a place where the exe itself faults inside a helper, see ClearMaskInSphere).
#pragma once
#include <cmath>
#include <cstring>

namespace luabinding {
namespace spawn {
constexpr u32 F_FindHidden = 0x4691B0, F_Random = 0xBD2F10, F_GroundHeight = 0x903860, F_MatMul = 0x413920,
              F_BoxEdge = 0x4BC120, F_PlaceDirectly = 0x942CB0, F_CmpI = 0x438E10, F_SpawnByName = 0x4C6BA0,
              F_ExtraStep = 0x874D00, F_ResolveDeferred = 0x46AAB0;
constexpr u32 kSceneDb = 0xE18680;          // SceneDatabase*
constexpr u32 kEmptyStr = 0xF89B40;         // static "" used when a NativeString buffer is NULL
constexpr u32 kPlaneSquadronGen = 0xCEA760; // "PlaneSquadronGen"
constexpr u32 V_SetPos = 0x118, V_SetHeading = 0x11C;
constexpr double kPiD = 3.1415927410125732;      // [CE3D28]
constexpr double kDeg = 180.0;                   // [CE3D20]
constexpr double kHalfPi = 1.5707963705062866;   // [CE3830]
constexpr double kInv256 = 0.00390625;           // [D19918]
constexpr double k255 = 255.0;                   // [CE4B48]

// conventions (= ENG in lb_harness.py; 'cl' = byte register argument, 'ecxs'/'edxs' char* in a register,
// 'ecxo' out float[3] in ecx, 'edx' dword in edx, 'V' pointer to float[3] (3 logical slots), 'pv3'/'pm'/'pb' out
// pointers to float[3] / float[16] / bool byte)
constexpr EngSpec kSpawnEng[] = {
    {F_FindHidden, true, "s", 4, "rec*"},          {F_Random, true, "f f", 8, "ST0"},   // ecx = 1 (stream id)
    {F_GroundHeight, true, "V pf", 8, "bool"},     {F_MatMul, true, "pm i", 8, "float[16]* (= out)"},
    {F_BoxEdge, true, "V V pv3 pv3 pv3 pb", 0x18, "void"},
    {F_PlaceDirectly, false, "ecxo edx V f f f f f b", 0x1C, "float* (= ecx)"},
    {F_CmpI, false, "ecxs edxs", 0, "int"},        {F_SpawnByName, true, "s s i", 12, "Entity*"},
    {F_ExtraStep, false, "cl", 0, "void"},         {F_ResolveDeferred, true, "", 0, "void"},
};

// x87 fsin / fcos of a float operand, then fstp dword. Real CPU: |x| >= 2^63 -> C2 = 1, operand unchanged; +-inf ->
// invalid, default NaN (FFC00000h); NaN -> the NaN (quiet). In range: the port uses the libm value (the x87 reduces
// with a 66-bit pi: for |x| > ~1e5 the last float bits may differ, threshold rule). Unicorn differs for inf (keeps inf)
// and does not quiet SNaN: the harness keeps both out of its inputs.
inline float X87TrigF(float th, bool cosine) {
    const double d = th;
    if (d != d) return FloatBits(BitsOf(th) | 0x400000);
    if (std::isinf(d)) return FloatBits(0xFFC00000u);
    if (std::fabs(d) >= 9223372036854775808.0) return th;
    return static_cast<float>(cosine ? std::cos(d) : std::sin(d));
}

inline u32 Bits(float f) { return BitsOf(f); }
inline float F(double v) { return static_cast<float>(v); }      // fstp dword
inline float QuietF(float f) {                                   // fld dword + fstp dword: SNaN -> QNaN
    if (f != f) return FloatBits(BitsOf(f) | 0x400000);
    return f;
}
struct X87 {
    bool pc53;
    static double NanPick(double a, double b) {
        uint64_t ua, ub;
        std::memcpy(&ua, &a, 8);
        std::memcpy(&ub, &b, 8);
        constexpr uint64_t Q = 1ull << 51, M = (1ull << 52) - 1;
        const bool na = a != a, nb = b != b;
        uint64_t r;
        if (na && nb) {
            const bool qa = (ua & Q) != 0, qb = (ub & Q) != 0;
            // larger significand; equal significands -> the positive one (checked on the host CPU 11/12: fmulp/faddp
            // FFC00000h, 7FC00000h -> 7FC00000h in both orders; laptop seed 11610622 = -sin(NaN) * NaN)
            r = qa != qb ? (qa ? ua : ub)
                         : (ub & M) > (ua & M) ? ub : (ua & M) > (ub & M) ? ua : ((ua >> 63) ? ub : ua);
        } else {
            r = na ? ua : ub;
        }
        r |= Q;
        double d;
        std::memcpy(&d, &r, 8);
        return d;
    }
    double add(double a, double b) const {
        if (a != a || b != b) return NanPick(a, b);
        return pc53 ? a + b : ::luabind::Add24(a, b);
    }
    double sub(double a, double b) const {
        if (a != a || b != b) return NanPick(a, b);
        return pc53 ? a - b : ::luabind::Sub24(a, b);
    }
    double mul(double a, double b) const {
        if (a != a || b != b) return NanPick(a, b);
        return pc53 ? a * b : ::luabind::Mul24(a, b);
    }
    double div(double a, double b) const {
        if (a != a || b != b) return NanPick(a, b);
        return pc53 ? a / b : ::luabind::Div24(a, b);
    }
};
// CRT helpers
// _CIsqrt (fsqrt): NaN -> the NaN quieted (sign kept), < 0 -> indefinite FFC00000h. Explicit: the MSVC CRT sqrt of the
// host returns -nan(ind) for a NaN operand (laptop seed 11610622: r = NaN -> RaySphere hit -> sqrt(NaN)).
inline float CrtSqrtF(float v) {
    if (v != v) return FloatBits(BitsOf(v) | 0x400000);
    if (v < 0.0f) return FloatBits(0xFFC00000u);
    return F(std::sqrt(static_cast<double>(v)));
}
inline float CrtAtan2F(float y, float x) {                       // _CIatan2 (fpatan): NaN operand -> x87 rule
    if (y != y || x != x) return F(X87::NanPick(y, x));
    return F(std::atan2(static_cast<double>(y), static_cast<double>(x)));
}
inline i32 FistpTruncLo(float f) {                               // fistp qword with RC = truncate, low dword
    const double d = f;
    if (!(d >= -9223372036854775808.0 && d < 9223372036854775808.0)) return 0;   // indefinite 8000..0 -> low 0
    return static_cast<i32>(static_cast<uint32_t>(static_cast<uint64_t>(static_cast<int64_t>(d))));
}

// 0x419440 Vector3f_Length(ecx = v): float(sqrt(float(float(x*x) + float(y*y) [reg] + float(z*z))))
inline float Length3(const X87& x, const float v[3]) {
    const float x2 = F(x.mul(v[0], v[0]));
    const float y2 = F(x.mul(v[1], v[1]));
    const double s = x.add(x2, y2);
    const float z2 = F(x.mul(v[2], v[2]));
    return CrtSqrtF(F(x.add(s, z2)));
}

// 0x941FA0 RingPoints(ecx = p1, edx = p2, &pos, a, b, c, lo, hi) ret 18h: th = Random(lo, hi); s = sin th, k = cos th;
//   p1 = (pos.x + (-s)a, c, pos.z + a k); p2 = (pos.x + (-s)b, c, pos.z + b k)
template <class H> void RingPoints(H& h, const X87& x, const float pos[3], float a, float b, float c, float lo, float hi,
                                   float p1[3], float p2[3]) {
    const float th = F(h.EF(F_Random, 1, {Bits(lo), Bits(hi)}));   // mov ecx, 1
    const float s = X87TrigF(th, false);
    const float k = X87TrigF(th, true);
    const float ns = -s;
    const float dxa = F(x.mul(ns, a)), dza = F(x.mul(a, k));
    p1[0] = F(x.add(pos[0], dxa));
    p1[2] = F(x.add(pos[2], dza));
    const float dxb = F(x.mul(ns, b)), dzb = F(x.mul(b, k));
    p2[0] = F(x.add(pos[0], dxb));
    p2[2] = F(x.add(pos[2], dzb));
    p1[1] = c;    // the x87 store of pos.y + 0.0 is overwritten by the movss of c
    p2[1] = c;
}

// 0x941AA0 RaySphere(ecx = o, edx = d, &c, r, &t0, &t1) ret 10h
inline bool RaySphere(const X87& x, const float o[3], const float d[3], const float c[3], float r, float& t0, float& t1) {
    const float vx = F(x.sub(c[0], o[0])), vy = F(x.sub(c[1], o[1])), vz = F(x.sub(c[2], o[2]));
    const float s = F(x.add(x.add(x.mul(d[0], vx), x.mul(d[1], vy)), x.mul(d[2], vz)));
    const float dxs = F(x.mul(d[0], s)), dys = F(x.mul(d[1], s)), dzs = F(x.mul(s, d[2]));
    const float qx = F(x.add(o[0], dxs)), qy = F(x.add(o[1], dys)), qz = F(x.add(o[2], dzs));
    const float wx = F(x.sub(qx, c[0])), wy = F(x.sub(qy, c[1])), wz = F(x.sub(qz, c[2]));
    const float d2 = F(x.add(x.add(x.mul(wy, wy), x.mul(wx, wx)), x.mul(wz, wz)));
    const float r2 = F(x.mul(r, r));
    if (d2 >= r2) return false;                    // fcomi + jb: hit when d2 < r2 or unordered
    const float hh = CrtSqrtF(F(x.sub(r2, d2)));
    t0 = F(x.sub(s, hh));
    t1 = F(x.add(hh, s));
    return true;
}

// 0x941C20 ClearMaskInSphere(ecx = o, edx = d, dist, &c, r, mask) ret 10h: c.y = o.y; the segment part inside the
//   sphere, clamped to [0, dist], clears mask[floor(t0/dist*255) .. floor(t1/dist*255)] (memset).
//   EXE CRASH: dist 0 / NaN -> index 0x80000000 -> memset far outside the stack mask (fault in memset).
template <class H> void ClearMaskInSphere(H& h, const X87& x, const float o[3], const float d[3], float dist, float c[3],
                                          float r, uint8_t mask[256]) {
    c[1] = QuietF(o[1]);
    float t0 = 0, t1 = 0;
    if (!RaySphere(x, o, d, c, r, t0, t1)) return;
    if (0.0f > t0) t0 = 0.0f;
    if (t0 > dist) t0 = dist;
    if (0.0f > t1) t1 = 0.0f;
    if (t1 > dist) t1 = dist;
    const float f0 = F(std::floor(static_cast<double>(F(x.mul(x.div(t0, dist), k255)))));
    const i32 i0 = bindhot::FtolSse(f0);
    const float f1 = F(std::floor(static_cast<double>(F(x.mul(x.div(t1, dist), k255)))));
    const i32 i1 = FistpTruncLo(f1);
    const u32 n = static_cast<u32>(i1 - i0 + 1);
    if (i0 < 0 || i0 > 256 || n > static_cast<u32>(256 - i0)) {
        h.Crash("ClearMaskInSphere: memset outside the mask");
        return;
    }
    std::memset(mask + i0, 0, n);
}

// 0x9426D0 LineSearch(ecx = out, edx = cls, &a, &b, &found) ret 0Ch: 256 samples along a->b; a sample is blocked when
//   outside the world box (game +711Ch..+7130h), or (a.y < 10) when the ground under any point of its 1/256 step is
//   above -10 (World_GroundHeightAt every 50 units); then spheres around every entity of the list [[g+19CCh]+58h]
//   (radius 100 for the same class within 100 height, else 2000 within 500) clear samples. out = first free sample.
template <class H> void LineSearch(H& h, const X87& x, u32 cls, const float A[3], const float B[3], bool& found,
                                   float out[3]) {
    found = false;
    uint8_t mask[256];
    std::memset(mask, 1, sizeof mask);
    const float ax = A[0], ay = A[1], az = A[2];
    const float dv[3] = {F(x.sub(B[0], ax)), F(x.sub(B[1], ay)), F(x.sub(B[2], az))};
    const float len = Length3(x, dv);
    float inv = 0.0f;
    if (len > 0.0f) inv = F(x.div(1.0, len));
    const float u[3] = {F(x.mul(dv[0], inv)), F(x.mul(dv[1], inv)), F(x.mul(inv, dv[2]))};
    const float l2 = F(x.add(x.add(x.mul(dv[1], dv[1]), x.mul(dv[0], dv[0])), x.mul(dv[2], dv[2])));
    float dist = 0.0f;
    if (static_cast<double>(l2) > 1e-10) dist = CrtSqrtF(l2);
    const float step = F(x.mul(dist, kInv256));
    const float sx = F(x.mul(u[0], step)), sy = F(x.mul(u[1], step)), sz = F(x.mul(u[2], step));
    float px = ax, py = ay, pz = az;
    u32 g = h.U32(kGame);
    for (int i = 0; i < 256; ++i) {
        if (h.F32(g + 0x711C) > px || px > h.F32(g + 0x7128) || pz > h.F32(g + 0x7124) || h.F32(g + 0x7130) > pz) {
            mask[i] = 0;
        } else if (h.F32(0xCE38B8) > A[1]) {          // comiss [10.0f], a.y (re-read through the pointer)
            const double stepd = step;
            float t = 0.0f;
            if (step > 0.0f) {
                for (;;) {
                    const float a1 = F(x.mul(u[0], t)), a2 = F(x.mul(u[1], t)), a3 = F(x.mul(t, u[2]));
                    u32 io[4] = {Bits(F(x.add(a1, px))), Bits(F(x.add(a2, py))), Bits(F(x.add(a3, pz))), 0};
                    const u32 ok = h.EOut(F_GroundHeight, h.U32(g + 0x19CC), io, 4);
                    g = h.U32(kGame);
                    if (Lo(ok) && FloatBits(io[3]) > h.F32(0xCE6848)) {   // comiss height, [-10.0f]
                        mask[i] = 0;
                        break;
                    }
                    if (mask[i] == 0) break;
                    h.Spin();                          // EXE HANG: step inf/huge (t + 50 absorbs) loops forever
                    t = F(x.add(t, 50.0));
                    if (!(stepd > static_cast<double>(t))) break;
                }
            }
        }
        px = F(x.add(sx, px));
        py = F(x.add(sy, py));
        pz = F(x.add(sz, pz));
    }
    for (u32 n = h.U32(h.U32(g + 0x19CC) + 0x58); n; n = h.U32(n + 4)) {
        const u32 e = h.U32(n + 8);
        if (h.U8(e + 0xC8) == 0) {                     // inlined EntityPose refresh: world = local * parent world
            if (h.U32(e + 0x3C)) h.CallVoid(F_RefreshWorld, h.U32(e + 0x3C));
            const u32 par = h.U32(e + 0x3C);
            u32 m[17] = {};
            if (par) {
                m[16] = par + 0xCC;
                h.EOut(F_MatMul, e + 0x74, m, 17);
            } else {
                for (int k = 0; k < 16; ++k) m[k] = h.U32(e + 0x74 + 4 * k);
            }
            for (int k = 0; k < 16; ++k) h.WF(e + 0xCC + 4 * k, QuietF(FloatBits(m[k])));
            h.W8(e + 0xC8, 1);
            h.W8(e + 0x10C, 0);
        }
        float c[3] = {h.F32(e + 0xFC), h.F32(e + 0x100), h.F32(e + 0x104)};
        const float dh = std::fabs(F(x.sub(A[1], c[1])));
        float r;
        if (h.U32(e + 0x54) == cls) {
            if (dh > 100.0f) continue;
            r = h.F32(0xCE3D08);                       // 100.0f
        } else {
            if (dh > 500.0f) continue;
            r = h.F32(0xCFFD60);                       // 2000.0f
        }
        ClearMaskInSphere(h, x, A, u, dist, c, r, mask);
    }
    int i = 0;
    while (i < 256 && mask[i] == 0) ++i;
    if (i < 256) found = true;
    const float vx = F(x.mul(u[0], dist)), vy = F(x.mul(u[1], dist)), vz = F(x.mul(dist, u[2]));
    const float f = F(static_cast<double>(i) * kInv256);
    const float wx = F(x.mul(vx, f)), wy = F(x.mul(vy, f)), wz = F(x.mul(f, vz));
    out[0] = F(x.add(A[0], wx));
    out[1] = F(x.add(wy, A[1]));
    out[2] = F(x.add(A[2], wz));
}
}  // namespace spawn

// 0x944680 Spawn(class, mode, pos|unit, a, b, c, ang1, ang2 [, name|nil] [, direct]):
//   rec = FindHiddenEntityRecord(class); pos = unit position (RefreshWorld first) or ReadVector3; angles deg -> rad;
//   mode 1: angles += atan2(M[+28h], M[+20h]) - pi/2 of the unit (EXE CRASH when arg 3 is not a unit: [0+C8h]);
//   direct ? PlaceDirectly : RingPoints + LineSearch (+ FirstBoxEdgeCrossing + 2 LineSearch) -> none found: nil;
//   e = SpawnEntityByName(class, name, 0); RunExtraFixedStep(1); [vt+118h](e, &p); [vt+11Ch](e, heading);
//   push thisTable[e]; ResolveDeferredReferences.  EXE CRASH: rec 0 ([rec+10h]), e 0 ([e] vtable).
template <class H> int Spawn(H& h) {
    using namespace spawn;
    const X87 x{h.Pc53()};
    const u32 cls = h.ArgStr(0);
    h.StrOrCrash(cls);                               // NativeString_Assign(GetString(arg1))
    const u32 rec = h.E(F_FindHidden, h.U32(kSceneDb), {cls});
    const i32 mode = LuaGetInteger(h.ArgNum(1));
    u32 e = 0;
    float pos[3] = {0, 0, 0};
    if (h.ArgIsEntity(2)) {
        e = h.ArgPtr(2);
        if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
        pos[0] = h.F32(e + 0xFC);
        pos[1] = h.F32(e + 0x100);
        pos[2] = h.F32(e + 0x104);
    } else {
        h.ArgVec(2, pos);
    }
    const float a = static_cast<float>(h.ArgNum(3));
    const float b = static_cast<float>(h.ArgNum(4));
    const float c = static_cast<float>(h.ArgNum(5));
    // GetNumber 0xB66270 = fstp dword / fld dword of lua_tonumber: the angle is float before fmul pi / fdiv 180
    float r6 = F(x.div(x.mul(static_cast<float>(h.ArgNum(6)), kPiD), kDeg));
    float r7 = F(x.div(x.mul(static_cast<float>(h.ArgNum(7)), kPiD), kDeg));
    if (mode == 1) {
        if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
        if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
        const float m28 = QuietF(h.F32(e + 0xCC + 0x28)), m20 = QuietF(h.F32(e + 0xCC + 0x20));
        const float hd = F(x.sub(CrtAtan2F(m28, m20), kHalfPi));
        r6 = F(x.add(hd, r6));
        r7 = F(x.add(hd, r7));
    }
    u32 name = cls;                                  // a copy of the class name
    int idx = 8;
    if (h.ArgCount() > 8) {
        const int t = h.ArgType(8);
        if (t == 4) {
            name = h.ArgStr(8);
            idx = 9;
        } else if (t == 0) {
            idx = 9;
        }
    }
    bool direct = false;
    if (h.ArgCount() > idx && h.ArgType(idx) == T_Bool) direct = h.ArgBool(idx);
    const u32 cl = h.U32(rec + 0x10);
    float sp[3] = {0, 0, 0};
    if (direct) {
        const u32 plane = h.E(F_CmpI, 0, {h.U32(rec + 0xC), kPlaneSquadronGen}) == 0 ? 1u : 0u;
        u32 io[13] = {0, 0, 0, cl, Bits(pos[0]), Bits(pos[1]), Bits(pos[2]), Bits(a), Bits(b), Bits(c),
                      Bits(r6), Bits(r7), plane};
        h.EOut(F_PlaceDirectly, 0, io, 13);
        for (int k = 0; k < 3; ++k) sp[k] = FloatBits(io[k]);
    } else {
        float p1[3], p2[3];
        RingPoints(h, x, pos, a, b, c, r6, r7, p1, p2);
        bool found = false;
        LineSearch(h, x, cl, p1, p2, found, sp);
        if (!found) {
            u32 io[16] = {Bits(p1[0]), Bits(p1[1]), Bits(p1[2]), Bits(p2[0]), Bits(p2[1]), Bits(p2[2])};
            h.EOut(F_BoxEdge, h.U32(kGame), io, 16);
            if (!Lo(io[15])) {
                h.PushNil();
                return h.Results();
            }
            const float q1[3] = {FloatBits(io[6]), FloatBits(io[7]), FloatBits(io[8])};
            const float q2[3] = {FloatBits(io[9]), FloatBits(io[10]), FloatBits(io[11])};
            const float q3[3] = {FloatBits(io[12]), FloatBits(io[13]), FloatBits(io[14])};
            LineSearch(h, x, cl, q1, q2, found, sp);
            if (!found) {
                LineSearch(h, x, cl, q1, q3, found, sp);
                if (!found) {
                    h.PushNil();
                    return h.Results();
                }
            }
        }
    }
    const u32 ent = h.E(F_SpawnByName, h.U32(kGame), {cls, name, 0u});
    h.E(F_ExtraStep, 0, {1u});                       // fastcall, mov cl, 1 (upper bytes of ecx not used)
    const float dz = F(x.sub(sp[2], pos[2]));
    const float dx = F(x.sub(sp[0], pos[0]));
    const float hdg = F(x.add(CrtAtan2F(dz, dx), kHalfPi));
    h.V(ent, V_SetPos, {Bits(sp[0]), Bits(sp[1]), Bits(sp[2])});
    h.V(ent, V_SetHeading, {Bits(hdg)});
    h.PushUnit(h.U16(ent + 0x174));
    h.E(F_ResolveDeferred, h.U32(kSceneDb));
    return h.Results();
}
}  // namespace luabinding
