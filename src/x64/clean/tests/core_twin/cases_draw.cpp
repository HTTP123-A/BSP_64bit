// cases_draw.cpp - draw_calls.cpp (the renderer's functions that run for every draw) against the frozen translation
// modules: draw_calls.cpp
// instead: ../d3d9/direct.h=tests/core_twin/draw_device.h
// lifted: B21820 B218C0 B21B40 B23F20 B24010 B24460 B24610 B24710 B24840 B24B00 B1F740 B23710 B48CF0 B48DC0
#include "../effects_twin/twin.h"
#include "draw_device.h"
using namespace twin;

constexpr u32 kSync = 0x108D6DC, kIncrement = 0xCE221C, kDecrement = 0xCE2220, kRenderer = 0x1DA0, kDevice = 0x1A10, kStreams = 0x1774;
constexpr Function kVertexConstants{0xB21820, "SetVertexShaderConstants", 3, Pops::All, Gives::Nothing}, kPixelConstants{0xB218C0, "SetPixelShaderConstants", 3, Pops::All, Gives::Nothing};
constexpr Function kState{0xB24460, "SetRenderState", 2, Pops::All, Gives::Nothing}, kSampler{0xB24610, "SetSamplerState", 3, Pops::All, Gives::Nothing};
constexpr Function kTexture{0xB24710, "BindTexture", 2, Pops::All, Gives::Eax}, kLayout{0xB23F20, "BindVertexLayout", 1, Pops::All, Gives::Nothing};
constexpr Function kStream{0xB24840, "BindVertexStream", 2, Pops::All, Gives::Eax};
constexpr Function kIndices{0xB24B00, "BindIndexStream", 2, Pops::All, Gives::Eax}, kDraw{0xB21B40, "DrawPrimitive", 3, Pops::All, Gives::Nothing};
constexpr Function kDrawIndexed{0xB24010, "DrawIndexedPrimitive", 5, Pops::All, Gives::Nothing};
// slots of IDirect3DDevice9 in bytes, as d3d9.h numbers them
enum Slot : u32 { kSetRenderState = 0xE4, kSetTexture = 0x104, kSetSamplerState = 0x114, kDrawPrimitive = 0x144, kDrawIndexedPrimitive = 0x148, kSetVertexDeclaration = 0x15C,
                  kSetVertexConstants = 0x178, kSetStreamSource = 0x190, kSetIndices = 0x1A0, kSetPixelConstants = 0x1B4, kSlots = 0x1DC };

// ---- the device: what x32::gfx does on our side is the call the exe makes itself. It must be made under the facade's lock
static int g_held = 0;
namespace x32 {
u32 gcall(Cpu& c, u32 va, std::initializer_list<u32> words, u32 ecx, u32 edx) {
    const Cpu old = c; u32 at = c.esp - 4 * static_cast<u32>(words.size()); c.esp = at - 4; m32(c.esp) = 0xC0DE;
    for (u32 w : words) { m32(at) = w; at += 4; }
    c.ecx = ecx; c.edx = edx; call(c, va);
    const u32 eax = c.eax, high = c.edx; c = old; c.edx = high; return eax;      // as runtime/rt.cpp: the caller's registers come back, eax too
}
namespace gfx {
Lock::Lock() { ++g_held; } Lock::~Lock() { --g_held; }
static u32 word(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
static HRESULT com(Dev* d, u32 slot, std::initializer_list<u32> words) {
    if (g_held != 1) { std::printf("FAIL our side calls the device (slot %X) without the lock\n", slot); std::exit(1); }
    u32 all[8] = {word(d)}; u32 n = 1; for (u32 w : words) all[n++] = w;
    Cpu& c = *cur(); const u32 target = m32(m32(word(d)) + slot);
    switch (n) {
        case 2: return static_cast<HRESULT>(gcall(c, target, {all[0], all[1]}));
        case 3: return static_cast<HRESULT>(gcall(c, target, {all[0], all[1], all[2]}));
        case 4: return static_cast<HRESULT>(gcall(c, target, {all[0], all[1], all[2], all[3]}));
        case 5: return static_cast<HRESULT>(gcall(c, target, {all[0], all[1], all[2], all[3], all[4]}));
        default: return static_cast<HRESULT>(gcall(c, target, {all[0], all[1], all[2], all[3], all[4], all[5], all[6]}));
    }
}
HRESULT set_rs(Dev* d, u32 s, u32 v) { return com(d, kSetRenderState, {s, v}); }
HRESULT set_ss(Dev* d, u32 i, u32 t, u32 v) { return com(d, kSetSamplerState, {i, t, v}); }
HRESULT set_tex(Dev* d, u32 i, Obj* t) { return com(d, kSetTexture, {i, word(t)}); }
HRESULT set_decl(Dev* d, Decl* x) { return com(d, kSetVertexDeclaration, {word(x)}); }
HRESULT vsc(Dev* d, u32 first, const void* data, u32 n) { return com(d, kSetVertexConstants, {first, word(data), n}); }
HRESULT psc(Dev* d, u32 first, const void* data, u32 n) { return com(d, kSetPixelConstants, {first, word(data), n}); }
HRESULT stream(Dev* d, u32 i, Buf* b, u32 offset, u32 stride) { return com(d, kSetStreamSource, {i, word(b), offset, stride}); }
HRESULT indices(Dev* d, Buf* b) { return com(d, kSetIndices, {word(b)}); }
HRESULT draw(Dev* d, u32 type, u32 start, u32 n) { return com(d, kDrawPrimitive, {type, start, n}); }
HRESULT draw_idx(Dev* d, u32 type, s32 base, u32 least, u32 vertices, u32 start, u32 n) { return com(d, kDrawIndexedPrimitive, {type, static_cast<u32>(base), least, vertices, start, n}); }
}  // namespace gfx
}  // namespace x32

// ---- the game's objects
static u32 g_self, g_witness;
static void witness() {                          // what the renderer looks like at this moment (its caches may only change where the exe changes them)
    u32 sum = m32(g_witness); for (u32 i = 0; i < kRenderer; i += 4) sum = (sum ^ m32(g_self + i)) * 0x01000193u; m32(g_witness) = sum;
}
static u32 deviceCall(const char* name, const char* words, int stack) {
    return madeUp({name, words, stack, Gives::Eax, [](Cpu&, Answer& r) { witness(); r.eax = m32(g_witness) & 3 ? 0 : 0x8876086C; }});
}
static void renderer() {
    g_self = arena(kRenderer); fill(g_self, kRenderer); g_witness = arena(16);
    const u32 device = arena(16), methods = arena(kSlots); m32(device) = methods; m32(g_self + kDevice) = device;
    const auto slot = [&](u32 at, const char* name, const char* words, int n) { m32(methods + at) = deviceCall(name, words, n); };
    slot(kSetRenderState, "SetRenderState", "x x i i i", 3); slot(kSetTexture, "SetTexture", "x x i i i", 3); slot(kSetSamplerState, "SetSamplerState", "x x i i i i", 4);
    slot(kDrawPrimitive, "DrawPrimitive", "x x i i i i", 4); slot(kDrawIndexedPrimitive, "DrawIndexedPrimitive", "x x i i i i i i i", 7);
    slot(kSetVertexDeclaration, "SetVertexDeclaration", "x x i i", 2); slot(kSetVertexConstants, "SetVertexShaderConstantF", "x x i i i i", 4);
    slot(kSetPixelConstants, "SetPixelShaderConstantF", "x x i i i i", 4); slot(kSetStreamSource, "SetStreamSource", "x x i i i i i", 5); slot(kSetIndices, "SetIndices", "x x i i", 2);
    m8(kSync) = chance(0.4f) ? 1 + number(255) : 0;
    callee(0xB33AD0, {"lock of the renderer", "i x", 0, Gives::Al, [](Cpu&, Answer& r) { witness(); r.eax = m32(g_witness) >> 7 & 1; }});
    callee(0xB33B00, {"unlock of the renderer", "i x b", 1, Gives::Eax, [](Cpu&, Answer& r) { witness(); r.eax = m32(g_witness); }});
    // ours counts without a call
    m32(kIncrement) = madeUp({"InterlockedIncrement", "x x x", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = ++m32(argument(c, 0)); }, Pops::All, false});
    m32(kDecrement) = madeUp({"InterlockedDecrement", "x x x", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = --m32(argument(c, 0)); }, Pops::All, false});
    through(0xB1F740); through(0xB23710); through(0xB48CF0); through(0xB48DC0);
}
// a counted object. Its methods answer from its own fields: +60 native buffer, +64 vertices, +68 its format, +6C offset
static u32 object(bool usual = false) {
    const u32 at = arena(0x80), format = arena(0xE0), physical = arena(0x80); m32(at + 4) = 1 + number(3); m32(format + 0xCC) = 4 * number(20);
    const auto field = [](const char* name, u32 where) { return madeUp({name, "i x", 0, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = m32(c.ecx + where); witness(); }}); };
    const u32 end = madeUp({"destructor", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx + 0x70) += 1; witness(); }});
    const u32 native = field("native object", 0x60), vertex = usual ? 0xB48CF0 : field("vertex buffer", 0x60), index = usual ? 0xB48DC0 : field("offset / index buffer", 0x6C);
    m32(at) = table({end, 0, native, 0, 0, 0, 0, native, field("vertices", 0x64), field("format", 0x68), index, vertex});
    m32(physical) = table({end, 0, 0, 0, 0, 0, 0, native}); m32(physical + 0x60) = arena(16);
    m32(at + 8) = physical; m32(at + 0x58) = physical; m32(at + 0x54) = oneOf<u32>({0x40000001, 0x40000001, 0x40000000, 1, 0});
    m32(at + 0x60) = chance(0.1f) ? 0 : arena(16); m32(at + 0x64) = number(100); m32(at + 0x68) = format; m32(at + 0x6C) = 16 * number(4); return at;
}
static u32 plainStream() {                       // a vertex stream of the usual class: its offset is asked with slot 28 as well
    const u32 at = object(true); m32(m32(at) + 0x28) = madeUp({"offset", "i x", 0, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = m32(c.ecx + 0x6C); witness(); }}); return at;
}
static u32 maybe(u32 at) { return chance(0.25f) ? 0 : at; }

TWIN(constants) {
    renderer(); const u32 data = arena(0x400); fill(data, 0x400);
    both(chance() ? kVertexConstants : kPixelConstants, g_self, 0, {number(256), data, chance(0.15f) ? 0 : 1 + number(60)});
}
TWIN(state) {
    renderer(); const u32 s = number(0xD4), v = chance() ? number(20) : 0x80000000u + number(0x70000000); m8(g_self + 0x40 + s) = chance(0.3f) ? 0 : 1 + number(255); if (chance()) m32(g_self + 0x114 + 4 * s) = v;
    both(kState, g_self, 0, {s, v});
}
TWIN(sampler) {
    renderer(); const u32 i = number(21), t = number(14), v = number(20), at = g_self + 0x48 * i;
    m8(at + 0x11CC + t) = chance(0.3f) ? 0 : 1 + number(255); if (chance()) m32(at + 0x11DC + 4 * t) = v;
    both(kSampler, g_self, 0, {i, t, v});
}
TWIN(texture) {
    renderer(); const u32 i = number(19), slot = g_self + 0x504 + 0xAC * i, fresh = maybe(object()); m32(slot) = chance(0.25f) ? fresh : maybe(object());
    both(kTexture, g_self, 0, {i, fresh});
}
TWIN(layout) {
    renderer(); const u32 fresh = maybe(object()); m32(g_self + 0x17B4) = chance(0.25f) ? fresh : maybe(object());
    both(kLayout, g_self, 0, {fresh});
}
TWIN(stream) {
    renderer(); const u32 i = number(4), at = g_self + kStreams + 16 * i, fresh = maybe(chance() ? plainStream() : object()), old = chance(0.2f) ? fresh : maybe(chance() ? plainStream() : object());
    m32(at) = old; const auto buffer = [](u32 s) { return m32(m32(s) + 0x2C) == 0xB48CF0 ? m32(s + 0x58) + 0x60 : s + 0x60; };
    if (old && fresh && old != fresh) {          // another view of the same bytes, or nearly
        if (chance(0.7f)) m32(buffer(old)) = m32(buffer(fresh));
        if (chance(0.8f)) m32(at + 4) = m32(m32(fresh + 0x68) + 0xCC);
        if (chance(0.8f)) m32(at + 8) = m32(fresh + 0x6C);
    }
    both(kStream, g_self, 0, {i, fresh});
}
TWIN(indices) {
    renderer(); const u32 fresh = maybe(object(chance())); m32(g_self + 0x17B8) = chance(0.25f) ? fresh : maybe(object(chance()));
    both(kIndices, g_self, 0, {fresh, number(1000)});
}
static void drawing() {
    m32(g_self + 0x17BC) = number(4000) - 1000;  // the base vertex may be negative
    m32(g_self + 0x1D90) = chance(0.15f) ? 1 + number(3) : 0; m8(g_self + 0x1D8A) = chance(0.15f) ? 1 + number(255) : 0; }
TWIN(draw) {
    renderer(); drawing(); both(kDraw, g_self, 0, {1 + number(6), number(1000), chance(0.2f) ? 0 : 1 + number(500)});
}
TWIN(drawIndexed) {
    renderer(); drawing(); const u32 s = maybe(object()); m32(g_self + kStreams) = s;
    const u32 has = s ? m32(s + 0x64) : 50, n = chance(0.15f) ? 0 : chance(0.4f) ? has + number(3) : 1 + number(150);
    both(kDrawIndexed, g_self, 0, {1 + number(6), number(50), n, number(1000), chance(0.15f) ? 0 : 1 + number(500)});
}
