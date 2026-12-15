// frame_packet.h (parallel_frame_1312, 13/12/2026, CHUA THU in game): the FRAME PACKET between the 32-bit game side
// (bsp_ultra.dll, features\frame_packet.cpp) and the 64-bit drawing side (bsp_r4host.exe, bsp_r4host_fp.inl; later the
// same code inside BSP.exe). The 32-bit main thread only EXTRACTS what a pass needs per object (mesh id, world matrix,
// material id, bound, flags) into this shared memory; the 64-bit side culls per cascade, sorts, groups equal meshes and
// builds the D3D11 work. The r4 ring stays the old way for everything not converted; a ring record OP_FP_RANGE marks where
// in the ring order a range of packet objects is drawn (so the order inside a pass is kept).
// Rules (MIGRATE_MAP 11, TASK.md): fixed-width types only, no pointers / size_t / bool / enums in shared structs; objects are
// 32-bit indices or r4 ids; game addresses never cross (exe pointers are NOT in the packet); arrays per field (SoA);
// same layout on x86 and x64 (static_assert).
#pragma once
#include <cstddef>
#include <cstdint>

namespace fp {

constexpr uint32_t kMagic = 0x314B5046u;   // 'FPK1'
constexpr uint32_t kVersion = 9;        // 2 (render64_e2_1312): per-mesh vertex element constants, lights, cascade ranges (E2), static worlds
                                        // 3 (render64_scne_1412): live state for OP_FP_RANGE objects (MaterialDesc::constStart), no-world materials, LOD fade
                                        // 4 (render64_scne_1412): constant blocks per object (bones, inverse world matrix)
                                        // 9 (render64_scne_1412): OF_SELF, a template taken from a packet object (no old-way draw)
                                        // 8 (render64_scne_1412): constant pool 1.5 times as large, material entries are used again
                                        // 7 (render64_scne_1412): constant pool twice as large, the DLL takes materialBad marks off
                                        // 6 (render64_scne_1412): an object's own mesh description carries the stream frequencies (instancing)
                                        // 5 (render64_scne_1412): MF_SELF: range objects need no template (every constant is the packet's)

// ---- shared memory "Local\bsp_fp_<game pid>": [Header 4 KB][slot 0][slot 1][slot 2]. Made by the DLL, opened by the host.
constexpr uint32_t kSlots = 3;                 // packets of frames N, N+1, N+2 (the DLL writes slot frame % 3)
constexpr uint32_t kMaxObjects = 16384;        // objects per slot (shadow harbour ~1,840 per frame; E2 all casters)
constexpr uint32_t kMaxMeshes = 16384;         // mesh table entries (shared by all slots, append-only until a reset)
constexpr uint32_t kMaxMaterials = 8192;       // material table entries (shared, append-only until a reset); one per texture set: ~1,400 in the harbour
constexpr uint32_t kMaxElems = 4096;           // vertex element constant blocks (shared, append-only until a reset)
constexpr uint32_t kMaxStatic = 16384;         // world matrices of objects that do not move (shared, append-only until a reset)
constexpr uint32_t kMaxLights = 1024;          // point lights per slot
constexpr uint32_t kMaxConsts = 98304;         // registers of constant blocks per slot (headers included)
constexpr uint32_t kMaxCameras = 16;           // cameras (cascades / views) per slot
constexpr uint32_t kHeaderBytes = 4096;

// Host capability bit in r4::R4Header::reserved[r7s::kHostCapsIndex] (bits 0, 1 are R7.3 / R7.4a). The DLL sends OP_FP_RANGE
// and skips old-way draws only when the host has set this bit AND opened the packet (Header::hostOpen = 1).
constexpr uint32_t kHostCapFramePacket = 16;

// Ring record (outside the r4 Op enum, like the ocean ops; an older host skips it by its size).
constexpr uint16_t OP_FP_RANGE = 0x1A0;        // RangeRec: draw objects [first, first + count) of slot `slot` HERE
constexpr uint16_t OP_FP_FRAME = 0x1A1;        // FrameRec: slot `slot` now holds frame `frame` (sent before its first range)
constexpr uint16_t OP_FP_CASCADE = 0x1A2;      // CascadeRec (E2): draw the OF_MULTI objects of [first, first + count) whose mask has
                                               // bit `camera` HERE = after all old-way draws of that cascade (its templates included)

enum : uint32_t {                              // Header::mode / RangeRec::mode
    MODE_OFF = 0, MODE_NEW = 1, MODE_COMPARE = 2
};
enum : uint32_t {                              // pass ids (RangeRec::pass, CameraDesc::pass)
    PASS_SHADOW = 1, PASS_DRSH = 2, PASS_SCNE = 3, PASS_REFLECT = 4, PASS_GUI = 5
};
enum : uint32_t {                              // ObjFlags
    OF_INDEXED = 1,                            // DrawIndexedPrimitive (else DrawPrimitive)
    OF_TEMPLATE = 2,                           // this object ALSO went the old way: the host snapshots the state of (camera, passGroup)
    OF_CASCADE_SHIFT = 8,                      // bits 8..11: cascade / camera index in the slot's camera table (E1: one camera)
    OF_CASCADE_MASK = 0xF00,
    OF_MULTI = 4,                              // E2: one object for several cameras; bits 12..15 = camera 0..3 sees it (never in an OP_FP_RANGE)
    OF_MASK_SHIFT = 12, OF_MASK_MASK = 0xF000,
    OF_STATIC = 8,                             // row0[0] holds (as uint32_t) an index into the static world table; row0[1..3], row1, row2 unused
    OF_SELF = 32,                              // with OF_TEMPLATE in a MODE_NEW range: the object is drawn from the packet (it brings every register of the
                                               // upload) and the state it is drawn with IS the template; no old-way draw follows
    OF_LIGHTS = 16                             // ObjExtra::light holds the object's point lights
};

#pragma pack(push, 1)
// One mesh = what the old way binds for one (section, index object) pair. r4 ids are the ids the r4 recorder already gave the
// native objects (r4shadow g_obj map), so the host has the buffers. Sent once (append), referenced by index.
struct MeshDesc {                  // 64
    uint32_t vb[2];                // r4 buffer ids of streams 0 and 1 (0 = none)
    uint32_t vbOffset[2];          // byte offsets (SetStreamSource OffsetInBytes)
    uint32_t vbStride[2];
    uint32_t ib;                   // r4 index buffer id (0 = DrawPrimitive)
    uint32_t decl;                 // r4 declaration id
    uint32_t prim;                 // D3DPRIMITIVETYPE
    int32_t baseVertex;
    uint32_t minIndex, numVertices;
    uint32_t startIndex;           // indexed: start index; not indexed: start vertex
    uint32_t primCount;
    uint32_t key;                  // DLL-side hash of the source (log only, never dereferenced)
    uint32_t elems;                // index + 1 into the element table (cVtxElemScale / cVtxElemOffset of this mesh), 0 = the VS has none
};
// One material = what the old way binds for one (pass object, section material): r4 shader ids and the textures of stages 0..7.
// The rest of the state (render / sampler states, viewport, target, constants c0..c76 and material registers) comes from the
// TEMPLATE of (camera, passGroup): the object of that pair flagged OF_TEMPLATE also went the old way in the same frame, and
// the host snapshots its D3D9-level state at that draw. The object's world matrix replaces cWorldMat (register the host knows).
// v3, constStart != 0 (render64_scne_1412): objects of an OP_FP_RANGE take from the template ONLY the constants c[constStart]..c255 (what
// the old way uploads per draw). Render / sampler states, clip planes, textures 8..19, viewport, targets and the constants below constStart
// are the host's LIVE state at the range record: the DLL has made the old way's state calls for the object's pass before the record
// (a pass sets only some sampler states, the rest is left over from the pass before, so no template can know them).
// OP_FP_CASCADE objects still take everything from the template.
enum : uint32_t {                              // MaterialDesc::flags
    MF_NO_WORLD = 1,                           // the shaders have no cWorldMat, the object's rows are unused
    MF_SELF = 2,                               // v5: an OP_FP_RANGE object of it has no template: live state + the object's own constants are all
    MF_WORLD4 = 4                              // cWorldMat has a 4th register: (0, 0, 0, 1)
};
struct MaterialDesc {              // 64
    uint32_t vs, ps;               // r4 shader ids
    uint32_t tex[8];               // r4 texture ids bound at stages 0..7 (0 = none)
    uint32_t passGroup;            // small DLL index of the pass object (template key together with the camera)
    uint32_t key;                  // DLL-side hash (log only)
    // VS constant registers the old way writes per draw (from the pass's constant descriptor); 255 = the shader has none
    uint8_t worldReg;              // cWorldMat, 3 rows
    uint8_t scaleReg, offsetReg;   // cVtxElemScale[0], cVtxElemOffset[0]: ElemDesc::count registers each
    uint8_t lightCountReg;         // cPointLightCount: {n, 0, 0, 0}
    uint8_t lightDataReg;          // cPointLightsData: 2 registers per light (LightDesc a, b), only lights 0..n-1 are written
    uint8_t visRegPS, visRegVS;    // cVisibility: {ObjExtra::visibility, 0, 0, 0}
    uint8_t flags;                 // MF_*
    uint32_t constStart;           // first register the old way uploads per draw (77), 0 = the template is the whole state (v2)
    uint32_t fadeRegPS;            // cLodFade: {ObjExtra::fade, 0, 0, 0}, 0 = none
};
// Vertex element constants (the decode scale / offset of compressed vertex elements): what Constants::run "pairs" writes for
// this mesh: registers scaleReg + i = scale[i], offsetReg + i = offset[i] for i < count (registers past count are left alone).
constexpr uint32_t kElemPairs = 6;
struct ElemDesc {                  // 208
    uint32_t count, key, _pad[2];
    float scale[kElemPairs][4], offset[kElemPairs][4];
};
struct ObjExtra {                  // 16, one per object
    uint16_t light[4];             // OF_LIGHTS: indices + 1 into the slot's light table, 0 = end
    float visibility;              // entry+18h (opacity) for cVisibility
    float fade;                    // LOD fade for MaterialDesc::fadeRegPS (-1 = unused)
};
struct LightDesc { float a[4], b[4]; };   // 32
// Constant block of one object (v4): registers as the old way would upload them (material variables and colour, bones, inverse world
// matrix, vertex element registers past the mesh's elements), in the slot's pool: one header register, then `count` registers for
// c[reg].. of the VS (ps = 0) or PS (1); ps = 2: the 5 registers are a MeshDesc and {freq0, freq1, 0, 0} (SetStreamSourceFreq), the object's own (dynamic buffers: other offsets every draw); more != 0: another block follows directly. Written BEFORE the object's other constants.
struct ConstBlock { uint32_t reg, count, more, ps; };   // 16
struct StaticWorld { float row[3][4]; };  // 48
// One camera of a slot (a shadow cascade camera, later a view).
struct CameraDesc {                // 32
    uint32_t pass;                 // PASS_*
    uint32_t cascade;              // 0..3 for the shadow atlas
    uint32_t rt, ds;               // r4 surface ids the old way had bound at the first object (0 = unknown)
    uint32_t vp[4];                // viewport x, y, w, h the old way had set (0 = unknown)
};
struct SlotHeader {                // 4096 (whole first page of a slot)
    volatile uint32_t frame;       // game frame number (r4 framesProduced at extract time)
    volatile uint32_t state;       // 0 free, 1 being written by the DLL, 2 complete (DLL), the host sets 0 after the frame
    uint32_t objects;              // used entries of the SoA arrays
    uint32_t cameras;              // used entries of camera[]
    uint32_t meshesTotal;          // mesh table size when this slot was finished (the host reads MeshDesc[0, meshesTotal))
    uint32_t materialsTotal;
    uint32_t mode;                 // MODE_*
    uint32_t lights;               // used entries of the light table
    CameraDesc camera[kMaxCameras];// 512
    uint32_t consts;               // used registers of the constant pool
    uint32_t reserved[(4096 - 36 - 32 * kMaxCameras) / 4];
};
// The SoA arrays of a slot, each kMaxObjects long, in this order after SlotHeader (offsets: SlotLayout below).
//   uint32_t mesh[]       index into the mesh table
//   uint32_t material[]   index into the material table
//   uint32_t flags[]      OF_*
//   uint32_t order[]      old-way order: draw number of this object within its pass in the frame (compare + sort tie break)
//   float    row0[][4]    world matrix row 0 (x87 / D3D9 row-major, as the old way puts it in cWorldMat)
//   float    row1[][4]
//   float    row2[][4]
//   uint32_t block[]      (after the light table) index + 1 of the object's first ConstBlock in the pool, 0 = none
//   ObjExtra extra[]      lights, visibility (v1: the bounding sphere, never filled; culling is done by the walk, see E2)
struct Header {                    // 4096
    uint32_t magic, version, headerBytes, slotBytes;
    uint32_t maxObjects, maxMeshes, maxMaterials, maxCameras;
    volatile uint32_t gamePid;
    volatile uint32_t hostOpen;    // host: 1 = opened the packet and reads OP_FP_RANGE
    volatile uint32_t mode;        // DLL: MODE_* of the shadow pass ([frame_packet] shadow)
    volatile uint32_t meshCount;   // DLL: entries of the mesh table (written before publishing a range that uses them)
    volatile uint32_t materialCount;
    volatile uint32_t generation;  // DLL: +1 on device Reset / mission change (all tables restart at 0, the host drops its caches)
    volatile uint32_t hostFramesDone;   // host: last frame whose slot it has finished (DLL reuses a slot only when frame - 3 is done)
    // compare results the host writes back (the DLL logs them in BSPCHECK fp_shadow_* lines; plain counters, no lock)
    volatile uint32_t cmpFrames, cmpDraws, cmpMatched, cmpBad, cmpMissing, cmpExtra;
    volatile uint32_t cmpBadMesh, cmpBadArgs, cmpBadWorld, cmpBadOrder, cmpBadConst, cmpBadShader;
    volatile uint32_t newDraws, newRanges, newSkipped;   // host: MODE_NEW draws issued from the packet / ranges / objects culled
    volatile uint32_t newNoTemplate;    // host: MODE_NEW objects without a template of (camera, passGroup) this frame (not drawn!)
    volatile uint32_t checkFrames;      // DLL: MODE_NEW runs as MODE_COMPARE for the first N frames after each generation
    volatile uint32_t elemCount, staticCount;   // DLL: entries of the element / static world tables
    // per pass id (PASS_*, 0 unused): host counters of OP_FP_RANGE objects (cmpBad + cmpMissing + cmpExtra; matched; new draws; not drawn)
    volatile uint32_t passBad[8], passMatched[8], passNew[8], passNotDrawn[8];
    // E2 (OP_FP_CASCADE): objects compared / without an equal old-way draw of that camera in the frame; objects drawn / not drawn (no template)
    volatile uint32_t e2Cmp, e2CmpBad, e2Draws, e2NotDrawn, e2Ranges;
    // host -> DLL (compare mode): bit m = material m differed from its template + world (constants / state). The DLL sends these
    // materials the old way in MODE_NEW. Set by the host only, cleared by a generation change (both sides).
    volatile uint32_t materialBad[kMaxMaterials / 32];
    uint32_t reserved[1024 - 32 - 39 - kMaxMaterials / 32];   // 32 + 39 dwords above
};
struct RangeRec {                  // 16, payload of OP_FP_RANGE
    uint32_t slot, first, count;
    uint16_t pass, mode;           // PASS_*, MODE_*
};
struct CascadeRec {                // 16, payload of OP_FP_CASCADE
    uint32_t slot, first, count;
    uint16_t camera, mode;         // camera index of the slot (= bit of the object's mask), MODE_*
};
struct FrameRec {                  // 8, payload of OP_FP_FRAME
    uint32_t slot, frame;
};
#pragma pack(pop)

static_assert(sizeof(MeshDesc) == 64 && sizeof(MaterialDesc) == 64 && sizeof(CameraDesc) == 32, "fp");
static_assert(sizeof(SlotHeader) == 4096 && sizeof(Header) == 4096, "fp");
static_assert(sizeof(ElemDesc) == 208 && sizeof(ObjExtra) == 16 && sizeof(LightDesc) == 32 && sizeof(StaticWorld) == 48 && sizeof(ConstBlock) == 16, "fp");
static_assert(sizeof(RangeRec) == 16 && sizeof(CascadeRec) == 16 && sizeof(FrameRec) == 8, "fp");

// Byte offsets inside one slot and of the whole mapping. Integer math only (same on both sides).
struct SlotLayout {
    static constexpr uint32_t kMesh = 4096;
    static constexpr uint32_t kMaterial = kMesh + 4 * kMaxObjects;
    static constexpr uint32_t kFlags = kMaterial + 4 * kMaxObjects;
    static constexpr uint32_t kOrder = kFlags + 4 * kMaxObjects;
    static constexpr uint32_t kRow0 = kOrder + 4 * kMaxObjects;
    static constexpr uint32_t kRow1 = kRow0 + 16 * kMaxObjects;
    static constexpr uint32_t kRow2 = kRow1 + 16 * kMaxObjects;
    static constexpr uint32_t kExtra = kRow2 + 16 * kMaxObjects;
    static constexpr uint32_t kLights = kExtra + 16 * kMaxObjects;       // LightDesc[kMaxLights]
    static constexpr uint32_t kBlock = kLights + 32 * kMaxLights;         // uint32_t[kMaxObjects]
    static constexpr uint32_t kPool = kBlock + 4 * kMaxObjects;           // float[kMaxConsts][4]
    static constexpr uint32_t kBytes = kPool + 16 * kMaxConsts;           // ~3 MB
};
constexpr uint32_t kBytesPerObject = 84;
static_assert(SlotLayout::kBytes == 4096 + kBytesPerObject * kMaxObjects + 32 * kMaxLights + 16 * kMaxConsts, "fp slot");
constexpr uint32_t kMeshTableOffset = kHeaderBytes + kSlots * SlotLayout::kBytes;
constexpr uint32_t kMaterialTableOffset = kMeshTableOffset + kMaxMeshes * sizeof(MeshDesc);
constexpr uint32_t kElemTableOffset = kMaterialTableOffset + kMaxMaterials * sizeof(MaterialDesc);
constexpr uint32_t kStaticTableOffset = kElemTableOffset + kMaxElems * sizeof(ElemDesc);
constexpr uint32_t kMappingBytes = kStaticTableOffset + kMaxStatic * sizeof(StaticWorld);   // ~13 MB
inline constexpr uint32_t SlotOffset(uint32_t slot) { return kHeaderBytes + slot * SlotLayout::kBytes; }

}  // namespace fp
