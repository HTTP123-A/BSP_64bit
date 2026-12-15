// r7_ipc.h (DX11, 08/12, sprint B1 / R7.2 step "shadow record"): engine-level draw records on the r4 ring, next to the
// D3D9-level records. Subset of MOD\analysis\r7\r7_engine_ipc.h (same op numbers, same E_Draw layout), enough for S0:
// one EOP_DRAW per engine draw (renderer vt+13Ch / +140h, called only from MaterialPass_ApplyStateAndDraw 0xB43410),
// written BEFORE the D3D9 records of that draw. The host pairs it with the next OP_DRAW / OP_DRAW_IDX and compares.
// Rules (MIGRATE_MAP 11): no pointers across the boundary - game addresses travel as GameAddr32 keys only (never
// dereferenced on the 64-bit side); pack(1) + static_assert; same size on x86 and x64.
#pragma once
#include <cstddef>
#include <cstdint>

namespace r7 {
constexpr uint32_t kEngineVersion = 1;
enum : uint16_t {
    EOP_FIRST = 0x100,
    EOP_FRAME_BEGIN = 0x100, EOP_FRAME_END, EOP_CMD_BEGIN, EOP_CMD_END, EOP_LABEL, EOP_DEF_BLOCK, EOP_DEF_PASS,
    EOP_DEF_EFFECT, EOP_UNDEF, EOP_CONST_SYS, EOP_CLIP,
    EOP_DRAW,            // 0x10B  E_Draw (S0: no stream / texture / constant tails: streamCount = texCount = vsCount = psCount = 0)
    EOP_LAST_
};
enum : uint16_t { EFLAG_SHADOW = 1 };   // Rec.flags bit0: shadow record (host compares, never draws from it)

#pragma pack(push, 1)
struct E_Draw {                 // 80
    uint32_t seq;               // engine draw number within the frame (from 0)
    uint32_t passId;            // S0: GameAddr32 of the MaterialPass (ECX of 0xB43410) - key only
    uint32_t material;          // S0: GameAddr32 of section+20h (material) - key only
    uint32_t rsBlock, ssBlock;  // S0: 0
    uint32_t vs, ps;            // S0: 0
    uint32_t decl;              // S0: 0
    uint32_t ib;                // S0: 0
    uint8_t prim;               // D3DPRIMITIVETYPE argument of the draw slot
    uint8_t indexed;            // 1 = vt+13Ch DrawIndexedPrimitive, 0 = vt+140h DrawPrimitive
    uint8_t streamCount;
    uint8_t texCount;
    int32_t baseVertex;         // S0: 0 (set by vt+138h, not hooked yet)
    uint32_t minVertex;         // indexed: argument 2 of vt+13Ch
    uint32_t numVertices;       // indexed: argument 3
    uint32_t startIndex;        // indexed: argument 4; not indexed: startVertex (argument 2 of vt+140h)
    uint32_t primCount;
    int32_t stencilRef;         // S0: -1
    uint32_t clipMask;          // S0: 0
    uint16_t vsFirst, vsCount;
    uint16_t psFirst, psCount;
    uint32_t instanceCount;     // S0: GameAddr32 of the render entry (stack argument 1 of 0xB43410) - key only
};
#pragma pack(pop)
static_assert(sizeof(E_Draw) == 80 && offsetof(E_Draw, prim) == 36 && offsetof(E_Draw, baseVertex) == 40 && offsetof(E_Draw, vsFirst) == 68, "r7");
}  // namespace r7
