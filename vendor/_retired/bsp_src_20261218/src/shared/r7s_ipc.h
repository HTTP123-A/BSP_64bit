// r7s_ipc.h (B1 / R7.3 "mesh tinh theo id", 09/12, CHUA THU trong game): compact engine draws on the r4 ring.
// The DLL (features\r7scene.cpp + r7s_enc.h) keeps the binding / constant calls of an engine draw (the EOP_DRAW window of
// R7.2) in its own state instead of writing one D3D9 record each, and at the draw sends ONE SOP_DRAW:
//   mesh id      = (decl, fvf, index buffer, streams 0..3 {vb, offset, stride, freq}); SOP_MESH_DEF the first time
//   cb key       = (MaterialPass, material) of the engine draw; host and DLL keep the same constant cache per key
//   constants    = only the registers that differ from what the host has; each one either comes from the key's cache
//                  (bit set in S_Span.cacheMask) or follows as float4 data
//   draw params  + the engine keys of E_Draw (seq, pass, material, entry) so the host's R7.2 check keeps working.
// The host (r7s_dec.h) expands a SOP_DRAW into exactly the D3D9 state the original records would have produced, so
// everything after it (draw path, cull, traces) is unchanged. Op range 0x140..0x14F (B2 groups use 0x120.., ocean 0x180..).
// Rules (MIGRATE_MAP 11): fixed-width fields only, pack(1), same size x86 / x64, ids only (no pointers).
#pragma once
#include <cstddef>
#include <cstdint>

namespace r7s {
constexpr uint32_t kVersion = 2;   // 2 = R7.4a material state (SD_STATE, kHostCapState)
enum : uint16_t {
    SOP_FIRST = 0x140,
    SOP_RESET = 0x140,     // S_Reset: both sides drop mesh table and constant caches (DLL start, cache full, device reset)
    SOP_MESH_DEF = 0x141,  // S_MeshDef: mesh id -> binding tuple
    SOP_DRAW = 0x142,      // S_Draw + u32 offset[popcount(flags >> 4)] + S_Span[spanCount] + float4[number of data registers]
    SOP_LAST_
};
constexpr uint32_t kStreams = 4;        // streams in a mesh tuple (the game binds <= 2; 4..15 are sent as D3D9 records)
constexpr uint32_t kMaxSpanRegs = 32;   // registers per span (cacheMask bits)
constexpr uint32_t kNoKey = 0;          // cbKey 0 = no constant cache (data for every register)
// Handshake: the host ORs kHostCapR7s into R4Header::reserved[kHostCapsIndex] (the last reserved dword, offset 252; the ocean
// mailbox uses reserved[0..6]) before hostReady = 1. The DLL sends SOP_* only when the bit is set; an older host would skip
// them as unknown ops and lose the draws.
constexpr uint32_t kHostCapsIndex = 37;
constexpr uint32_t kHostCapR7s = 1;
constexpr uint32_t kHostCapState = 2;   // R7.4a: the host decodes SD_STATE (material state in SOP_DRAW); DLL [r7] scene_state=1

#pragma pack(push, 1)
struct S_Reset { uint32_t reason, _pad; };                 // reason: 1 start, 2 cache full, 3 device reset
struct S_Stream { uint32_t vb, offset, stride, freq; };     // vb = r4 buffer id (0 = none); freq = SetStreamSourceFreq value
struct S_MeshDef {                                           // 80
    uint32_t id;
    uint32_t decl, fvf, ib;
    S_Stream s[kStreams];
};
// S_Draw.flags: bits 4..7 = streams 0..3 whose offset differs from the mesh definition (dynamic vertex buffer: the game
// writes its 16 MB dynamic VB front to back, so the same mesh comes back at a new offset every frame); one u32 offset
// per set bit follows S_Draw, before the spans. The mesh key ignores stream offsets.
enum : uint8_t { SD_INDEXED = 1, SD_ENGINE = 2, SD_STATE = 4, SD_OFFSET0 = 0x10 };
// R7.4a (DX11 09/12) material state. With SD_STATE the render / sampler states, textures and shaders of an engine draw do
// not travel as D3D9 records: both sides keep, per cbKey (pass, material), the state block of that material (slot -> value,
// at most kMaxKeyState entries). The host applies the key's block, then the explicit entries; after that its state equals
// what the original records would have left. Layout after the offsets: u32 n, S_St[n], then the spans.
// Slots: 0..255 render state, 256..535 sampler state (20 samplers x 14 types: PS 0..15, VS 257..260 -> 16..19),
// 536..555 texture (same 20 samplers), 556 vertex shader, 557 pixel shader.
constexpr uint32_t kSlotRS = 0, kSlotSS = 256, kSlotTex = 536, kSlotVS = 556, kSlotPS = 557, kSlots = 558, kSamplers = 20, kSSTypes = 14;
constexpr uint32_t kMaxKeyState = 64;
struct S_St { uint16_t slot, _pad; uint32_t value; };        // 8
struct S_Draw {                                              // 48
    uint32_t meshId;
    uint32_t cbKey;
    uint8_t flags, prim; uint16_t spanCount;
    int32_t baseVertex;
    uint32_t minIndex, numVertices;   // indexed only
    uint32_t start;                   // startIndex (indexed) / startVertex
    uint32_t primCount;
    uint32_t seq, passId, material, entry;   // engine keys (E_Draw.seq / passId / material / instanceCount), SD_ENGINE
};
enum : uint8_t { SS_VS = 0, SS_PS = 1 };
struct S_Span { uint16_t first; uint8_t count, stage; uint32_t cacheMask; };   // 8; count 1..32
#pragma pack(pop)
static_assert(sizeof(S_MeshDef) == 80 && sizeof(S_Draw) == 48 && sizeof(S_Span) == 8 && sizeof(S_Reset) == 8 && sizeof(S_St) == 8, "r7s");
static_assert(offsetof(S_Draw, baseVertex) == 12 && offsetof(S_Draw, seq) == 32, "r7s");
// sampler number of the D3D9 API / r4 records (0..15 PS, 257..260 VS) <-> 0..19; kSamplers = not a tracked sampler
inline uint32_t samplerIndex(uint32_t s) { return s < 16 ? s : (s >= 257 && s <= 260 ? 16 + (s - 257) : kSamplers); }
inline uint32_t samplerOf(uint32_t i) { return i < 16 ? i : 257 + (i - 16); }
}  // namespace r7s
