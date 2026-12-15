// r7g_ipc.h (B2 render passes, 09/12, CHUA THU in game): engine-level "group" ops for terrain / weather / GUI / post,
// on the r4 ring next to the D3D9 records (same idea as R7.2 r7_ipc.h EOP_DRAW, but with everything the draw needs:
// pass / material / effect keys, render mode, scene phase, texture keys per slot, vertex / index stream keys with their
// byte offsets, base vertex, and the material constants c77.. of both stages; the system constants c0..c76 travel once
// per render command in GOP_SYS).
// Rules (MIGRATE_MAP 11): no pointers across the boundary - game addresses travel as GameAddr32 keys only and are never
// dereferenced on the 64-bit side; pack(1) + static_assert; same size on x86 and x64.
// Op numbers 0x120.. (r7_ipc.h uses 0x100..0x10B; MOD\analysis\r7\r7_engine_ipc.h reserves up to 0x11F).
#pragma once
#include <cstddef>
#include <cstdint>

namespace r7g {
constexpr uint32_t kVersion = 1;
enum : uint16_t {
    GOP_FIRST = 0x120,
    GOP_SYS = 0x120,     // G_Sys + 77 float4 VS + 77 float4 PS: system constants of the render command (0xB46A70 -> 0xB21820 / 0xB218C0)
    GOP_DRAW = 0x121,    // G_Draw + tails (G_Tex[texCount], G_Stream[streamCount], float4 VS[vsCount], float4 PS[psCount])
    GOP_EFFECT = 0x122,  // G_Effect + name (zero-terminated, padded): effect key -> .shfx name and group (effect loader 0xB2ED5A)
    GOP_LAST_
};
enum : uint8_t { G_NONE = 0, G_TERRAIN = 1, G_WEATHER = 2, G_GUI = 3, G_POST = 4, G_COUNT = 5 };
enum : uint8_t { GM_OFF = 0, GM_SHADOW = 1, GM_REPLACE = 2 };   // [r7] terrain/weather/gui/post = off|shadow|replace
enum : uint16_t { GF_SYNTH = 1 };   // Rec.flags: op made by the host from D3D9 state (offline test), not by the DLL
constexpr uint32_t kSysRegs = 77;   // [0xE13078] = 4Dh: first material register

#pragma pack(push, 1)
struct G_Sys {                  // 8 (+ 77*16 VS + 77*16 PS)
    uint32_t seq;               // command number within the frame
    uint32_t regs;              // = kSysRegs
};
struct G_Tex {                  // 8
    uint8_t slot;               // 0..15 PS sampler, 16..19 VS sampler (renderer vt+130h slot, same numbering as the host's TEX[])
    uint8_t pad[3];
    uint32_t tex;               // GameAddr32 of the texture wrapper (key only); 0 = unbound
};
struct G_Stream {               // 16
    uint8_t index;              // stream 0..3 (renderer vt+134h argument 1)
    uint8_t pad[3];
    uint32_t stream;            // GameAddr32 of the logical vertex stream (key only)
    uint32_t physical;          // GameAddr32 of its physical buffer wrapper (stream+58h, key only)
    uint32_t byteOffset;        // stream+5Ch (dynamic streams move every frame)
};
struct G_Draw {                 // 72 (+ tails)
    uint32_t seq;               // engine draw number within the frame
    uint8_t group;              // G_TERRAIN..G_POST
    uint8_t mode;               // render mode of the camera ([entry+10h]+198h, RM_*), 0xFF = unknown
    uint8_t prim;               // D3DPRIMITIVETYPE
    uint8_t indexed;            // 1 = vt+13Ch, 0 = vt+140h
    uint32_t pass;              // GameAddr32 MaterialPass (ECX of 0xB43410)
    uint32_t material;          // GameAddr32 section+20h
    uint32_t effect;            // GameAddr32 pass+14h (effect owner)
    uint32_t entry;             // GameAddr32 render entry
    uint32_t phase;             // scene phase label [[0xF8D39C]+684h] ('DRSH' / 'SCNE' / 'POST' ...), 0 = none
    uint32_t indexStream;       // GameAddr32 logical index stream (vt+138h argument 1), 0 = none
    uint32_t indexPhysical;     // its physical wrapper (+8)
    int32_t baseVertex;         // vt+138h argument 2
    uint32_t minVertex, numVertices, startIndex, primCount;   // vt+13Ch arguments (vt+140h: startIndex = startVertex)
    int32_t stencilRef;         // material+104h (-1 = not set)
    uint8_t texCount, streamCount;
    uint16_t vsCount, psCount;  // material constants from c77: VS [77, 77+vsCount), PS [77, 77+psCount)
    uint16_t pad;
    uint32_t reserved;          // 0
};
struct G_Effect {               // 12 (+ name)
    uint32_t effect;            // GameAddr32 of the effect (ECX of 0xB46950)
    uint8_t group;              // group decided by the DLL from the name
    uint8_t pad[3];
    uint32_t nameBytes;         // incl. the terminating 0
};
// L 09/12 (white GUI panel, coordinator option B): G_Draw.reserved bit 0 (GD_STATE) = a pass-state tail follows the PS
// constants: the D3D9 state the game really had at the D3D9 draw of this op ([r7] state_op=1; groups in [r7] state_op_groups,
// bit per group, default 8 = GUI). Values, not keys: the op is self-contained, the host needs no D3D9 state records for it.
//   G_StateHead, G_VElem[declCount] (D3DVERTEXELEMENT9 without the D3DDECL_END entry), G_SS[ssCount] (one per sampler slot
//   that has a texture in this op, same slot numbering as G_Tex), G_RS[rsCount] (state, value) in kStateRs order.
// With state_op the op is sent at the D3D9 draw (r4shadow Hk_Dev_Draw*), after the renderer's own Set* calls of this draw
// and just before the D3D9 draw record; when no D3D9 draw follows it goes out at the next op without the tail (bit 0 clear).
constexpr uint32_t GD_STATE = 1u;               // G_Draw.reserved flag
constexpr uint32_t kStateMagic = 0x31545347u;   // 'GST1'
struct G_StateHead {            // 56
    uint32_t magic;             // kStateMagic
    uint16_t declCount, ssCount, rsCount, pad;
    uint32_t fvf;               // GetFVF (0 when a declaration is set)
    uint32_t viewport[6];       // D3DVIEWPORT9: X, Y, Width, Height, MinZ (float bits), MaxZ (float bits)
    int32_t scissor[4];         // GetScissorRect: left, top, right, bottom
};
struct G_VElem {                // 8 = D3DVERTEXELEMENT9
    uint16_t stream, offset;
    uint8_t type, method, usage, usageIndex;
};
struct G_SS {                   // 56
    uint8_t slot;               // G_Tex numbering: 0..15 PS sampler, 16..19 D3DVERTEXTEXTURESAMPLER0..3
    uint8_t pad[3];
    uint32_t v[13];             // v[i] = sampler state i + 1: D3DSAMP_ADDRESSU (1) .. D3DSAMP_DMAPOFFSET (13)
};
struct G_RS { uint32_t state, value; };   // 8
// render states per op (D3DRENDERSTATETYPE): ZENABLE FILLMODE ZWRITEENABLE ALPHATESTENABLE SRCBLEND DESTBLEND CULLMODE ZFUNC
// ALPHAREF ALPHAFUNC ALPHABLENDENABLE, STENCIL* (52..59), COLORWRITEENABLE, BLENDOP, SCISSORTESTENABLE, SLOPESCALEDEPTHBIAS,
// TWOSIDEDSTENCILMODE + CCW_STENCIL* (185..189), COLORWRITEENABLE1..3, BLENDFACTOR, SRGBWRITEENABLE, DEPTHBIAS,
// SEPARATEALPHABLENDENABLE, SRCBLENDALPHA, DESTBLENDALPHA, BLENDOPALPHA
constexpr uint32_t kStateRs[] = {7, 8, 14, 15, 19, 20, 22, 23, 24, 25, 27, 52, 53, 54, 55, 56, 57, 58, 59, 168, 171, 174, 175,
                                 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 206, 207, 208, 209};
constexpr uint32_t kStateRsCount = sizeof(kStateRs) / sizeof(kStateRs[0]);
constexpr uint32_t kStateMaxDecl = 32;
constexpr uint32_t kStateMaxBytes = sizeof(G_StateHead) + kStateMaxDecl * sizeof(G_VElem) + 20 * sizeof(G_SS) + kStateRsCount * sizeof(G_RS);
#pragma pack(pop)
static_assert(sizeof(G_StateHead) == 56 && sizeof(G_VElem) == 8 && sizeof(G_SS) == 56 && sizeof(G_RS) == 8, "r7g state");
static_assert(sizeof(G_Sys) == 8 && sizeof(G_Tex) == 8 && sizeof(G_Stream) == 16 && sizeof(G_Effect) == 12, "r7g");
static_assert(sizeof(G_Draw) == 72 && offsetof(G_Draw, pass) == 8 && offsetof(G_Draw, baseVertex) == 36 && offsetof(G_Draw, stencilRef) == 56 && offsetof(G_Draw, texCount) == 60, "r7g");

// Group of a material (.shfx base name, no directory, no extension, lower case). Same table on both sides, so the host can
// check the DLL's choice and classify D3D9 draws itself (pixel shader file "guidefault0F3.pso" -> material "guidefault").
inline bool StartsWith(const char* s, const char* p) { while (*p) if (*s++ != *p++) return false; return true; }
inline bool Eq(const char* s, const char* p) { while (*p) if (*s++ != *p++) return false; return *s == 0; }
inline uint8_t GroupOfMaterial(const char* m) {
    // terrain: height-field terrain, its AO / shadow receivers / casters, foliage (bush, tree, coral, seaweed)
    static const char* kTerrain[] = {"bterrain", "terrain_ao", "per_pixel_terrain_shadow", "per_vertex_shadow_uw_terrain", "draw_shadow_terrain",
                                     "bush", "tree", "foliage", "coral", "seaweed", "shadow_bush", "shadow_foliage", "shadow_tree", nullptr};
    // weather: clouds (+ their shadows), sky box, rain, lightning / thunder, fog surface, camera water drops
    static const char* kWeather[] = {"cloud", "shadow_static_cloud", "skybox", "rain", "lightning", "3dlightning", "thunder", "fogsurface",
                                     "fog_shadow_uw", "waterdrops", nullptr};
    // GUI / HUD: widgets, fonts, cursor, crosshair, movies, tactical map, minimap
    static const char* kGui[] = {"gui", "textshader", "formation_gui", "capture_bar", "map_", "mapmodel", "mapzone", "minimap", "shore_map",
                                 "pipesight", "per_vertex_mapterrainshadow", "per_vertex_mapunitshadow", "debugshader", nullptr};
    // post: HDR luminance chain, bloom, blur, motion blur, old film, final tone map / DOF, target copies
    static const char* kPost[] = {"bloom", "blur5x5", "brightpassfilter", "calculateadaptedlum", "downscale2x2", "downscale4x4", "hdrfinalpass",
                                  "intpasstrough", "passtrough", "dummy_passtrough", "resampleavglum", "sampleavglum", "fakemotionblur",
                                  "oldfilm", "cleartargets", "dummy2targets", nullptr};
    for (const char** p = kTerrain; *p; ++p) if (StartsWith(m, *p)) return G_TERRAIN;
    for (const char** p = kWeather; *p; ++p) if (StartsWith(m, *p)) return G_WEATHER;
    for (const char** p = kGui; *p; ++p) if (StartsWith(m, *p)) return G_GUI;
    for (const char** p = kPost; *p; ++p) if (StartsWith(m, *p)) return G_POST;
    return G_NONE;
}
inline const char* GroupName(uint8_t g) {
    static const char* n[G_COUNT] = {"none", "terrain", "weather", "gui", "post"};
    return g < G_COUNT ? n[g] : "?";
}
}  // namespace r7g
