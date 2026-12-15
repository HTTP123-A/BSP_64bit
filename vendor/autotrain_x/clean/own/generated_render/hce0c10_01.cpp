// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hce0c10_calls.h"

namespace game::hce0c10 {
namespace {
// CE0C10
void NativeVertexFormat_DestroyTypeTokens() {
    exe::destroyArray(0x108D5A8u, 12, 17, kFunction_PooledString_ReleaseStorage);
}

x32::Rep rows[] = {
    {0xCE0C10, "auto_render", "NativeVertexFormat_DestroyTypeTokens", GAME_STDCALL(NativeVertexFormat_DestroyTypeTokens)},
};
const bool installed = install(rows);
}  // namespace
}
