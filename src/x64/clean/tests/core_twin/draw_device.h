// draw_device.h - d3d9/direct.h for the twin test of draw_calls.cpp: a device "pointer" is the guest address, and every function makes the COM call the exe
// makes (cases_draw.cpp), so the calls of both sides can be compared
#pragma once
#include "../../../runtime/guest.h"
#include <type_traits>
#ifndef _HRESULT_DEFINED
#define _HRESULT_DEFINED
typedef x32::s32 HRESULT;
#endif
namespace x32::gfx {
struct Obj; struct Dev; struct Decl; struct Shader; struct Buf;
struct Lock { Lock(); ~Lock(); };
template <class T> T arg(u32 w) { static_assert(std::is_pointer_v<T>); return reinterpret_cast<T>(static_cast<uintptr_t>(w)); }
inline Dev* device_at(u32 g) { return arg<Dev*>(g); }
HRESULT set_rs(Dev*, u32 state, u32 value); HRESULT set_ss(Dev*, u32 sampler, u32 type, u32 value); HRESULT set_tex(Dev*, u32 sampler, Obj*); HRESULT set_decl(Dev*, Decl*);
HRESULT vsc(Dev*, u32 first, const void* c, u32 count); HRESULT psc(Dev*, u32 first, const void* c, u32 count); HRESULT stream(Dev*, u32 i, Buf*, u32 offset, u32 stride); HRESULT indices(Dev*, Buf*);
HRESULT draw(Dev*, u32 type, u32 start, u32 count); HRESULT draw_idx(Dev*, u32 type, s32 base, u32 minIndex, u32 vertices, u32 start, u32 count);
}
