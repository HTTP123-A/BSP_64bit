// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hce0c30_calls.h"

namespace game::hce0c30 {
namespace {
// CE0C30
void NativeVertexFormat_DestroyUsageTokens() {
    exe::destroyArray(0x108D678u, 12, 8, kFunction_PooledString_ReleaseStorage);
}

x32::Rep rows[] = {
    {0xCE0C30, "auto_render", "NativeVertexFormat_DestroyUsageTokens", GAME_STDCALL(NativeVertexFormat_DestroyUsageTokens)},
};
const bool installed = install(rows);
}  // namespace
}
