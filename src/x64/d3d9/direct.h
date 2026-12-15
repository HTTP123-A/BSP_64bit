// direct.h - device calls for C++ that replaces renderer functions of the exe: no vtable, no stack words. Call them with gfx::Lock held. They return D3D_OK or an error like the COM methods (device.cpp).
#pragma once
#include "facade.h"
namespace x32::gfx {
inline Dev* device_at(u32 g) { return static_cast<Dev*>(object(g, 1u << K_DEV)); }
HRESULT set_rs(Dev* d, u32 state, u32 value); HRESULT set_ss(Dev* d, u32 sampler, u32 type, u32 value); HRESULT set_tex(Dev* d, u32 sampler, Obj* texture);
HRESULT set_decl(Dev* d, Decl* x); HRESULT set_vs(Dev* d, Shader* s); HRESULT set_ps(Dev* d, Shader* s); HRESULT vsc(Dev* d, u32 first, const void* c, u32 count); HRESULT psc(Dev* d, u32 first, const void* c, u32 count);
HRESULT stream(Dev* d, u32 i, Buf* b, u32 offset, u32 stride); HRESULT freq(Dev* d, u32 i, u32 v); HRESULT clip(Dev* d, u32 i, const u32* plane); HRESULT indices(Dev* d, Buf* b);
HRESULT draw(Dev* d, u32 type, u32 start, u32 count); HRESULT draw_idx(Dev* d, u32 type, s32 base, u32 minIndex, u32 vertices, u32 start, u32 count);
}
