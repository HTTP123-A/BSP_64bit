// r7g_encode.h - R7 groups: the grouping rule and the op encoder, shared by bsp_ultra.dll (features\r7groups.cpp) and
// bsp_native64 (L 10/12, coordinator: approach B, native emits the DLL's GOP ops itself). Header-only, no exe memory reads, no
// D3D9: the DLL reads the exe / device and passes plain values in, native passes its own (mesh material, template gf:mat).
// Same code on both sides = same bytes for the same input (r7g_ipc.h formats). CHUA THU in game (the DLL change is a pure
// refactor: test\r7g_encode_test.cpp checks the bytes against the DLL's previous inline code).
//
// GROUPING (r7groups.cpp Draw, 09/12):
//   1. every effect gets a group when it is loaded: GroupOfEffectPath(".../name.shfx") = GroupOfMaterial(base name, lower case)
//   2. a draw's group = group of its pass's effect ([pass+14h]); if that is G_NONE, group of its material's effect
//      ([material+7Ch]) -> DrawGroup(passEffectGroup, materialEffectGroup)
//   3. an op is emitted only if Emits(group, mode[]): group known and its [r7] mode is not off
// Native: pass the .shfx path (or base) of the draw's pass effect and of its material's effect; an effect native does not
// know = G_NONE (as the DLL's "never named" effect).
//
// ENCODING (one GOP_DRAW record, r7g_ipc.h): G_Draw, then G_Tex x texCount (bound slots 0..19 in slot order), G_Stream x
// streamCount (streams bound for this draw, index order), VS material constants (vsCount x 16 B from c77), PS (psCount x 16),
// then with GD_STATE the state tail: G_StateHead, G_VElem x declCount, G_SS x ssCount (one per texture entry), G_RS x
// kStateRsCount (kStateRs order).
#pragma once
#include <cstdint>
#include <cstring>
#include "r7g_ipc.h"

namespace r7g {

// ---- grouping
inline bool HasShfx(const char* s) { for (; *s; ++s) if ((s[0] | 32) == 's' && (s[1] | 32) == 'h' && (s[2] | 32) == 'f' && (s[3] | 32) == 'x') return true; return false; }
// ".../Name.shfx" -> "name" (no directory, no extension, lower case). false = empty
inline bool EffectBaseName(const char* full, char* base, uint32_t cap) {
    if (!full || !cap) return false;
    const char* b = full; for (const char* q = full; *q; ++q) if (*q == '/' || *q == '\\') b = q + 1;
    uint32_t n = 0; for (; b[n] && b[n] != '.' && n + 1 < cap; n++) base[n] = (b[n] >= 'A' && b[n] <= 'Z') ? char(b[n] + 32) : b[n];
    base[n] = 0; return n > 0;
}
inline uint8_t GroupOfEffectPath(const char* full) { char b[96]; return EffectBaseName(full, b, sizeof b) ? GroupOfMaterial(b) : G_NONE; }
inline uint8_t DrawGroup(uint8_t passEffectGroup, uint8_t materialEffectGroup) { return passEffectGroup ? passEffectGroup : materialEffectGroup; }
inline bool Emits(uint8_t group, const uint8_t mode[G_COUNT]) { return group && group < G_COUNT && mode[group] != GM_OFF; }
// [r7] terrain/weather/gui/post value -> GM_*: the DLL's rule (no trim, case-sensitive words; "replace ; x" = off). Shared by the
// DLL, the host and native (r4_vini.h) so all three switch a group on from the same ini text (DX11 10/12)
inline uint8_t ParseMode(const char* s) {
    if (!s) return GM_OFF;
    if (s[0] == '2' || Eq(s, "replace")) return GM_REPLACE;
    if (s[0] == '1' || Eq(s, "shadow")) return GM_SHADOW;
    return GM_OFF;
}

// ---- encoder: p walks the record buffer; the caller owns the buffer (kMaxDrawBytes for a draw with the state tail)
constexpr uint32_t kMaxDrawBytes = sizeof(G_Draw) + 20 * sizeof(G_Tex) + 4 * sizeof(G_Stream) + 2 * 256 * 16 + kStateMaxBytes;
template <class T> inline void Put(uint8_t*& p, const T& x) { memcpy(p, &x, sizeof x); p += sizeof x; }

// G_Draw head: zeroed, then the caller sets its fields; returns the head (texCount / streamCount / vsCount / psCount grow
// with the Append* calls below)
inline G_Draw* BeginDraw(uint8_t*& p) { G_Draw* d = reinterpret_cast<G_Draw*>(p); memset(d, 0, sizeof *d); p += sizeof *d; return d; }
inline void AppendTex(uint8_t*& p, G_Draw* d, uint8_t slot, uint32_t tex) { G_Tex x{}; x.slot = slot; x.tex = tex; Put(p, x); d->texCount++; }
inline void AppendStream(uint8_t*& p, G_Draw* d, uint8_t index, uint32_t stream, uint32_t physical, uint32_t byteOffset) {
    G_Stream x{}; x.index = index; x.stream = stream; x.physical = physical; x.byteOffset = byteOffset; Put(p, x); d->streamCount++;
}
// material constants after the streams: VS first, then PS (registers kSysRegs.., 16 bytes each)
inline void AppendVsConsts(uint8_t*& p, G_Draw* d, const void* regs, uint32_t n) { memcpy(p, regs, 16u * n); p += 16u * n; d->vsCount = static_cast<uint16_t>(n); }
inline void AppendPsConsts(uint8_t*& p, G_Draw* d, const void* regs, uint32_t n) { memcpy(p, regs, 16u * n); p += 16u * n; d->psCount = static_cast<uint16_t>(n); }

// GD_STATE tail (after the constants): head, then declaration elements, sampler states, render states, in this order
inline G_StateHead* BeginState(uint8_t*& p, G_Draw* d) {
    G_StateHead* h = reinterpret_cast<G_StateHead*>(p); memset(h, 0, sizeof *h); h->magic = kStateMagic; p += sizeof *h;
    d->reserved |= GD_STATE; return h;
}
inline bool AppendVElem(uint8_t*& p, G_StateHead* h, const G_VElem& e) {
    if (h->declCount >= kStateMaxDecl) return false; Put(p, e); h->declCount++; return true;
}
inline void AppendSS(uint8_t*& p, G_StateHead* h, uint8_t slot, const uint32_t v13[13]) {
    G_SS x{}; x.slot = slot; for (uint32_t k = 0; k < 13; k++) x.v[k] = v13[k]; Put(p, x); h->ssCount++;
}
inline void AppendRS(uint8_t*& p, G_StateHead* h, uint32_t state, uint32_t value) { G_RS x{state, value}; Put(p, x); h->rsCount++; }

// GOP_SYS: head + VS c0..c76 + PS c0..c76
inline void EncodeSys(uint8_t*& p, uint32_t seq, const void* vs77, const void* ps77) {
    G_Sys h{}; h.seq = seq; h.regs = kSysRegs; Put(p, h);
    memcpy(p, vs77, kSysRegs * 16); p += kSysRegs * 16; memcpy(p, ps77, kSysRegs * 16); p += kSysRegs * 16;
}
// GOP_EFFECT: head + base name with its 0
inline void EncodeEffect(uint8_t*& p, uint32_t effect, uint8_t group, const char* base) {
    const uint32_t n = static_cast<uint32_t>(strlen(base)) + 1;
    G_Effect e{}; e.effect = effect; e.group = group; e.nameBytes = n; Put(p, e); memcpy(p, base, n); p += n;
}

}  // namespace r7g
