// lua_binding turn 4, group ent (claude3 port_lua_binding_1211, 11/12/2026). CHUA THU in game.
// Bindings of this group, 1:1 from the exe machine code (capstone, MOD\agents\claude3\port_lua_binding_1211\asm\<addr>.txt).
// Order of LB_T4_LIST_ENT = BINDS of test/lb_t4_ent.py.
//
// SessionMessage: the exe builds the message on its stack (SessionMessage_ConstructBase 0x75B430 + the binding's own
// field stores) and hands its address to Session_RouteMessage 0x77C2A0 (thiscall ecx = entity, (msg*, route, flag)
// ret 0Ch). ConstructBase is small and pure (reads [[E188A8]+18ECh] and the slot table at +18CCh) and is ported here
// (MsgBase), as are the ENTITY_RELOCATE constructors 0x888F30 / 0x7EDF00. The host gets the message as 14 dwords
// (0x38 bytes, argument kind "emsg"): the DLL passes the address of the buffer, the harness compares the fields the
// exe defines (padding bytes are stack garbage in the exe).
#pragma once
#include <cstring>

namespace luabinding {
namespace ent {
// ---- engine functions (conventions = ENG of test/lb_t4_ent.py)
constexpr u32 F_Route = 0x77C2A0;             // Session_RouteMessage(e, SessionMessage*, route, flag) ret 0Ch
constexpr u32 F_ElevatorAttach = 0x951F40;    // Plane_SetElevatorAttachment(plane, bool) ret 4 (ecx may be 0: exe too)
constexpr u32 F_ReconForce = 0x805CF0;        // ReconDetection_ForceLevel(rd, level) ret 4
constexpr u32 F_FormationShape = 0x70EFD0;    // UnitGroup_ApplyFormationShape(group, n) ret 4
constexpr u32 F_FormationMsg = 0x77A080;      // SessionMessage_FORMATION_SET_Construct(msg, group) ret 4 -> msg
constexpr u32 F_FormationSend = 0x77C880;     // UnitGroup_BroadcastFormation(session, msg*) ret 4
constexpr u32 F_Free = 0xBF6989;              // free (cdecl)
constexpr u32 F_FormationFollower = 0x7788B0; // Unit_IsFormationFollower(e) -> al (result unused by the bindings)
// ---- vtable slots
constexpr u32 V_SetPos = 0x118, V_SetHeading = 0x11C, V_SetMatrix = 0x120, V_PoseCommit = 0xD8;
// ---- message vtables (identify the message kind)
constexpr u32 MV_Base = 0xD02C68, MV_Damage = 0xD0334C, MV_CmdBuilding = 0xCFADD0, MV_Spawnpoint = 0xD02EC0,
              MV_Catapult = 0xCE53AC, MV_Repair = 0xD03360, MV_Relocate = 0xD02F24;
constexpr double kDegPi = 3.1415927410125732;   // [0xCE3D28]
constexpr double kDeg180 = 180.0;               // [0xCE3D20]

struct Msg {
    u32 w[14] = {};
    void D(u32 o, u32 v) { std::memcpy(reinterpret_cast<uint8_t*>(w) + o, &v, 4); }
    void F(u32 o, float f) { std::memcpy(reinterpret_cast<uint8_t*>(w) + o, &f, 4); }
    void W16(u32 o, uint16_t v) { std::memcpy(reinterpret_cast<uint8_t*>(w) + o, &v, 2); }
    void B(u32 o, uint8_t v) { reinterpret_cast<uint8_t*>(w)[o] = v; }
};
// 0x75B430 SessionMessage_ConstructBase(msg, id) ret 4
template <class H> void MsgBase(H& h, Msg& m, uint8_t id) {
    m.D(4, 3);
    m.D(8, 0);
    m.D(0xC, 0);
    m.D(0, MV_Base);
    m.B(0x10, id);
    const u32 g = h.U32(kGame);
    const i32 i = static_cast<i32>(h.U32(g + 0x18EC));
    m.D(0x14, (i >= 0 && i <= 7) ? h.U32(g + 0x18CC + 4 * static_cast<u32>(i)) : 0u);
}
template <class H> void Route(H& h, u32 e, const Msg& m, u32 route, u32 flag) {
    u32 a[16];
    std::memcpy(a, m.w, sizeof m.w);
    a[14] = route;
    a[15] = flag;
    h.EOut(F_Route, e, a, 16);
}
// 0x888F30 (withHeading: msg, &pos, heading, arg3) ret 0Ch / 0x7EDF00 (msg, &pos, arg3) ret 8: ENTITY_RELOCATE (97h)
// {+1Ch 0, +20h withHeading, +21h 1, +24h heading (only 0x888F30 writes it), +28h arg3, +2Ch..+34h pos}
template <class H> void MsgRelocatePos(H& h, Msg& m, const float p[3], bool withHeading, float heading, u32 arg3) {
    MsgBase(h, m, 0x97);
    m.W16(0x18, 0);
    m.B(0x1A, 0);
    m.B(0x1C, 0);
    m.B(0x20, withHeading ? 1 : 0);
    m.D(0x28, arg3);
    m.D(0, MV_Relocate);
    m.D(4, 1);
    m.B(0x21, 1);
    if (withHeading) m.F(0x24, heading);
    m.F(0x2C, p[0]);
    m.F(0x30, p[1]);
    m.F(0x34, p[2]);
}
// lua number (degrees) -> radians: fmul qword [CE3D28] / fdiv qword [CE3D20] on the x87 (PC of the thread), fstp dword
inline float DegToRad(double x, bool pc53) {
    const spawn::X87 f{pc53};
    return static_cast<float>(f.div(f.mul(x, kDegPi), kDeg180));
}
}  // namespace ent

// ================================================================ SessionMessage setters
// 0x88E320 SetFireDamage(unit, f [, bool]): message 9Eh {+1Ch float f, +20h byte !bool, +24h 0}, route (7, 0)
template <class H> int SetFireDamage(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    const float f = static_cast<float>(h.ArgNum(1));
    bool b = false;
    if (h.ArgCount() == 3) b = h.ArgBool(2);
    Msg m;
    MsgBase(h, m, 0x9E);
    m.W16(0x18, 0);
    m.D(4, 1);
    m.B(0x1A, 0);
    m.D(0, MV_Damage);
    m.F(0x1C, f);
    m.B(0x20, b ? 0 : 1);
    m.D(0x24, 0);
    Route(h, e, m, 7, 0);
    return h.Results();
}
// 0x88E790 SetWaterDamage(unit, f [, bool]): same message as SetFireDamage, but +24h = 1 (ebp = 1 in this binding)
template <class H> int SetWaterDamage(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    const float f = static_cast<float>(h.ArgNum(1));
    bool b = false;
    if (h.ArgCount() == 3) b = h.ArgBool(2);
    Msg m;
    MsgBase(h, m, 0x9E);
    m.W16(0x18, 0);
    m.D(4, 1);
    m.B(0x1A, 0);
    m.D(0, MV_Damage);
    m.F(0x1C, f);
    m.B(0x20, b ? 0 : 1);
    m.D(0x24, 1);
    Route(h, e, m, 7, 0);
    return h.Results();
}
// 0x89B260 SetCommandBuildingLevel(unit, a [, b]): message D4h {+1Ch a, +20h b (0 without b)}, route (7, 0)
template <class H> int SetCommandBuildingLevel(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    const i32 a = LuaGetInteger(h.ArgNum(1));
    i32 b = 0;                                           // ebp
    if (h.ArgCount() == 3) b = LuaGetInteger(h.ArgNum(2));
    Msg m;
    MsgBase(h, m, 0xD4);
    m.W16(0x18, 0);
    m.D(4, 1);
    m.B(0x1A, 0);
    m.D(0, MV_CmdBuilding);
    m.D(0x1C, static_cast<u32>(a));
    m.D(0x20, static_cast<u32>(b));
    Route(h, e, m, 7, 0);
    return h.Results();
}
// 0x88FAB0 DeactivateSpawnpoint(unit [, n]): one argument -> SupportSite_SetActive 0x84CE60(e, 0) (inline: byte
// [e+340h] = 0); else message BFh {+1Ch n, +20h byte 0}, route (7, 0)
template <class H> int DeactivateSpawnpoint(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    if (h.ArgCount() == 1) {
        h.W8(e + 0x340, 0);
    } else {
        const i32 n = LuaGetInteger(h.ArgNum(1));
        Msg m;
        MsgBase(h, m, 0xBF);
        m.W16(0x18, 0);
        m.D(4, 1);
        m.B(0x1A, 0);
        m.D(0, MV_Spawnpoint);
        m.D(0x1C, static_cast<u32>(n));
        m.B(0x20, 0);
        Route(h, e, m, 7, 0);
    }
    return h.Results();
}
// 0x891D50 ShipUseCatapult(unit [, f]): f only when 2 arguments and lua_type(2) == number (else 0.0); message 7Bh
// {+1Ch byte 0, +20h float f}, route (2, 0)
template <class H> int ShipUseCatapult(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    float f = 0.0f;
    if (h.ArgCount() == 2 && h.ArgType(1) == 3) f = static_cast<float>(h.ArgNum(1));
    Msg m;
    MsgBase(h, m, 0x7B);
    m.W16(0x18, 0);
    m.B(0x1A, 0);
    m.D(4, 1);
    m.B(0x1C, 0);
    m.D(0, MV_Catapult);
    m.F(0x20, f);
    Route(h, e, m, 2, 0);
    return h.Results();
}
// 0x8AD330 RepairEnable(unit, bool): IsKind(6) -> message 9Fh {+1Ch byte bool}, route (7, 0); else byte [e+378h] = bool
template <class H> int RepairEnable(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    const bool k = Lo(h.VCallB(e, V_IsKind, 6));
    const bool b = h.ArgBool(1);
    if (k) {
        Msg m;
        MsgBase(h, m, 0x9F);
        m.W16(0x18, 0);
        m.D(4, 1);
        m.B(0x1A, 0);
        m.D(0, MV_Repair);
        m.B(0x1C, b ? 1 : 0);
        Route(h, e, m, 7, 0);
    } else {
        h.W8(e + 0x378, b ? 1 : 0);
    }
    return h.Results();
}

// ================================================================ member walks
// 0x8A13D0 SetVisibility(unit, bool): squadron (IsKind 18h) -> every member slot i < [e+3CCh] (slot 0 when i > 4:
// the engine call then gets ecx = 0, as in the exe); else plane (IsKind 5) -> e. Plane_SetElevatorAttachment(p, bool).
template <class H> int SetVisibility(H& h) {
    using namespace ent;
    const bool b = h.ArgBool(1);                         // byte [esp+10h] over the dword 1Bh (Resize length) -> 0/1
    const u32 e = h.ArgPtr(0);
    if (Lo(h.VCallB(e, V_IsKind, 0x18))) {
        for (i32 i = 0; i < static_cast<i32>(h.U32(e + 0x3CC)); ++i) {
            const u32 p = static_cast<u32>(i) <= 4 ? h.U32(e + 0x3D0 + 4 * static_cast<u32>(i)) : 0u;
            h.E(F_ElevatorAttach, p, {b ? 1u : 0u});
        }
    } else if (Lo(h.VCallB(e, V_IsKind, 5))) {
        h.E(F_ElevatorAttach, e, {b ? 1u : 0u});
    }
    return h.Results();
}
// 0x8AA8F0 SetForcedReconLevel(unit, level, slot): ReconDetection_ForceLevel(x + slot*34h + 1E8h, level) for x = e,
// then the squadron members (IsKind 18h, slot 0 past 4) or the group vector [e+394h] (IsKind 1Ah; MSVC checked
// iterators: a broken vector -> _invalid_parameter 0xBF6713 = crash)
template <class H> int SetForcedReconLevel(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    const i32 lvl = LuaGetInteger(h.ArgNum(1));
    const u32 off = static_cast<u32>(LuaGetInteger(h.ArgNum(2))) * 0x34u;
    h.E(F_ReconForce, off + e + 0x1E8, {static_cast<u32>(lvl)});
    if (Lo(h.VCallB(e, V_IsKind, 0x18))) {
        for (i32 i = 0; i < static_cast<i32>(h.U32(e + 0x3CC)); ++i) {
            const u32 p = static_cast<u32>(i) <= 4 ? h.U32(e + 0x3D0 + 4 * static_cast<u32>(i)) : 0u;
            h.E(F_ReconForce, off + p + 0x1E8, {static_cast<u32>(lvl)});
        }
    } else if (Lo(h.VCallB(e, V_IsKind, 0x1A))) {
        const u32 v = e + 0x394;                         // {?, begin, end}
        // h.Crash does not return in the DLL / native (luaL_error); the harness H returns, so leave explicitly
        u32 it = h.U32(v + 4);
        if (it > h.U32(v + 8)) { h.Crash("SetForcedReconLevel: vector iterator past end"); return 0; }
        for (;;) {
            const u32 end = h.U32(v + 8);
            if (h.U32(v + 4) > end) { h.Crash("SetForcedReconLevel: vector begin > end"); return 0; }
            if (it == end) break;
            if (it >= h.U32(v + 8)) { h.Crash("SetForcedReconLevel: vector deref past end"); return 0; }
            h.E(F_ReconForce, off + h.U32(it) + 0x1E8, {static_cast<u32>(lvl)});
            if (it >= h.U32(v + 8)) { h.Crash("SetForcedReconLevel: vector increment past end"); return 0; }
            it += 4;
        }
    }
    return h.Results();
}
// 0x88FFD0 SetFormationShape(unit, n): group g = [e+284h]; g != 0 -> UnitGroup_ApplyFormationShape(g, n), message
// FORMATION_SET (0x77A080, engine: allocates two arrays at msg+28h/+2Ch) broadcast by [g+14h] (0x77C880), then the
// two arrays are freed (0xBF6989). H::FormationMsg(g, a[2]) builds the message and returns its +28h/+2Ch.
template <class H> int SetFormationShape(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    const u32 g = h.U32(e + 0x284);
    if (g) {
        const i32 n = LuaGetInteger(h.ArgNum(1));
        h.E(F_FormationShape, g, {static_cast<u32>(n)});
        u32 a[2];
        h.FormationMsg(g, a);
        h.E(F_FormationSend, h.U32(g + 0x14), {a[0], a[1]});
        h.E(F_Free, 0, {a[0]});
        h.E(F_Free, 0, {a[1]});
    }
    return h.Results();
}

// ================================================================ Put
// 0x8A9F90 PutTo(unit, {x,y,z} [, heading degrees]): IsKind(2) -> Unit_IsFormationFollower (result unused); heading =
// float(deg * pi / 180) on the x87 (PC of the thread). Multiplayer ([[E188A8]+1FE4h] != 0) and IsKind(2): message
// ENTITY_RELOCATE (0x888F30 with the heading / 0x7EDF00 without), route (1, 0); else [vt+118h](&pos), then
// [vt+11Ch](heading) when given.
template <class H> int PutTo(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    if (Lo(h.VCallB(e, V_IsKind, 2))) h.E(F_FormationFollower, e);
    float p[3] = {0.0f, 0.0f, 0.0f};
    h.ArgVec(1, p);
    bool hasAng = false;
    float ang = 0.0f;
    if (h.ArgCount() == 3) {
        hasAng = true;
        ang = DegToRad(h.ArgNum(2), h.Pc53());
    }
    if (Lo(h.VCallB(e, V_IsKind, 2)) && h.U32(h.U32(kGame) + 0x1FE4) != 0) {
        Msg m;
        MsgRelocatePos(h, m, p, hasAng, ang, 0);
        Route(h, e, m, 1, 0);
    } else {
        h.V(e, V_SetPos, {BitsOf(p[0]), BitsOf(p[1]), BitsOf(p[2])});
        if (hasAng) h.V(e, V_SetHeading, {BitsOf(ang)});
    }
    return h.Results();
}
namespace ent {
inline double QuietBits(u32 b) {                         // fld dword: an SNaN becomes the QNaN (real x87)
    if ((b & 0x7F800000u) == 0x7F800000u && (b & 0x7FFFFFu)) b |= 0x400000u;
    return static_cast<double>(FloatBits(b));
}
// 0x4142E0 Vector3f_TransformAffinePoint(ecx = &v, out, &M): out[j] = ((M[j]*x + M[4+j]*y) + M[8+j]*z) + M[12+j],
// every x87 op rounded to the thread's PC, M[12+j] a memory operand of fadd (not loaded first), fstp dword
template <class H> void TransformAffine(H& h, const float v[3], u32 mtx, float out[3]) {
    const spawn::X87 x{h.Pc53()};
    const double vx = QuietBits(BitsOf(v[0])), vy = QuietBits(BitsOf(v[1])), vz = QuietBits(BitsOf(v[2]));
    for (u32 j = 0; j < 3; ++j) {
        const double a = x.mul(QuietBits(h.U32(mtx + 4 * j)), vx);
        const double b = x.mul(QuietBits(h.U32(mtx + 0x10 + 4 * j)), vy);
        const double c = x.mul(QuietBits(h.U32(mtx + 0x20 + 4 * j)), vz);
        const double t = x.add(x.add(a, b), c);
        out[j] = static_cast<float>(x.add(t, static_cast<double>(FloatBits(h.U32(mtx + 0x30 + 4 * j)))));
    }
}
}  // namespace ent
// 0x8AA560 PutRelTo(unit, ref, {x,y,z} [, heading]): M = copy of ref's world matrix (ref+CCh, refreshed when byte
// [ref+C8h] == 0, and refreshed again after the copy), translation = TransformAffinePoint(v, live matrix); IsKind(6)
// and not IsKind(8) -> translation y = 0; [vt+114h](); IsKind(2) -> IsFormationFollower; [vt+120h](&M);
// 4 arguments -> [vt+11Ch](heading); [vt+0D8h](). Then IsKind(2) and the unit owns its group ([[e+284h]+14h] == e):
// every other member of the group ([g + i*34h + 18h], i < [g+4F8h]) gets [vt+118h](&[F87574]) and [vt+0D8h]().
template <class H> int PutRelTo(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    const u32 r = h.ArgPtr(1);
    float v[3] = {0.0f, 0.0f, 0.0f};
    h.ArgVec(2, v);
    if (h.U8(r + 0xC8) == 0) h.CallVoid(F_RefreshWorld, r);
    u32 M[16];
    for (u32 k = 0; k < 16; ++k) M[k] = h.U32(r + 0xCC + 4 * k);   // rep movsd
    if (h.U8(r + 0xC8) == 0) h.CallVoid(F_RefreshWorld, r);
    float t[3];
    TransformAffine(h, v, r + 0xCC, t);
    for (u32 k = 0; k < 3; ++k) M[12 + k] = BitsOf(t[k]);
    if (Lo(h.VCallB(e, V_IsKind, 6)) && !Lo(h.VCallB(e, V_IsKind, 8))) M[13] = 0;   // xorps: +0.0
    h.VCall0(e, V_Director);
    if (Lo(h.VCallB(e, V_IsKind, 2))) h.E(F_FormationFollower, e);
    h.V(e, V_SetMatrix, {M[0], M[1], M[2], M[3], M[4], M[5], M[6], M[7], M[8], M[9], M[10], M[11], M[12], M[13],
                         M[14], M[15]});
    if (h.ArgCount() == 4) h.V(e, V_SetHeading, {BitsOf(DegToRad(h.ArgNum(3), h.Pc53()))});
    h.V(e, V_PoseCommit);
    if (Lo(h.VCallB(e, V_IsKind, 2))) {
        const u32 g0 = h.U32(e + 0x284);                 // Unit_IsOccupantOwner 0x778890 (inline)
        if (g0 && h.U32(g0 + 0x14) == e) {
            const i32 n = static_cast<i32>(h.U32(h.U32(e + 0x284) + 0x4F8));
            for (i32 i = 0; i < n; ++i) {
                const u32 g = h.U32(e + 0x284);          // UnitGroup_MemberAt 0x70D060 (inline)
                const u32 s = h.U32(static_cast<u32>(i) * 0x34u + g + 0x18);
                if (s == e) continue;
                h.V(s, V_SetPos, {h.U32(kZeroVec), h.U32(kZeroVec + 4), h.U32(kZeroVec + 8)});
                h.V(s, V_PoseCommit);
            }
        }
    }
    return h.Results();
}
// ================================================================ TurnTo
namespace ent {
constexpr u32 V_SetWorldMatrix = 0x88;          // [vt+88h](const Matrix4*) ret 4
constexpr u32 F_PartsObject = 0x80E490;         // UnitInstance_GetPartsObject(e) -> parts
constexpr u32 F_NodeSetTransform = 0xC56CF0;    // scene node SetTransform(node = [parts+2Ch], const Matrix3x4*) ret 4
constexpr double kHalfPi = 1.5707963705062866;  // [0xCE3830]
constexpr double kTwoPi = 6.2831854820251465;   // [0xCE3828]
constexpr double kParallel = 0.9990000128746033;   // [0xD0D0A0]
inline float Fl(double v) { return static_cast<float>(v); }   // fstp dword
inline double Q(float f) { return QuietBits(BitsOf(f)); }    // fld dword
using spawn::QuietF;                                          // float -> float (fld + fstp)
// 0x419510 Vector3f_Normalize(ecx = out, edx = in) -> out
inline void Normalize3(const spawn::X87& x, const float in[3], float out[3]) {
    const float l = spawn::Length3(x, in);
    const float inv = l > 0.0f ? Fl(x.div(1.0, l)) : 0.0f;    // fcomi / jbe: NaN -> 0
    out[0] = Fl(x.mul(Q(in[0]), inv));
    out[1] = Fl(x.mul(Q(in[1]), inv));
    out[2] = Fl(x.mul(inv, in[2]));                           // fmul dword [in+8]
}
// 0x4F9B30 Vector3f_Cross(ecx = out, edx = a, b) ret 4: out = a x b
inline void Cross3(const spawn::X87& x, const float a[3], const float b[3], float out[3]) {
    out[0] = Fl(x.sub(x.mul(Q(a[1]), Q(b[2])), x.mul(Q(a[2]), Q(b[1]))));
    out[1] = Fl(x.sub(x.mul(Q(a[2]), Q(b[0])), x.mul(Q(a[0]), Q(b[2]))));
    out[2] = Fl(x.sub(x.mul(Q(a[0]), Q(b[1])), x.mul(Q(a[1]), Q(b[0]))));
}
inline float SseNegZeroSub(float c) {                         // subss: -0.0f - c (NaN: c quieted, sign kept)
    if (c != c) return FloatBits(BitsOf(c) | 0x400000u);
    return -c;
}
// 0x85DC80 Matrix_OrthonormalizeBasisRows(ecx = M): rows r0 = M[0..2], r1 = M[4..6], r2 = M[8..10]
inline void Orthonormalize(const spawn::X87& x, float* M) {
    float* r0 = M;
    float* r1 = M + 4;
    float* r2 = M + 8;
    const float l = spawn::Length3(x, r2);
    const float inv = l > 0.0f ? Fl(x.div(1.0, l)) : 0.0f;
    const float t[3] = {Fl(x.mul(Q(r2[0]), inv)), Fl(x.mul(Q(r2[1]), inv)), Fl(x.mul(inv, r2[2]))};
    r2[0] = t[0];
    r2[1] = t[1];
    r2[2] = t[2];
    const float d = Fl(x.add(x.add(x.mul(Q(r1[1]), r2[1]), x.mul(Q(r1[0]), r2[0])), x.mul(Q(r1[2]), r2[2])));
    const float ad = FloatBits(BitsOf(d) & 0x7FFFFFFFu);      // fabs, fstp dword
    float tmp[3];
    if (static_cast<double>(ad) > kParallel) {
        const float d2 = Fl(x.add(x.add(x.mul(Q(r2[1]), r0[1]), x.mul(Q(r2[0]), r0[0])), x.mul(Q(r2[2]), r0[2])));
        const float u[3] = {Fl(x.mul(Q(r2[0]), d2)), Fl(x.mul(Q(r2[1]), d2)), Fl(x.mul(d2, r2[2]))};
        for (int k = 0; k < 3; ++k) r0[k] = Fl(x.sub(Q(r0[k]), u[k]));
        Normalize3(x, r0, tmp);
        for (int k = 0; k < 3; ++k) r0[k] = QuietF(tmp[k]);
        float c[3];
        Cross3(x, r0, r2, c);
        for (int k = 0; k < 3; ++k) r1[k] = SseNegZeroSub(c[k]);
        Normalize3(x, r1, tmp);
        for (int k = 0; k < 3; ++k) r1[k] = QuietF(tmp[k]);
    } else {
        const float u[3] = {Fl(x.mul(Q(d), r2[0])), Fl(x.mul(Q(r2[1]), d)), Fl(x.mul(Q(d), r2[2]))};
        for (int k = 0; k < 3; ++k) r1[k] = Fl(x.sub(Q(r1[k]), u[k]));
        Normalize3(x, r1, tmp);
        for (int k = 0; k < 3; ++k) r1[k] = QuietF(tmp[k]);
        float c[3];
        Cross3(x, r1, r2, c);
        for (int k = 0; k < 3; ++k) r0[k] = c[k];                // movss
        Normalize3(x, r0, tmp);
        for (int k = 0; k < 3; ++k) r0[k] = QuietF(tmp[k]);
    }
}
// 0x7B4E90 Vector3_CompassHeading(ecx = v): h = float(pi/2 - float(atan2(v.z, v.x))); h < 0 -> float(h + 2pi)
inline float CompassHeading(const spawn::X87& x, const float v[3]) {
    const float a = spawn::CrtAtan2F(QuietF(v[2]), QuietF(v[0]));
    float hd = Fl(x.sub(kHalfPi, a));
    if (0.0f > hd) hd = Fl(x.add(hd, kTwoPi));                   // fcompi 0, h: jbe (0 <= h or NaN) keeps h
    return hd;
}
// common tail of EntityTurnToEntity / EntityTurnToPosition: direction d (floats, y already 0 when not 3D)
template <class H> void TurnTail(H& h, u32 e, const float d[3]) {
    const spawn::X87 x{h.Pc53()};
    float M[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, d[0], d[1], d[2], 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
    Orthonormalize(x, M);
    if (h.U32(h.U32(kGame) + 0x1FE4) != 0 && Lo(h.VCallB(e, V_IsKind, 2))) {
        if (!Lo(h.E(F_FormationFollower, e))) {
            const float hd = Fl(-static_cast<double>(CompassHeading(x, d)));   // fchs, fstp dword
            Msg m;                                           // 0x7EDEB0 ENTITY_RELOCATE (msg, heading, 0) ret 8
            MsgBase(h, m, 0x97);
            m.W16(0x18, 0);
            m.B(0x1A, 0);
            m.B(0x1C, 0);
            m.B(0x21, 0);
            m.D(0x28, 0);
            m.D(4, 1);
            m.D(0, MV_Relocate);
            m.B(0x20, 1);
            m.F(0x24, hd);
            Route(h, e, m, 1, 0);
        }
        return;
    }
    auto setm = [&](u32 s) {
        if (h.U8(s + 0xC8) == 0) h.CallVoid(F_RefreshWorld, s);
        u32 b[16];
        for (int k = 0; k < 16; ++k) b[k] = BitsOf(M[k]);
        b[12] = h.U32(s + 0xFC);                             // movss copies of the position
        b[13] = h.U32(s + 0x100);
        b[14] = h.U32(s + 0x104);
        for (int k = 12; k < 15; ++k) M[k] = FloatBits(b[k]);
        h.V(s, V_SetWorldMatrix, {b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], b[8], b[9], b[10], b[11], b[12],
                                  b[13], b[14], b[15]});
    };
    if (Lo(h.VCallB(e, V_IsKind, 0x18))) {
        for (i32 i = 0; i < static_cast<i32>(h.U32(e + 0x3CC)); ++i)
            setm(static_cast<u32>(i) <= 4 ? h.U32(e + 0x3D0 + 4 * static_cast<u32>(i)) : 0u);
    } else if (Lo(h.VCallB(e, V_IsKind, 6))) {
        setm(e);
        u32 c[12];                                           // 0xC336C0: Matrix4 -> Matrix3x4 (fld / fstp copies)
        const int src[12] = {0, 1, 2, 4, 5, 6, 8, 9, 10, 12, 13, 14};
        for (int k = 0; k < 12; ++k) c[k] = BitsOf(QuietF(M[src[k]]));
        const u32 parts = h.E(F_PartsObject, e);
        h.E(F_NodeSetTransform, h.U32(parts + 0x2C), {c[0], c[1], c[2], c[3], c[4], c[5], c[6], c[7], c[8], c[9],
                                                       c[10], c[11]});
    } else {
        setm(e);
    }
}
}  // namespace ent
// 0x8A0A10 EntityTurnToEntity(unit, target [, 3d]): d = target.pos - unit.pos (refresh both when stale; y = 0 unless
// 3 arguments and 3d true), basis rows (1,0,0), (0,1,0), d orthonormalized (0x85DC80). Multiplayer and IsKind(2):
// unless IsFormationFollower, message ENTITY_RELOCATE heading = -CompassHeading(d), route (1, 0). Else
// [vt+88h](&M) with M row 3 = position, for the squadron members (IsKind 18h, slot 0 past 4) / the unit (IsKind 6:
// also the parts scene node [[parts]+2Ch] gets the 3x4 matrix by 0xC56CF0) / the unit.
template <class H> int EntityTurnToEntity(H& h) {
    using namespace ent;
    const u32 t = h.ArgPtr(1);
    const u32 e = h.ArgPtr(0);
    if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
    const u32 p[3] = {h.U32(e + 0xFC), h.U32(e + 0x100), h.U32(e + 0x104)};
    if (h.U8(t + 0xC8) == 0) h.CallVoid(F_RefreshWorld, t);
    const spawn::X87 x{h.Pc53()};
    float d[3];
    for (u32 k = 0; k < 3; ++k) d[k] = Fl(x.sub(QuietBits(h.U32(t + 0xFC + 4 * k)), FloatBits(p[k])));
    const bool flag = h.ArgCount() == 3 && h.ArgBool(2);
    if (!flag) d[1] = 0.0f;
    TurnTail(h, e, d);
    return h.Results();
}
// 0x8A0F10 EntityTurnToPosition(unit, {x,y,z} [, 3d]): as EntityTurnToEntity with d = pos - unit.pos
template <class H> int EntityTurnToPosition(H& h) {
    using namespace ent;
    const u32 e = h.ArgPtr(0);
    float v[3] = {0.0f, 0.0f, 0.0f};
    h.ArgVec(1, v);
    if (h.U8(e + 0xC8) == 0) h.CallVoid(F_RefreshWorld, e);
    const spawn::X87 x{h.Pc53()};
    float d[3];
    for (u32 k = 0; k < 3; ++k) d[k] = Fl(x.sub(Q(v[k]), FloatBits(h.U32(e + 0xFC + 4 * k))));
    const bool flag = h.ArgCount() == 3 && h.ArgBool(2);
    if (!flag) d[1] = 0.0f;
    TurnTail(h, e, d);
    return h.Results();
}
}  // namespace luabinding

#define LB_T4_LIST_ENT(X)                                                                                             \
    X(SetFireDamage, 0x88E320) X(SetWaterDamage, 0x88E790) X(SetCommandBuildingLevel, 0x89B260)                       \
    X(DeactivateSpawnpoint, 0x88FAB0) X(ShipUseCatapult, 0x891D50) X(RepairEnable, 0x8AD330)                          \
    X(SetVisibility, 0x8A13D0) X(SetForcedReconLevel, 0x8AA8F0) X(SetFormationShape, 0x88FFD0)                        \
    X(PutTo, 0x8A9F90) X(PutRelTo, 0x8AA560) X(EntityTurnToEntity, 0x8A0A10)                           \
    X(EntityTurnToPosition, 0x8A0F10)
