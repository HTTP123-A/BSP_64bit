// lua_binding turn 4, group cam (claude3 port_lua_binding_1211, 11/12/2026). CHUA THU in game.
// Bindings of this group, 1:1 from the exe machine code (capstone, asm\<addr>.txt + tools\fn.py for the helpers).
// Order of LB_T4_LIST_CAM = BINDS of test/lb_t4_cam.py.
//
// LuaObject_GetNumber 0xB66270 = lua_tonumber, fstp dword, fld dword: every number argument is a FLOAT first.
// x87: every fadd/fsub/fmul/fdiv of the exe is rounded once to the precision control of the CALLING thread
// (spawn::X87: PC24 -> luabind::Add24/Mul24/Div24, PC53 -> double; two NaN operands -> X87::NanPick). Values the exe
// keeps on the x87 stack stay double here; every fstp dword is spawn::F(). Small pure helpers the bindings call
// (SplitClock 0x443A30, InverseAffine 0xB63D50, TransformPoint 0x4142E0, SetRotationFromEuler 0x467050) are ported
// here; Matrix_ExtractNormalizedBasisAngles 0x42D2E0 stays H::MatrixToEuler (as in GetRotation).
//
// Extra H interface of this group (harness: test/lb_ref_t4_cam.inc, ops 140-149):
//   SetFieldInt(name, i)        LuaObject_SetNativeStringInteger 0xB67460 on the new table: t[name] = i (ret 8)
//   SetSubVec(name, v[3])       LuaObject_SetNewTable 0xB67580 (t[name] = {}) + GetByName 0xB67800 + SetVector3Fields
//                               0x88BA30 on t[name] (x, y, z = v)
//   NStrAssign(dst, s)          NativeString at dst = char* s as the exe inlines it: Resize 0x41DD40(dst, strlen(s), 1),
//                               then memcpy(dst.buf, s, dst.len) when strlen(s) != 0
//   u32 NetStartCsvLog(net)     NetworkPacketStatistics_StartCsvLog 0x789560 (thiscall net, no stack argument, ret 0,
//                               result in AL); it reads its file name from the NativeString at net + 7649ACh
//   Free(p)                     CRT free 0xBF65AC (cdecl)
//   bool ArgIsVec3(k)           LuaObject_IsVector3Table 0x88B840 on argument k (table whose keys are all strings
//                               x/y/z, case-insensitive, with number values (lua_type 3), exactly 3 of them)
//   StaleVec(v[3])              the exe reads 3 floats of its own stack that were never written (see
//                               GameCameraLookAtTarget): DLL / native fill 0, 0, 0 (+ log); harness: the model's stack fill
//   double ArgFieldIdxNum(k, f, i)   tonumber(arg_k[f][i]) through GetByName 0xB67800, GetByIndex 0xB67720, GetNumber
//                               0xB66270 (Lua error = exe error when arg_k / arg_k[f] is not a table)
//   float ArgFieldFloatOr(k, f, d)   LuaReference_GetFloatOrDefault 0xB66330 on arg_k[f]: lua_type number ?
//                               float(tonumber) : d
#pragma once
#include <cstdint>

namespace luabinding {
namespace cam {
constexpr u32 kNetStats = 0xF871B4;           // NetworkPacketStatistics*
constexpr u32 kNetLogName = 0x7649AC;         // its CSV log file NativeString
// engine functions (convention = ENG of test/lb_t4_cam.py)
constexpr u32 F_RefreshWorldMatrix = 0xB6DB70;  // Transform_RefreshWorldMatrix (thiscall, void, ret 0)
constexpr u32 F_PerfRegistry = 0x8D1B80;        // PerfTimingRegistry_GetSingleton () -> registry*
constexpr u32 F_PerfCount = 0x5070C0;           // name -> int map operator[](ecx = reg+10h, NativeString*) ret 4 -> int*
constexpr u32 F_PerfStart = 0x8CFB20;           // name -> T* map operator[](ecx = reg+4, NativeString*) ret 4 -> T**
constexpr u32 F_GlobalConfig = 0x432650;        // GlobalConfig_GetSingleton () -> config*
constexpr u32 F_BeginSoundFade = 0x5B9760;      // VoiceManager_BeginSoundFade(vm, float target, float rate, NativeString*) ret 0Ch
constexpr u32 F_EnsureLighting = 0x4C9EC0;      // Scene_EnsureDefaultLighting(ecx = game) ret 0
constexpr u32 V_LookAtPos = 0x118;              // GameCamera [vt+118h](float3 by value, f, f, f, f) ret 1Ch
constexpr u32 V_LookAtEntity = 0x11C;           // GameCamera [vt+11Ch](Entity*, f, f, f, f) ret 14h
constexpr double kPi = 3.1415927410125732;      // [CE3D28]
constexpr double kDeg = 180.0;                  // [CE3D20]
constexpr double k255 = 255.0;                  // [CE4B48]
constexpr double k60 = 60.0;                    // [CE3D68]
constexpr double kMinFade = 0.009999999776482582;   // [D7A358] (double of 0.01f)
constexpr u32 kMinFadeF = 0x3C23D70Au;          // [D7A238] 0.01f
constexpr u32 kOneF = 0x3F800000u;              // [D7A24C] 1.0f
using spawn::F;
using spawn::X87;

// cvttss2si: truncation; NaN / out of range -> 80000000h
inline i32 Cvtt(float f) {
    if (!(f >= -2147483648.0f && f < 2147483648.0f)) return INT32_MIN;
    return static_cast<i32>(f);
}

// 0x443A30 TimeOfDay_SplitClock(ecx = clock, &h, &m, &s, 0) ret 10h, float clock at +4 (hours):
//   h = cvtt(t); f = float((t - h) * 60) [fisub, fmul qword 60]; m = cvtt(f); s = cvtt(float((f - m) * 60))
inline void SplitClock(const X87& x, float t, i32& hh, i32& mm, i32& ss) {
    hh = Cvtt(t);
    const float f = F(x.mul(x.sub(t, static_cast<double>(hh)), k60));
    mm = Cvtt(f);
    ss = Cvtt(F(x.mul(x.sub(f, static_cast<double>(mm)), k60)));
}

// 0xB63D50 Matrix_BuildOrthogonalScaledAffineInverse(ecx = out float[16], edx = src float[16]):
//   L_r = float(float(float(a*a) + float(b*b)) [sum not stored] + float(c*c)) of row r (r < 3);
//   out[c*4+r] = float(src[r*4+c] / L_r); out[12+k] = float(((-out[k]) * s12 - s13 * out[4+k]) - s14 * out[8+k]);
//   out[3] = out[7] = out[11] = 0, out[15] = 1.0f
template <class H> void InverseAffine(H& h, const X87& x, u32 out, u32 src) {
    float s[15] = {};
    for (int i : {0, 1, 2, 4, 5, 6, 8, 9, 10}) s[i] = h.F32(src + 4 * i);
    float o[16];
    for (int r = 0; r < 3; ++r) {
        const float a = s[4 * r], b = s[4 * r + 1], c = s[4 * r + 2];
        const float L = F(x.add(x.add(F(x.mul(a, a)), F(x.mul(b, b))), F(x.mul(c, c))));
        for (int k = 0; k < 3; ++k) o[4 * k + r] = F(x.div(s[4 * r + k], L));
    }
    for (int i : {12, 13, 14}) s[i] = h.F32(src + 4 * i);
    for (int k = 0; k < 3; ++k)
        o[12 + k] = F(x.sub(x.sub(x.mul(-static_cast<double>(o[k]), s[12]), x.mul(s[13], o[4 + k])),
                            x.mul(s[14], o[8 + k])));
    o[3] = o[7] = o[11] = 0.0f;
    o[15] = FloatBits(kOneF);
    for (int i = 0; i < 16; ++i) h.WF(out + 4 * i, o[i]);
}

// 0x4142E0 Vector3f_TransformAffinePoint(ecx = v, out, M) ret 8:
//   out[k] = float(((M[k]*v0 + M[4+k]*v1) + M[8+k]*v2) + M[12+k])  (x87 stack, no store in between)
template <class H> void TransformPoint(H& h, const X87& x, const float v[3], u32 m, float out[3]) {
    for (int k = 0; k < 3; ++k) {
        const double s = x.add(x.add(x.mul(h.F32(m + 4 * k), v[0]), x.mul(h.F32(m + 0x10 + 4 * k), v[1])),
                               x.mul(h.F32(m + 0x20 + 4 * k), v[2]));
        out[k] = F(x.add(s, h.F32(m + 0x30 + 4 * k)));
    }
}

// 0x467050 Matrix_SetRotationFromEuler(ecx = M, a, b, c) ret 0Ch: sa = float(fsin a), ca, sb, cb, sc, cc likewise;
//   M[9] = -0.0f - sa (subss: NaN -> the NaN, sign kept); M[0] = cc*cb + sb*(sc*sa); M[1] = sc*ca;
//   M[2] = (sc*sa)*cb - cc*sb; T = cc*sa (fst qword); M[4] = T*sb - sc*cb; M[5] = cc*ca; M[6] = sc*sb + cb*T;
//   M[8] = sb*ca; M[10] = cb*ca (x87, one fstp dword each). M[3], M[7], M[11..15] untouched.
template <class H> void SetRotationFromEuler(H& h, const X87& x, u32 m, float a, float b, float c) {
    const float sa = spawn::X87TrigF(a, false), ca = spawn::X87TrigF(a, true);
    const float sb = spawn::X87TrigF(b, false), cb = spawn::X87TrigF(b, true);
    const float sc = spawn::X87TrigF(c, false), cc = spawn::X87TrigF(c, true);
    const double sasc = x.mul(sc, sa);
    h.WF(m + 0x24, sa != sa ? sa : -sa);
    h.WF(m + 0x00, F(x.add(x.mul(cc, cb), x.mul(sb, sasc))));
    h.WF(m + 0x04, F(x.mul(sc, ca)));
    h.WF(m + 0x08, F(x.sub(x.mul(sasc, cb), x.mul(cc, sb))));
    const double T = x.mul(cc, sa);
    h.WF(m + 0x10, F(x.sub(x.mul(T, sb), x.mul(sc, cb))));
    h.WF(m + 0x14, F(x.mul(cc, ca)));
    h.WF(m + 0x18, F(x.add(x.mul(sc, sb), x.mul(cb, T))));
    h.WF(m + 0x20, F(x.mul(sb, ca)));
    h.WF(m + 0x28, F(x.mul(cb, ca)));
}
}  // namespace cam

// 0x8B7D30 GetCameraPosRot(): c = [g+19FCh]; if !(byte [c+5Ch] & 2): Transform_RefreshWorldMatrix(c);
//   pos = floats c+120h..128h (movss); rot = Matrix_ExtractNormalizedBasisAngles 0x42D2E0(&M c+F0h) (radians);
//   t = {}; t.pos = {x,y,z = pos}; t.rot = {x,y,z = rot}
template <class H> int GetCameraPosRot(H& h) {
    const u32 c = h.U32(h.U32(kGame) + 0x19FC);
    if ((h.U8(c + 0x5C) & 2) == 0) h.E(cam::F_RefreshWorldMatrix, c);
    const float pos[3] = {h.F32(c + 0x120), h.F32(c + 0x124), h.F32(c + 0x128)};
    float rot[3];
    h.MatrixToEuler(c + 0xF0, rot);
    h.NewTable();
    h.SetSubVec("pos", pos);
    h.SetSubVec("rot", rot);
    return h.Results();
}

// 0x8BF460 GetCameraRelPosL(unit): e = unit.Ptr; t = {}; c = [g+19FCh] (refresh as above); p = c+120h..128h;
//   if byte [e+10Ch] == 0: EntityPose_RefreshWorld(e); InverseAffine(e+110h <- e+CCh); byte [e+10Ch] = 1;
//   t.x,y,z = TransformAffinePoint(p, e+110h)  (camera position in the entity's local frame)
// EXE CRASH: Ptr 0 -> `cmp byte [edi+10Ch], 0` 0x8BF5A4 (after the table is created).
template <class H> int GetCameraRelPosL(H& h) {
    const cam::X87 x{h.Pc53()};
    const u32 e = h.ArgPtr(0);
    h.NewTable();
    const u32 c = h.U32(h.U32(kGame) + 0x19FC);
    if ((h.U8(c + 0x5C) & 2) == 0) h.E(cam::F_RefreshWorldMatrix, c);
    const uint8_t dirty = h.U8(e + 0x10C);
    const float p[3] = {h.F32(c + 0x120), h.F32(c + 0x124), h.F32(c + 0x128)};
    if (dirty == 0) {
        h.CallVoid(F_RefreshWorld, e);
        cam::InverseAffine(h, x, e + 0x110, e + 0xCC);
        h.W8(e + 0x10C, 1);
    }
    float out[3];
    cam::TransformPoint(h, x, p, e + 0x110, out);
    h.SetVec(out);
    return h.Results();
}

// 0x892660 FreeCameraGetPos(): fc = [[[E198C4]+90h]+24h]; if fc: reads fc+A4h..ACh, MatrixToEuler(fc+74h);
//   sprintf(local buffer, "pos:(%d %d %d), horiz_angle:%d, vert_angle:%d", ...) and NOTHING is pushed or stored
//   (the text is dropped: 0 results). The port keeps the reads + the engine call, not the dead formatting.
template <class H> int FreeCameraGetPos(H& h) {
    const u32 fc = h.U32(h.U32(h.U32(kGui) + 0x90) + 0x24);
    if (fc) {
        (void)h.F32(fc + 0xA4);
        (void)h.F32(fc + 0xA8);
        (void)h.F32(fc + 0xAC);
        float r[3];
        h.MatrixToEuler(fc + 0x74, r);
    }
    return h.Results();
}

// 0x8923B0 FreeCameraSetPos(x, y, z, yaw, pitch): floats of the 5 numbers (GetNumber), degrees -> float(f * pi / 180);
//   c = [[E198C4]+90h]; fc = [c+24h]; if fc: fc+A4h..ACh = x, y, z; SetRotationFromEuler([c+24h]+74h, pitch, yaw, 0)
template <class H> int FreeCameraSetPos(H& h) {
    const cam::X87 x{h.Pc53()};
    const float px = static_cast<float>(h.ArgNum(0));
    const float py = static_cast<float>(h.ArgNum(1));
    const float pz = static_cast<float>(h.ArgNum(2));
    const float yaw = cam::F(x.div(x.mul(static_cast<float>(h.ArgNum(3)), cam::kPi), cam::kDeg));
    const float pitch = cam::F(x.div(x.mul(static_cast<float>(h.ArgNum(4)), cam::kPi), cam::kDeg));
    const u32 c = h.U32(h.U32(kGui) + 0x90);
    const u32 fc = h.U32(c + 0x24);
    if (fc) {
        h.WF(fc + 0xA4, px);
        h.WF(fc + 0xA8, py);
        h.WF(fc + 0xAC, pz);
        cam::SetRotationFromEuler(h, x, h.U32(c + 0x24) + 0x74, pitch, yaw, 0.0f);
    }
    return h.Results();
}

// 0x891FB0 GameCameraLookAtTarget(target [, a2 [, a3 [, a4 [, a5]]]]): defaults a2 = 2.0, a3 = 99999.0, a4 = a5 = 0;
//   target entity (IsEntityHandle 0x8889C0) -> e = Ptr; else target {x,y,z} (IsVector3Table) -> v = ReadVector3;
//   c = [g+1ED4h]; if g && c: entity ? [vt+11Ch](c, e, a2..a5) : [vt+118h](c, v by value, a2..a5)
// EXE BUG kept: target neither an entity nor an exact {x,y,z} table (nil, dead unit, {X=..}) -> v is 3 floats of the
// exe's stack that were never written (H::StaleVec: DLL / native 0,0,0 + log).
template <class H> int GameCameraLookAtTarget(H& h) {
    float a2 = 2.0f, a3 = 99999.0f, a4 = 0.0f, a5 = 0.0f;
    bool ent = false;
    u32 e = 0;
    float v[3] = {0.0f, 0.0f, 0.0f};
    if (h.ArgIsEntity(0)) {
        ent = true;
        e = h.ArgPtr(0);
    } else if (h.ArgIsVec3(0)) {
        h.ArgVec(0, v);
    } else {
        h.StaleVec(v);
    }
    if (h.ArgCount() > 1) a2 = static_cast<float>(h.ArgNum(1));
    if (h.ArgCount() > 2) a3 = static_cast<float>(h.ArgNum(2));
    if (h.ArgCount() > 3) a4 = static_cast<float>(h.ArgNum(3));
    if (h.ArgCount() > 4) a5 = static_cast<float>(h.ArgNum(4));
    const u32 g = h.U32(kGame);
    if (g) {
        const u32 c = h.U32(g + 0x1ED4);
        if (c) {
            if (ent)
                h.V(c, cam::V_LookAtEntity, {e, BitsOf(a2), BitsOf(a3), BitsOf(a4), BitsOf(a5)});
            else
                h.V(c, cam::V_LookAtPos,
                    {BitsOf(v[0]), BitsOf(v[1]), BitsOf(v[2]), BitsOf(a2), BitsOf(a3), BitsOf(a4), BitsOf(a5)});
        }
    }
    return h.Results();
}

// 0x8B1EC0 GetDayTime(): SplitClock([g+21C4h], &h, &m, &s, 0); t = {}; t.hours = h; t.minutes = m; t.seconds = s
template <class H> int GetDayTime(H& h) {
    const cam::X87 x{h.Pc53()};
    const u32 c = h.U32(h.U32(kGame) + 0x21C4);
    i32 hh, mm, ss;
    cam::SplitClock(x, h.F32(c + 4), hh, mm, ss);
    h.NewTable();
    h.SetFieldInt("hours", hh);
    h.SetFieldInt("minutes", mm);
    h.SetFieldInt("seconds", ss);
    return h.Results();
}

// 0x8C44B0 SetLight(t): L = [g+5FCh]; L+F48h..F50h = float(t.Ambient[1..3] / 255), L+F54h = 1.0f;
//   (GetNumber rounds to float before the fdiv qword 255)
//   L+FC8h..FD0h = float(t.Diffuse[1..3] / 255), L+FD4h = 1.0f; L+1004h = float(GetFloatOrDefault(t.HorizontalAngle,
//   0) * pi / 180); L+1008h = same of t.VerticalAngle; Scene_EnsureDefaultLighting(g). ([g+5FCh] re-read each store)
template <class H> int SetLight(H& h) {
    const cam::X87 x{h.Pc53()};
    for (int i = 1; i <= 3; ++i) {
        const float f = cam::F(x.div(static_cast<float>(h.ArgFieldIdxNum(0, "Ambient", i)), cam::k255));
        h.WF(h.U32(h.U32(kGame) + 0x5FC) + 0xF48 + 4 * (i - 1), f);
    }
    h.W32(h.U32(h.U32(kGame) + 0x5FC) + 0xF54, cam::kOneF);
    for (int i = 1; i <= 3; ++i) {
        const float f = cam::F(x.div(static_cast<float>(h.ArgFieldIdxNum(0, "Diffuse", i)), cam::k255));
        h.WF(h.U32(h.U32(kGame) + 0x5FC) + 0xFC8 + 4 * (i - 1), f);
    }
    h.W32(h.U32(h.U32(kGame) + 0x5FC) + 0xFD4, cam::kOneF);
    const float ha = h.ArgFieldFloatOr(0, "HorizontalAngle", 0.0f);
    h.WF(h.U32(h.U32(kGame) + 0x5FC) + 0x1004, cam::F(x.div(x.mul(ha, cam::kPi), cam::kDeg)));
    const float va = h.ArgFieldFloatOr(0, "VerticalAngle", 0.0f);
    h.WF(h.U32(h.U32(kGame) + 0x5FC) + 0x1008, cam::F(x.div(x.mul(va, cam::kPi), cam::kDeg)));
    h.E(cam::F_EnsureLighting, h.U32(kGame));
    return h.Results();
}

// 0x8D16B0 SoundFade(target [, name [, time]]): vm = [[E198C4]+A4h]; d = float(float([vm+D4h]) - float(target));
//   time = top >= 3 ? float(arg3) : float [GlobalConfig()+E0h]; name = NativeString(top >= 2 ? tostring(arg2) : "")
//   (NULL -> ""); if 0.01 > time: time = 0.01f; rate = |float(d / time)| (and 7FFFFFFFh);
//   VoiceManager_BeginSoundFade(vm, target, rate, &name)
template <class H> int SoundFade(H& h) {
    const cam::X87 x{h.Pc53()};
    const float target = static_cast<float>(h.ArgNum(0));
    const u32 vm = h.U32(h.U32(kGui) + 0xA4);
    const float d = cam::F(x.sub(h.F32(vm + 0xD4), target));
    float t = h.F32(h.E(cam::F_GlobalConfig, 0) + 0xE0);
    u32 name = 0;
    if (h.ArgCount() >= 2) name = h.ArgStr(1);
    if (h.ArgCount() >= 3) t = static_cast<float>(h.ArgNum(2));
    if (cam::kMinFade > static_cast<double>(t)) t = FloatBits(cam::kMinFadeF);
    const u32 rate = BitsOf(cam::F(x.div(d, t))) & 0x7FFFFFFFu;
    h.E(cam::F_BeginSoundFade, vm, {BitsOf(target), rate, name});
    return h.Results();
}

// 0x88D6E0 NetworkLog([file]): if top == 1: NativeString at [F871B4]+7649AC = tostring(arg1) (NULL crashes in
//   0x41E870 strlen); pushboolean(NetworkPacketStatistics_StartCsvLog([F871B4]))
template <class H> int NetworkLog(H& h) {
    if (h.ArgCount() == 1) {
        const u32 s = h.ArgStr(0);
        h.StrOrCrash(s);
        h.NStrAssign(h.U32(cam::kNetStats) + cam::kNetLogName, s);
    }
    h.PushBool(Lo(h.NetStartCsvLog(h.U32(cam::kNetStats))));
    return h.Results();
}

// 0x8D1DD0 PerfTimingEnd(name): s = NativeString(tostring(arg1)) (NULL crashes); n = &registry.count[s] (0x5070C0);
//   if --*n == 0: p = &registry.start[s] (0x8CFB20, registry fetched again); if *p: free(*p), *p = 0
template <class H> int PerfTimingEnd(H& h) {
    const u32 s = h.ArgStr(0);
    h.StrOrCrash(s);
    const u32 n = h.E(cam::F_PerfCount, h.E(cam::F_PerfRegistry, 0) + 0x10, {s});
    const u32 v = h.U32(n) - 1u;
    h.W32(n, v);
    if (v == 0) {
        const u32 p = h.E(cam::F_PerfStart, h.E(cam::F_PerfRegistry, 0) + 4, {s});
        const u32 q = h.U32(p);
        if (q) {
            h.Free(q);
            h.W32(p, 0);
        }
    }
    return h.Results();
}
}  // namespace luabinding

#define LB_T4_LIST_CAM(X)                                                                                             \
    X(GetCameraPosRot, 0x8B7D30) X(GetCameraRelPosL, 0x8BF460) X(FreeCameraGetPos, 0x892660)                          \
    X(FreeCameraSetPos, 0x8923B0) X(GameCameraLookAtTarget, 0x891FB0) X(GetDayTime, 0x8B1EC0) X(SetLight, 0x8C44B0)   \
    X(SoundFade, 0x8D16B0) X(NetworkLog, 0x88D6E0) X(PerfTimingEnd, 0x8D1DD0)
