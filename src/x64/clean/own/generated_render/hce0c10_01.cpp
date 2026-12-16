// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hce0c10_calls.h"

namespace game::hce0c10 {
namespace {
// CE0C10
void NativeVertexFormat_DestroyTypeTokens() {
    exe::destroyArray(game::exe::var::data::data_108D5A8, 12, 17, kFunction_PooledString_ReleaseStorage);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_NativeVertexFormat_DestroyTypeTokens), "auto_render", "NativeVertexFormat_DestroyTypeTokens", GAME_STDCALL(NativeVertexFormat_DestroyTypeTokens)},
};
const bool installed = install(rows);
}  // namespace
}
