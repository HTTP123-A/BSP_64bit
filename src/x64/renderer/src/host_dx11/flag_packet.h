// flag_packet.h - GPU flags (vflag 22/12): the game's flags (ship ensigns, "zaszlo" nodes: FlagModel 0x70BFC0) as instances for the r4 renderer.
// Sender: clean/own/fx/flags.cpp (module "flags", [flags] gpu=1 in clean/replace.ini, default off). Receiver: renderer/src/host_dx11/bsp_r4host_flags.inl,
// which draws every flag of a frame with ONE instanced draw per level of detail (static grid + cloth wave in the vertex shader).
// While the renderer takes them (kHostCapFlags) the game's CPU cloth (0x8E2560: three 16 x 16 spring grids + their vertex buffers) does not run
// and the game draws no flag of its own. Fixed-width fields only, no pointers (same rule as frame_packet.h / ship_wake_packet.h).
// The math the sender uses to build an instance and the wave the vertex shader draws: flag_wave.h (shared with the offline check tools/flags).
#pragma once
#include <cstdint>

namespace flagpk {
constexpr uint16_t OP_FLAG_INST = 0x1BD;      // Inst[count] (count = record bytes / sizeof(Inst)): flags seen by the game's scene walk this frame
constexpr uint16_t OP_FLAG_TEX = 0x1BE;       // Tex: texture slot `slot` is this file (sent once per name, before the first Inst that uses it)
constexpr uint16_t OP_FLAG_VIEW = 0x1BF;      // View: how many flags the game itself had in its main view so far (flaggpu2 24/12), sent apart from the records
constexpr uint32_t kHostCapFlags = 0x1000;    // R4Header::reserved[r7s::kHostCapsIndex] (B20.8: was 256 = sea scene; ops were 0x1B4 / 0x1B5 = splash foam / sea scene; tools/checks/ring_ids.py)
constexpr uint32_t kMaxSlots = 16;            // flag textures (texture array slices)
constexpr uint32_t kMaxInst = 512;            // instances the renderer keeps per frame

#pragma pack(push, 4)
struct Inst {                                 // 96 bytes, world metres, y up
    uint32_t id;                              // the FlagModel (bit copy of its guest address): the renderer keeps one record per id and frame
    uint32_t slot;                            // texture slot (OP_FLAG_TEX)
    float time;                               // game clock (s): the wave phase runs on it (stops with the game)
    float fade;                               // 0..1, the game's own distance fade of the flag (0x70AC00: (0.5 - arg2) / 0.1)
    float hoist[3]; float amp;                // top of the hoist edge (fixed to the staff); wave amplitude (m), 0 = no relative wind
    float down[3]; float freq;                // hoist edge, top -> bottom (m); flutter frequency (Hz)
    float fly[3]; float phase;                // fly edge at rest, hoist -> fly end (m), already turned into the relative wind; phase (rad)
    float uv[4];                              // u at the hoist, v at the top, u at the fly end, v at the bottom (FlagCloth +64h..+70h)
    float droop;                              // rad the fly end hangs down when there is no wind (0 in a breeze)
    float waves;                              // wave lengths along the flag
    uint32_t quality;                         // [flags] quality (1 low .. 3 high): grid of the near level and distances
    uint32_t seen;                            // 1 = the game's own bounds test puts it in the main view, within the quality's distance (HLSL: spare, not read)
};
struct Tex { uint32_t slot; char path[260]; };
struct View { uint32_t inView, sent; };         // running totals of the sender (wrap): flags in the main view, records written. inView is counted before a record is built,
                                              // from the game's node bounds: a record that is lost or stands in the wrong place cannot lower it (flag_wave.h judgeCoverage)
#pragma pack(pop)
static_assert(sizeof(Inst) == 96 && sizeof(Tex) == 264 && sizeof(View) == 8, "flag packet layout");
}  // namespace flagpk
