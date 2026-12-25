// bsp_r4host_look_sea.inl (lookrender 23/12) - [v] ocean_v5_look 0 / 1 / 2 = Off / Low / High: the sea colour of the Blender menu renders.
// The look is compiled into its own PS_OceanV5 blobs (/D V5_LOOK=1 or 2, renderer/build.py, ocean_v5/ocean_v5_game.hlsl): Off binds the stock
// blobs unchanged (the V5_LOOK=0 source compiles to the same bytes as b20rel: tools/checks/sea_look.py), Low / High bind the look blobs of the same
// four variants (base, wake, no-discard, wake no-discard). No new constant buffer: the look reads cbV5 (region colour v5Scatter, sun, haze) only.
// Included right after the ocean_v5/*.h blob includes of bsp_r4host.cpp (needs nothing else: the level is passed in).
#include "ocean_v5/v5_ocean_l1_ps.h"
#include "ocean_v5/v5_ocean_l1_wake_ps.h"
#include "ocean_v5/v5_ocean_l1_noat_ps.h"
#include "ocean_v5/v5_ocean_l1_wake_noat_ps.h"
#include "ocean_v5/v5_ocean_l2_ps.h"
#include "ocean_v5/v5_ocean_l2_wake_ps.h"
#include "ocean_v5/v5_ocean_l2_noat_ps.h"
#include "ocean_v5/v5_ocean_l2_wake_noat_ps.h"
namespace sealook {
enum Variant { kBase = 0, kWake = 1, kNoAT = 2, kWakeNoAT = 3 };
struct Blob { const void* p; size_t n; };
#define SEALOOK_B(x) {x, sizeof x}
static const Blob kBlobs[3][4] = {
    {SEALOOK_B(g_psOceanV5), SEALOOK_B(g_psOceanV5Wake), SEALOOK_B(g_psOceanV5NoAT), SEALOOK_B(g_psOceanV5WakeNoAT)},          // 0 Off = stock
    {SEALOOK_B(g_psOceanV5L1), SEALOOK_B(g_psOceanV5L1Wake), SEALOOK_B(g_psOceanV5L1NoAT), SEALOOK_B(g_psOceanV5L1WakeNoAT)},  // 1 Low
    {SEALOOK_B(g_psOceanV5L2), SEALOOK_B(g_psOceanV5L2Wake), SEALOOK_B(g_psOceanV5L2NoAT), SEALOOK_B(g_psOceanV5L2WakeNoAT)},  // 2 High
};
#undef SEALOOK_B
static inline const Blob& ps(Variant v, int level) { return kBlobs[level < 0 ? 0 : (level > 2 ? 2 : level)][v]; }
static inline const char* name(int level) { return level >= 2 ? "High" : (level == 1 ? "Low" : "Off"); }
}   // namespace sealook
