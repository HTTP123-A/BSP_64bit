// draw_calls.cpp - the functions of the exe's D3D9Renderer that run for every draw, written straight to our recorder (d3d9/direct.h): no COM call, no second look at the object tables.
// Same effects in guest memory as the exe: its state cache, counters and reference counts (the rest of the renderer reads them). Switch: draw_calls=0/1 in clean/replace.ini.
// Renderer object: +40 known[state] +114 value[state]; +504 texture of sampler i (172 bytes each); +11CC / +11DC sampler states (72 bytes each); +176C / +1770 pixel / vertex shader; +1774 streams {stream, stride, offset, frequency}
//   +17B4 layout +17B8 index stream +17BC base vertex; +1A10 device; +1BA0.. counters; +1D8A, +1D90 no drawing now.
#include "clean.h"
#include "../d3d9/direct.h"
using namespace x32; using gfx::device_at; using gfx::arg;
static const u32 SYNC = 0x0108D6DC;                                // the exe's switch "more than one thread uses the renderer"
namespace {
struct Guard {                                                     // the exe's own lock around each of these functions, taken only when its switch is on
    Cpu& c; u32 self; bool in; u32 token = 0;
    Guard(Cpu& c_, u32 s) : c(c_), self(s), in(m8(SYNC) != 0) { if (in) token = gcall(c, 0x00B33AD0, {}, self); }
    ~Guard() { if (in) c.eax = gcall(c, 0x00B33B00, {token}, self); }   // the exe returns with what the unlock left in eax
};
u32 method(Cpu& c, u32 obj, u32 slot) { return gcall(c, m32(m32(obj) + slot), {}, obj); }
void retain(Cpu& c, u32 slot, u32 obj) {                           // counted reference in guest memory; the last release calls the destructor (vtable slot 0)
    const u32 old = m32(slot); if (old == obj) return; m32(slot) = obj; if (obj) _InterlockedIncrement(gp<volatile WinLong>(obj + 4)); if (old && !_InterlockedDecrement(gp<volatile WinLong>(old + 4))) method(c, old, 0);
}
u32 buffer_of(Cpu& c, u32 stream, u32 slot, u32 plain, u32 at) {   // the Direct3D buffer behind a stream; the usual implementation only asks its physical buffer
    return m32(m32(stream) + slot) == plain ? method(c, m32(stream + at), 0x1C) : method(c, stream, slot);
}
u32 vertex_buffer(Cpu& c, u32 s) { return buffer_of(c, s, 0x2C, 0x00B48CF0, 0x58); }
u32 index_buffer(Cpu& c, u32 s) { return buffer_of(c, s, 0x28, 0x00B48DC0, 8); }
u32 sampler(u32 i) { return i >= 16 ? i + 0xF1 : i; }               // 16.. = vertex shader samplers (257..)
template <class T> T* host(u32 g) { return arg<T*>(g); }
void constants(Cpu& c, HRESULT (*set)(gfx::Dev*, u32, const void*, u32), u32 calls, u32 bytes) {
    const u32 self = c.ecx, first = A(0), data = A(1), n = A(2); c.esp += 16; if (!n) return; Guard g(c, self); { gfx::Lock l; set(device_at(m32(self + 0x1A10)), first, gp(data), n); } m32(self + calls) += 1; m32(self + bytes) += n * 16;
}
bool silent(u32 self) { return m32(self + 0x1D90) || m8(self + 0x1D8A); }
}
REPLACE(0x00B21820, draw_calls, SetVertexShaderConstants) { constants(c, gfx::vsc, 0x1BD8, 0x1BE0); }
REPLACE(0x00B218C0, draw_calls, SetPixelShaderConstants) { constants(c, gfx::psc, 0x1BDC, 0x1BE4); }
REPLACE(0x00B24460, draw_calls, SetRenderState) {
    const u32 self = c.ecx, s = A(0), v = A(1); c.esp += 12; Guard g(c, self); u8& known = m8(self + 0x40 + s); u32& old = m32(self + 0x114 + 4 * s); if (known && old == v) return; known = 1; old = v;
    { gfx::Lock l; gfx::set_rs(device_at(m32(self + 0x1A10)), s, v); } m32(self + 0x1BA0) += 1;
}
REPLACE(0x00B24610, draw_calls, SetSamplerState) {
    const u32 self = c.ecx, i = A(0), t = A(1), v = A(2), e = self + i * 0x48; c.esp += 16; Guard g(c, self); u8& known = m8(e + 0x11CC + t); u32& old = m32(e + 0x11DC + 4 * t); if (known && old == v) return; known = 1; old = v;
    { gfx::Lock l; gfx::set_ss(device_at(m32(self + 0x1A10)), sampler(i), t, v); } m32(self + 0x1BA4) += 1;
}
REPLACE(0x00B24710, draw_calls, BindTexture) {                    // eax as the exe: the slot address when nothing changes, else the HRESULT of SetTexture
    const u32 self = c.ecx, i = A(0), t = A(1), slot = self + 0x504 + i * 0xAC; c.esp += 12; Guard g(c, self); if (m32(slot) == t) { c.eax = slot; return; } retain(c, slot, t); const u32 native = t ? method(c, t, 0x1C) : 0;
    { gfx::Lock l; c.eax = (u32)gfx::set_tex(device_at(m32(self + 0x1A10)), sampler(i), host<gfx::Obj>(native)); } m32(self + 0x1BC4) += 1;
}
REPLACE(0x00B23F20, draw_calls, BindVertexLayout) {
    const u32 self = c.ecx, d = A(0); c.esp += 8; if (m32(self + 0x17B4) == d) return; Guard g(c, self); retain(c, self + 0x17B4, d);
    if (d) { const u32 native = method(c, d, 8); gfx::Lock l; gfx::set_decl(device_at(m32(self + 0x1A10)), host<gfx::Decl>(native)); } m32(self + 0x1BAC) += 1;
}
REPLACE(0x00B24840, draw_calls, BindVertexStream) {               // the exe asks the new stream twice when it changed: once to compare, again after the retain
    const u32 self = c.ecx, i = A(0), s = A(1), e = self + 0x1774 + 16 * i; c.esp += 12; Guard g(c, self); const u32 old = m32(e); if (old == s) { c.eax = e; return; }
    if (old && s) {
        const u32 before = vertex_buffer(c, old), vb = vertex_buffer(c, s), stride = m32(method(c, s, 0x24) + 0xCC), offset = method(c, s, 0x28);
        if (before == vb && m32(e + 4) == stride && m32(e + 8) == offset) { retain(c, e, s); c.eax = e; return; }    // another view of the same bytes: nothing for Direct3D
    }
    retain(c, e, s); u32 vb = 0, stride = 0, offset = 0; if (s) { vb = vertex_buffer(c, s); stride = m32(method(c, s, 0x24) + 0xCC); offset = method(c, s, 0x28); }
    m32(e + 8) = offset; m32(e + 4) = stride; { gfx::Lock l; c.eax = (u32)gfx::stream(device_at(m32(self + 0x1A10)), i, host<gfx::Buf>(vb), offset, stride); } m32(self + 0x1BB4) += 1;
}
REPLACE(0x00B24B00, draw_calls, BindIndexStream) {                // eax as the exe: the base vertex when the stream is the same, else the HRESULT of SetIndices
    const u32 self = c.ecx, s = A(0), base = A(1); c.esp += 12; Guard g(c, self); const bool same = m32(self + 0x17B8) == s; m32(self + 0x17BC) = base; if (same) { c.eax = base; return; } retain(c, self + 0x17B8, s); const u32 ib = s ? index_buffer(c, s) : 0;
    { gfx::Lock l; c.eax = (u32)gfx::indices(device_at(m32(self + 0x1A10)), host<gfx::Buf>(ib)); } m32(self + 0x1BB8) += 1;
}
REPLACE(0x00B21B40, draw_calls, DrawPrimitive) {
    const u32 self = c.ecx, type = A(0), start = A(1), n = A(2); c.esp += 16; if (silent(self) || !n) return; Guard g(c, self); gfx::Lock l; gfx::draw(device_at(m32(self + 0x1A10)), type, start, n);
}
REPLACE(0x00B24010, draw_calls, DrawIndexedPrimitive) {            // a stream shorter than the draw needs is refused when its usage says static (40000001)
    const u32 self = c.ecx, type = A(0), mi = A(1), nv = A(2), start = A(3), n = A(4); c.esp += 24; if (silent(self)) return; Guard g(c, self); if (!nv || !n) return;
    if (const u32 s = m32(self + 0x1774); s && nv > method(c, s, 0x20) && m32(m32(self + 0x1774) + 0x54) == 0x40000001) return; gfx::Lock l; gfx::draw_idx(device_at(m32(self + 0x1A10)), type, (s32)m32(self + 0x17BC), mi, nv, start, n);
}
// K3 direct targets (17/12 lane A): the generated callers of these addresses call the row that wins at run time (this file, rt objects), not last46
// (the register test links only clean/obj, so it chose wrap/last46; the B10.51 gate logged K3_BYPASS for all four).
extern "C" const x32::Fn k3a_00B21820 = r_draw_calls_SetVertexShaderConstants; extern "C" void k3_00B21820(x32::Cpu& c) { k3a_00B21820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B218C0 = r_draw_calls_SetPixelShaderConstants; extern "C" void k3_00B218C0(x32::Cpu& c) { k3a_00B218C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B24460 = r_draw_calls_SetRenderState; extern "C" void k3_00B24460(x32::Cpu& c) { k3a_00B24460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B24610 = r_draw_calls_SetSamplerState; extern "C" void k3_00B24610(x32::Cpu& c) { k3a_00B24610(c); }   // K3 direct target
