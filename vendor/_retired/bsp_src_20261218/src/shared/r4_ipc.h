// r4_ipc.h - R4 "shadow backend" IPC contract (MIGRATE_MAP 6.7). Included by BOTH sides:
//   32-bit  bsp_ultra.dll  (features/r4shadow.cpp): records the game's Direct3D 9 calls into a shared-memory ring.
//   64-bit  bsp_r4host.exe (MOD\migrate\r4host):    replays them on Direct3D 11 with the SM5 shaders of R3.
// Rules (MIGRATE_MAP 11): no pointers / size_t / HANDLE / bool / enums in shared structs, only fixed-width types;
// objects cross the boundary as uint32_t ids; every struct has the same size in x86 and x64 (static_assert below);
// GPU resources exist only in the 64-bit host.
#pragma once
#include <cstdint>
#include <cstddef>

namespace r4 {

constexpr uint32_t kMagic = 0x48535234;         // 'R4SH'
constexpr uint32_t kVersion = 3;                 // 2 = R5 present fields in the header, 3 = null device fields
constexpr uint32_t kHeaderBytes = 4096;          // ring data starts here (page aligned)
constexpr uint32_t kAlign = 8;                   // every record starts and ends on 8 bytes

// B2 ocean (08/12 L, ocean_ipc.h v3): mailbox written ONLY by the host (seqlock: seq += 1 -> odd, write oceanId + ext, seq += 1
// -> even); the DLL reads s1 = seq, skips if odd, reads, s2 = seq, uses the data only if s1 == s2. owned = 1 only after the host
// has packed AND written the texture at least once for oceanId (0 again on OP_OCEAN_DROP / spectrum change before a pack).
// Older hosts leave it 0 -> the DLL uploads itself as before. Access through volatile pointers.
struct OceanExtMailbox {         // 28 bytes
    uint32_t owned;
    uint32_t seq;
    uint32_t oceanId;
    float ext[4];                // host's running maxima of field+104h..+110h since it got the ocean (DLL max-merges them)
};
static_assert(sizeof(OceanExtMailbox) == 28, "OceanExtMailbox");

// Shared memory layout: [R4Header][ring data: dataBytes]. Positions are free-running uint32 byte counters
// (wrap at 4 GB; ring size is a power of two < 2 GB, so "write - read" is always the number of bytes in use).
struct R4Header {
    uint32_t magic, version, headerBytes, dataBytes;
    volatile uint32_t writePos;      // producer publishes after a group of complete records
    volatile uint32_t readPos;       // consumer publishes after consuming
    volatile uint32_t hostReady;     // host: 1 = attached and consuming
    volatile uint32_t hostPid;
    volatile uint32_t gamePid;
    volatile uint32_t producerState; // 1 = recording, 2 = stopped (host gone / timeout / error)
    volatile uint32_t framesProduced, framesDropped, framesConsumed;
    volatile uint32_t captureRequest;// host or game sets N: host saves its N-th next frame (debug)
    // R5 (version 2): the host presents into the game's own window.
    volatile uint32_t presentMode;    // game: 0 = mirror in the host's own window (R4), 1 = present into gameWindow (R5)
    volatile uint32_t gameWindow;     // game: HWND of the device window. A USER handle, valid in every process; only the low
                                      // 32 bits are significant (sign-extend on x64). Never a pointer.
    volatile uint32_t hostPresenting; // host: 1 = its child window in gameWindow shows the replay (the game may then skip
                                      // its own D3D9 draws); 0 = not (yet) or failed -> the game must draw itself
    volatile uint32_t framesPresented;// host: frames presented into the game window
    // R7 (version 3): null device. The game has no real D3D9 device; the host is the only renderer.
    volatile uint32_t nullDevice;     // game: 1 = null device (host must present, no D3D9 fallback picture exists)
    volatile uint32_t syncInterval;   // game: DXGI sync interval for the host's Present (0 = immediate, 1 = vsync)
    volatile uint32_t msaaMax;        // game: most MSAA samples the host may use for multisampled surfaces (0/1 = none)
    // R6 (07/12, same version: fields taken from reserved, 0 in older hosts): read-back of static buffers. The null device
    // frees its CPU copy of static vertex/index buffers; when the game locks one again without DISCARD (it READ-locks some
    // for collision tests), the DLL posts OP_READBACK and waits for the host to copy the bytes into the mapping
    // "Local\bsp_r4_rb_<pid>" (kReadbackBytes). Rare by design: it is the one synchronous round trip of the protocol.
    volatile uint32_t hostReadback;   // host: 1 = keeps CPU copies of static buffers and serves OP_READBACK
    volatile uint32_t rbDone;         // host: seq of the last request served (game waits for its own seq)
    volatile uint32_t rbStatus;       // host: 1 = rbBytes copied into the read-back mapping, 0 = not available
    volatile uint32_t rbBytes;
    // speed-up (07/12, auto-test x4..x6): the game's single-player dt is clamped at 0.05 s, so going faster needs more
    // frames. game: [r4] present_every=N -> the host presents 1 of N frames (all records are still processed; the game is
    // paced by framesConsumed, not by presents). With [r4] sync=0 the host presents without vsync.
    volatile uint32_t presentEvery;   // game: 0/1 = every frame
    uint32_t reserved[38];            // B2 (08/12): reserved[0..6] (offset 104) = OceanExtMailbox, see OceanExtOf()
};
static_assert(sizeof(R4Header) == 256, "R4Header layout");
static_assert(offsetof(R4Header, hostReadback) == 84 && offsetof(R4Header, rbBytes) == 96 && offsetof(R4Header, presentEvery) == 100, "R4Header layout");
// B2 ocean mailbox: the first 7 dwords of reserved (offset 104; bsp_r4host.cpp kMboxOffset = 104). Kept inside reserved[] so
// the host's own static_assert (offset >= offsetof(R4Header, reserved)) holds; 0 in older hosts (owned = 0).
constexpr uint32_t kOceanExtOffset = 104;
static_assert(offsetof(R4Header, reserved) == kOceanExtOffset && kOceanExtOffset + sizeof(OceanExtMailbox) <= sizeof(R4Header), "R4Header oceanExt");
inline const volatile OceanExtMailbox* OceanExtOf(const volatile R4Header* h) {
    return reinterpret_cast<const volatile OceanExtMailbox*>(reinterpret_cast<const volatile uint8_t*>(h) + kOceanExtOffset);
}
constexpr uint32_t kReadbackBytes = 4u << 20;    // read-back mapping size; larger requests are split
static_assert(offsetof(R4Header, presentMode) == 56, "R4Header layout");
static_assert(offsetof(R4Header, nullDevice) == 72, "R4Header layout");
static_assert(offsetof(R4Header, writePos) == 16 && offsetof(R4Header, readPos) == 20, "R4Header layout");

// Object names. Events: "Local\bsp_r4_data_<pid>" (producer -> host: new data), "Local\bsp_r4_space_<pid>"
// (host -> producer: space freed). Mapping: "Local\bsp_r4_ring_<pid>", <pid> = game process id.

// Record header. size = whole record incl. header, multiple of 8.
struct Rec { uint16_t op; uint16_t flags; uint32_t size; };
static_assert(sizeof(Rec) == 8, "Rec");

enum Op : uint16_t {
    OP_WRAP = 1,          // padding to the end of the ring; continue at offset 0
    OP_FRAME_END,         // Present.            u32 frame, u32 dropped(1 = draws of this frame were not recorded:
                          //                     in present mode the host keeps showing the previous frame)
    OP_RESET,             // device (re)created.  ResetRec
    OP_CREATE_TEX,        // TexRec  (2D / cube / volume textures and standalone surfaces)
    OP_DESTROY,           // u32 id  (texture, surface, buffer, shader or declaration)
    OP_SURFACE,           // SurfRec: surface id -> (resource id, face, level)
    OP_UPLOAD_TEX,        // UploadTexRec + rows
    OP_CREATE_BUF,        // BufRec
    OP_UPLOAD_BUF,        // UploadBufRec + bytes
    OP_CREATE_SHADER,     // ShaderRec + DX9 bytecode
    OP_CREATE_DECL,       // DeclRec + D3DVERTEXELEMENT9[n] (8 bytes each, the D3DDECL_END entry not included)
    OP_SET_RS,            // u32 state, u32 value
    OP_SET_SS,            // u32 sampler (0..15 PS, 257..260 VS), u32 type, u32 value
    OP_SET_TEX,           // u32 sampler, u32 id (0 = none)
    OP_SET_RT,            // u32 index, u32 surface id (0 = none)
    OP_SET_DS,            // u32 surface id (0 = none)
    OP_VIEWPORT,          // u32 x, y, w, h; float minZ, maxZ
    OP_SCISSOR,           // i32 l, t, r, b
    OP_CLEAR,             // ClearRec + i32 rects[count][4]
    OP_SET_VSC,           // u32 start, u32 count + float4[count]
    OP_SET_PSC,           // u32 start, u32 count + float4[count]
    OP_SET_VS,            // u32 id
    OP_SET_PS,            // u32 id
    OP_SET_DECL,          // u32 id
    OP_SET_FVF,           // u32 fvf
    OP_SET_STREAM,        // u32 stream, id, offset, stride
    OP_SET_FREQ,          // u32 stream, u32 setting (D3DSTREAMSOURCE_INDEXEDDATA / INSTANCEDATA | n)
    OP_SET_INDICES,       // u32 id
    OP_DRAW,              // u32 type, start, primCount
    OP_DRAW_IDX,          // DrawIdxRec
    OP_DRAW_UP,           // u32 type, primCount, stride, vbytes + vertex bytes
    OP_DRAW_IDX_UP,       // DrawIdxUpRec + index bytes (padded to 8) + vertex bytes
    OP_STRETCH,           // StretchRec
    OP_UPDATE_SURF,       // UpdateSurfRec
    OP_UPDATE_TEX,        // u32 src, u32 dst
    OP_COLORFILL,         // u32 surface, u32 hasRect, i32 rect[4], u32 color
    OP_GEN_MIPS,          // u32 texture id
    OP_CLIPPLANE,         // u32 index + float plane[4]
    OP_NOTE,              // free text (log line for the host console), zero terminated
    OP_READBACK,          // ReadbackRec: copy buffer bytes into the read-back mapping, then rbDone = seq (R6; never traced)
    OP_COUNT
};

// Reserved ids: the device's own back buffer and automatic depth buffer.
constexpr uint32_t kIdBackBuffer = 1, kIdAutoDepth = 2, kFirstId = 16;

enum ResType : uint32_t { RT_TEX2D = 1, RT_CUBE = 2, RT_VOLUME = 3, RT_SURF_RT = 4, RT_SURF_DS = 5, RT_SURF_PLAIN = 6 };

struct ResetRec { uint32_t bbWidth, bbHeight, bbFormat, bbCount, autoDepth, autoDepthFormat, msaa, windowed; };
// samples: D3DMULTISAMPLE_TYPE of render target / depth surfaces (0 = none, 1 = NONMASKABLE, 2..16 = samples)
struct TexRec { uint32_t id, type, width, height, depth, levels, usage, format, pool, samples; };
struct SurfRec { uint32_t surf, res, face, level; };
// Rows of one subresource region. For block formats a "row" is a row of 4x4 blocks. rowBytes = packed bytes per row.
struct UploadTexRec { uint32_t res, face, level, slice, left, top, right, bottom, rowBytes, firstRow, rowCount, _pad; };
struct BufRec { uint32_t id, kind /*0 vb 1 ib*/, bytes, usage, format /*ib: 101 = 16-bit, 102 = 32-bit*/, _pad; };
struct UploadBufRec { uint32_t id, offset, bytes, _pad; };
struct ShaderRec { uint32_t id, stage /*0 vs 1 ps*/, bytes, _pad; };
struct DeclRec { uint32_t id, count; };
struct ClearRec { uint32_t count, flags, color; float z; uint32_t stencil, _pad; };
struct DrawIdxRec { uint32_t type; int32_t baseVertex; uint32_t minIndex, numVertices, startIndex, primCount; };
struct DrawIdxUpRec { uint32_t type, minIndex, numVertices, primCount, indexFormat, stride, ibytes, vbytes; };
struct StretchRec { uint32_t src, dst, filter, hasSrc, hasDst, _pad; int32_t srcRect[4], dstRect[4]; };
struct UpdateSurfRec { uint32_t src, dst, hasRect, hasPoint; int32_t rect[4], point[2]; };
struct ReadbackRec { uint32_t seq, id, offset, bytes; };
static_assert(sizeof(ReadbackRec) == 16, "r4 rec");

static_assert(sizeof(ResetRec) == 32 && sizeof(TexRec) == 40 && sizeof(SurfRec) == 16 && sizeof(UploadTexRec) == 48, "r4 rec");
static_assert(sizeof(BufRec) == 24 && sizeof(UploadBufRec) == 16 && sizeof(ShaderRec) == 16 && sizeof(DeclRec) == 8, "r4 rec");
static_assert(sizeof(ClearRec) == 24 && sizeof(DrawIdxRec) == 24 && sizeof(DrawIdxUpRec) == 32, "r4 rec");
static_assert(sizeof(StretchRec) == 56 && sizeof(UpdateSurfRec) == 40, "r4 rec");

inline uint32_t AlignUp(uint32_t n) { return (n + (kAlign - 1)) & ~(kAlign - 1); }

// ---- Ocean ops for the DX11 host (R9/V5, 08/12): copied by L from MOD\migrate\ocean\include\ocean_ipc.h v3 (ocean-64).
// Kept outside the OP_ enum on purpose (fixed values, the enum above is not renumbered). The DLL sends them; the host returns
// nothing (physics keeps the height grid in the DLL, bit-exact; the host computes the visual part with bsp_ocean_host.h).
// The host must traceAppend them like the other ops so replays work. Sender side (features\ocean.cpp): not wired yet (waits B1).
constexpr uint32_t kOceanIpcVersion = 3;   // 3 (B2): OceanTimeRec.heightScale + OCEAN_TIME_HAS_SCALE, R4Header.oceanExt
constexpr uint16_t OP_OCEAN_SPECTRUM = 0x180;  // OceanSpectrumRec + float initial[8450] + freq[4096] + weight[4096]
constexpr uint16_t OP_OCEAN_TIME = 0x181;      // OceanTimeRec, every Ocean_Update (every frame), BEFORE that frame's texture upload
constexpr uint16_t OP_OCEAN_DROP = 0x182;      // OceanDropRec: ocean object destroyed / map change
constexpr uint32_t kOceanInitFloats = 8450, kOceanCellFloats = 4096;
enum : uint32_t {                              // OceanTimeRec.flags
    OCEAN_DLL_SKIPPED_UPLOAD = 1,              // B2: the DLL skips 0xB9D7B0 / 0xBA5030 this frame -> the host fills texRes
    OCEAN_DLL_HEIGHT_ONLY = 2,                 // the DLL computes heights only ([ocean] height_only=1)
    OCEAN_CAMERA_UNDERWATER = 4,               // camera.y < 0 -> OceanBeams 0xBA2FF0 runs and reads the displacement
    OCEAN_TIME_HAS_SCALE = 8,                  // v3: OceanTimeRec.heightScale is valid (else use OceanSpectrumRec.heightScale)
};
#pragma pack(push, 1)
struct OceanSpectrumRec {      // 32 bytes, followed by 16 642 floats (66 568 bytes)
    uint32_t oceanId;          // id given by the DLL (counter), NOT a pointer
    uint32_t gen;              // +1 each time the spectrum is rebuilt (hook at the end of 0xB95750 BuildInitial)
    uint32_t initialFloats;    // = kOceanInitFloats (layout check)
    uint32_t freqFloats;       // = kOceanCellFloats
    uint32_t weightFloats;     // = kOceanCellFloats
    float heightScale;         // field+B8h (extents +104h, bsp_ocean_host.h)
    uint32_t texRes[2];        // r4 ids of the 2 textures field+274h / +278h (64x64, 7 mips, A16B16G16R16F), swapped every frame
};
struct OceanTimeRec {          // 32 bytes
    uint32_t oceanId;
    uint32_t gen;              // spectrum in use
    float time;                // the argument of Advance 0xB95D30 this frame (same bits)
    uint32_t cwX87;            // fnstcw (PC bits 8-9: 00 = PC24)
    uint32_t frame;            // Ocean_Update count (log, trace check)
    uint32_t flags;            // OCEAN_*
    uint32_t texRes;           // r4 id of the texture that gets this frame's upload (= field+274h AFTER the 0xBA0090 swap)
    float heightScale;         // v3: field+B8h this frame (same bits), valid with OCEAN_TIME_HAS_SCALE; 0 from v2 DLLs
};
struct OceanDropRec { uint32_t oceanId, _pad; };   // 8 bytes
#pragma pack(pop)
static_assert(sizeof(OceanSpectrumRec) == 32 && offsetof(OceanSpectrumRec, texRes) == 24, "r4 ocean rec");
static_assert(sizeof(OceanTimeRec) == 32 && offsetof(OceanTimeRec, texRes) == 24 && offsetof(OceanTimeRec, heightScale) == 28, "r4 ocean rec");
static_assert(sizeof(OceanDropRec) == 8, "r4 ocean rec");
static_assert((sizeof(OceanSpectrumRec) + 4 * (kOceanInitFloats + 2 * kOceanCellFloats)) % kAlign == 0, "r4 ocean rec 8-byte end");

}  // namespace r4
