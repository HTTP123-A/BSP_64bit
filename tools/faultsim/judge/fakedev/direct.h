// direct.h of the JUDGE (fault sim 17.12, build_judge.sh copies it to <build>/d3d9/direct.h): the names of d3d9/direct.h without the facade.
// The bodies live in the judge (ora_fs fakedev.cpp): each one makes the guest COM call the exe makes, so the judge compares the two.
#pragma once
#include <cstdint>
#include <type_traits>
#ifndef HRESULT
typedef int32_t HRESULT;
#endif
#ifndef A
#define A(i) (x32::m32(c.esp + 4u + 4u * (i)))   // guest.h has it; the judge's pre_gcc / std_first.h take it away again
#endif
#ifndef REPLACE   // = clean.h (pre_x64.h undefines it for the own/ files)
#define REPLACE(va, module, name) static void r_##module##_##name(x32::Cpu& c); static x32::Rep q_##module##_##name(va, #module, #name, r_##module##_##name); static const bool o_##module##_##name = x32::rep_own(&q_##module##_##name); static void r_##module##_##name(x32::Cpu& c)
#endif
namespace x32::gfx {
struct Obj; struct Dev; struct Decl; struct Shader; struct Buf; struct Tex; struct Surf;
struct Lock { Lock(); ~Lock(); };
Obj* object(u32 g, u32 kinds);
inline Dev* device_at(u32 g) { return reinterpret_cast<Dev*>(object(g, 2)); }
template <class T> inline T arg(u32 w) { if constexpr (std::is_pointer_v<T>) return reinterpret_cast<T>((uintptr_t)w); else return (T)w; }
HRESULT set_rs(Dev* d, u32 state, u32 value); HRESULT set_ss(Dev* d, u32 sampler, u32 type, u32 value); HRESULT set_tex(Dev* d, u32 sampler, Obj* texture);
HRESULT set_decl(Dev* d, Decl* x); HRESULT set_vs(Dev* d, Shader* s); HRESULT set_ps(Dev* d, Shader* s); HRESULT vsc(Dev* d, u32 first, const void* c, u32 count); HRESULT psc(Dev* d, u32 first, const void* c, u32 count);
HRESULT stream(Dev* d, u32 i, Buf* b, u32 offset, u32 stride); HRESULT freq(Dev* d, u32 i, u32 v); HRESULT clip(Dev* d, u32 i, const u32* plane); HRESULT indices(Dev* d, Buf* b);
HRESULT draw(Dev* d, u32 type, u32 start, u32 count); HRESULT draw_idx(Dev* d, u32 type, s32 base, u32 minIndex, u32 vertices, u32 start, u32 count);
}
