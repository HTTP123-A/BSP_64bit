// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hce0c30_calls.h"

namespace game::hce0c30 {
namespace {
// CE0C30
void NativeVertexFormat_DestroyUsageTokens() {
    exe::destroyArray(game::exe::var::data::data_108D678, 12, 8, kFunction_PooledString_ReleaseStorage);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_NativeVertexFormat_DestroyUsageTokens), "auto_render", "NativeVertexFormat_DestroyUsageTokens", GAME_STDCALL(NativeVertexFormat_DestroyUsageTokens)},
};
const bool installed = install(rows);
}  // namespace
}
