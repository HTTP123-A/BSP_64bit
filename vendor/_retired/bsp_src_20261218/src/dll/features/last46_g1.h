// last46 g1: scene node / math / material leaves as plain C++ (claude2 last46_1312, 13/12/2026). CHUA THU trong game.
// Bodies follow the vanilla code instruction by instruction (addresses in the comments). Rows: last46_g1_rows.inc.
#pragma once
#include <cmath>
#include <cstring>

namespace l46 {
template <class R, class... T> __forceinline R VCallE(u32 self, u32 edx, u32 off, T... a) {   // as VCall, with the EDX the exe passes
    return reinterpret_cast<R(__fastcall*)(u32, u32, T...)>(static_cast<uintptr_t>(M<u32>(M<u32>(self) + off)))(self, edx, a...);
}
}  // namespace l46

extern "C" {
using l46::u8; using l46::u32; using l46::M; using l46::A;

// 401170 stdcall float AbsFloat(float) ret 4: fld / fabs / fstp float / fld. Result in st0.
float __stdcall l46_401170(float x) { return std::fabs(x); }

// 414DB0 thiscall EntityPose_RefreshWorld() ret 0: world = local (74h) x parent world (CCh), parents first (recursive), flag C8h.
// EAX: clean pose -> EAX as it came in (the exe does not touch it); else what 4134F0 returns (this + CCh). ret_bad.inc lists readers.
// The clean test is in the entry (2 instructions, keeps EAX for free); the C++ body is the dirty path only.
__declspec(safebuffers) u32 __fastcall l46_414db0_dirty(u32 self) {   // no /GS cookie: the exe has none
    float tmp[16];                                              // the exe's local is not aligned either
    u32 src = self + 0x74;
    if (const u32 p = M<u32>(self + 0x3C)) {                    // 414DBF
        if (!M<u8>(p + 0xC8)) l46_414db0_dirty(p);              // 414DC6: parent first (direct, same chain; its clean test inlined)
        src = l46::ExeThis<u32>(int(::game::exe::fn::ship::multiplied), self + 0x74, A(tmp), M<u32>(self + 0x3C) + 0xCC);   // 414DCB re-reads the parent
    }
    const u32 r = l46::ExeThis<u32>(int(::game::exe::fn::other::BSP_Matrix_Copy4x4X87), self + 0xCC, src);  // Matrix_Copy4x4X87(src) -> this
    M<u8>(self + 0xC8) = 1;
    M<u8>(self + 0x10C) = 0;
    return r;
}
__declspec(naked) void l46_414db0_entry() {
    __asm {
        cmp byte ptr [ecx + 0xC8], 0
        jne clean
        jmp l46_414db0_dirty
    clean:
        ret
    }
}

// B6DA70 thiscall SceneNode_SetVisibilityFactor(float f, bool all) ret 8: own factor (ACh), then every child (34h first, 3Ch next) if `all`.
// The exe never writes EAX (ret_bad.inc: callers read it): the entry keeps EAX. EDX: no caller keeps it (keepregs.inc).
void __fastcall l46_b6da70(u32 self, u32, u32 f, u32 all) {    // f as bits: movss copy
    M<u32>(self + 0xAC) = f;                                    // B6DA7D
    if (!static_cast<u8>(all)) return;                          // B6DA7B test bl, bl
    for (u32 c = M<u32>(self + 0x34); c; c = M<u32>(c + 0x3C))  // B6DA88 .. B6DAA5
        l46_b6da70(c, 0, f, all);                               // the exe passes f through fld / fstp (an SNaN becomes a QNaN there)
}
__declspec(naked) void l46_b6da70_entry() {
    __asm {
        push eax
        push dword ptr [esp + 12]    // all
        push dword ptr [esp + 12]    // f
        call l46_b6da70
        pop eax
        ret 8
    }
}

// B6DAE0 thiscall Transform_SetWorldPosition(const float* p) ret 4: copy xyz to 120h, then tail call vt+34h(this + F0h) with EDX = this + F0h
u32 __fastcall l46_b6dae0(u32 self, u32, u32 p) {
    M<float>(self + 0x120) = M<float>(p);                       // the exe copies through fld / fstp (an SNaN becomes a QNaN there)
    M<float>(self + 0x124) = M<float>(p + 4);
    M<float>(self + 0x128) = M<float>(p + 8);
    const u32 m = self + 0xF0;
    return l46::VCallE<u32>(self, m, 0x34, m);
}
// B6DBC0 / B6DBE0 thiscall: clear flag bits of 138h, then tail call group (A0h) vt+3Ch with EDX = that function
u32 __fastcall l46_b6dbc0(u32 self, u32) {
    M<u32>(self + 0x138) &= 0xFFFFFFC3u;
    const u32 g = M<u32>(self + 0xA0);
    if (!g) return 0;                                           // exe: EAX as it came in (no reader: not in ret_bad.inc)
    const u32 fn = M<u32>(M<u32>(g) + 0x3C);
    return reinterpret_cast<u32(__fastcall*)(u32, u32)>(static_cast<uintptr_t>(fn))(g, fn);
}
u32 __fastcall l46_b6dbe0(u32 self, u32) {
    M<u32>(self + 0x138) &= 0xFFFFFFCFu;
    const u32 g = M<u32>(self + 0xA0);
    if (!g) return 0;
    const u32 fn = M<u32>(M<u32>(g) + 0x3C);
    return reinterpret_cast<u32(__fastcall*)(u32, u32)>(static_cast<uintptr_t>(fn))(g, fn);
}
// getters (keepregs.inc: callers keep ECX / EDX across them; the compiled bodies touch EAX only - checked by the offline test)
u32 __fastcall l46_b6dc50(u32 self) { return self + 0x164; }            // Node_GetPointLights
u32 __fastcall l46_b17320(u32 self) { return M<u32>(self + 0x104); }    // Material_GetWord104
u32 __fastcall l46_b17390(u32 self) { return self + 0x80; }             // Material_GetParameterTable
u32 __fastcall l46_b200b0(u32 self) { return M<u32>(self + 0x1B48); }   // D3D9Renderer_GetSettingsShaderCeiling

// AF0990 GraphicsSingleton_00f8c278_Get(): the object once it exists; the first call (creation under the lifetime manager's lock) runs the exe code
u32 __cdecl l46_af0990() {
    if (const u32 g = M<u32>(int(::game::exe::var::data::data_F8C278))) return g;
    ++l46_fallback[l46::L46_AF0990];
    return l46::OldCdecl<u32>(l46::L46_AF0990);
}

// B73C60 thiscall Geometry_AppendDrawSection(section) ret 4: push section into the pointer vector at 54h (grow x2, at least 4, B72E10),
// then tail call [CE221C](section + 4) (import, one stdcall argument: reference count)
u32 __fastcall l46_b73c60(u32 self, u32, u32 sec) {
    const u32 v = self + 0x54;
    const int cap = M<int>(self + 0x5C);
    if (M<int>(self + 0x58) == cap) {
        int n = cap + cap;
        if (n <= 4) n = 4;                                      // B73C6E jg: signed
        l46::ExeThis<void>(int(::game::exe::fn::sectionArray::reserve), v, n);                     // MeshSectionPointers_Reserve
    }
    const u32 p = M<u32>(v) + M<u32>(v + 4) * 4;
    if (p) M<u32>(p) = sec;
    M<u32>(v + 4) += 1;
    return l46::ExeStd<u32>(M<u32>(int(::game::exe::var::imports::interlockedIncrement)), sec + 4);
}

// ---- mode 2 checks: run the exe code once, compare what the body would have done
bool l46_same_f(float x, float y) { return x == y || (x != x && y != y); }
void l46_check_414db0(l46::Frame& f) {
    const bool clean = M<u8>(f.ecx + 0xC8) != 0;
    const u32 r = l46::OldThis<u32>(l46::L46_414DB0, f.ecx, f.edx);
    if (!clean) f.eax = r;
    f.ok = M<u8>(f.ecx + 0xC8) == 1 && (clean || (r == f.ecx + 0xCC && M<u8>(f.ecx + 0x10C) == 0));
}
bool l46_walk_b6da70(u32 n, float v) {
    for (u32 c = M<u32>(n + 0x34); c; c = M<u32>(c + 0x3C))
        if (!l46_same_f(M<float>(c + 0xAC), v) || !l46_walk_b6da70(c, v)) return false;
    return true;
}
void l46_check_b6da70(l46::Frame& f) {
    float v; memcpy(&v, &f.a[0], 4);
    l46::OldThis<void>(l46::L46_B6DA70, f.ecx, f.edx, f.a[0], f.a[1]);
    f.ok = M<u32>(f.ecx + 0xAC) == f.a[0] && (!static_cast<u8>(f.a[1]) || l46_walk_b6da70(f.ecx, v));
}
void l46_check_b6dae0(l46::Frame& f) {
    const u32 p = f.a[0];
    const float x = M<float>(p), y = M<float>(p + 4), z = M<float>(p + 8);
    f.eax = l46::OldThis<u32>(l46::L46_B6DAE0, f.ecx, f.edx, p);
    f.ok = l46_same_f(M<float>(f.ecx + 0x120), x) && l46_same_f(M<float>(f.ecx + 0x124), y) && l46_same_f(M<float>(f.ecx + 0x128), z);
}
void l46_check_b6dbc0(l46::Frame& f) {
    const u32 g = M<u32>(f.ecx + 0xA0);
    (void)g;
    f.eax = l46::OldThis<u32>(l46::L46_B6DBC0, f.ecx, f.edx);
    f.ok = !(M<u32>(f.ecx + 0x138) & 0x3C);
}
void l46_check_b6dbe0(l46::Frame& f) {
    const u32 g = M<u32>(f.ecx + 0xA0);
    (void)g;
    f.eax = l46::OldThis<u32>(l46::L46_B6DBE0, f.ecx, f.edx);
    f.ok = !(M<u32>(f.ecx + 0x138) & 0x30);
}
void l46_check_b73c60(l46::Frame& f) {
    const u32 n = M<u32>(f.ecx + 0x58);
    f.eax = l46::OldThis<u32>(l46::L46_B73C60, f.ecx, f.edx, f.a[0]);
    f.ok = M<u32>(f.ecx + 0x58) == n + 1 && (!M<u32>(f.ecx + 0x54) || M<u32>(M<u32>(f.ecx + 0x54) + 4 * n) == f.a[0]);
}
}  // extern "C"
