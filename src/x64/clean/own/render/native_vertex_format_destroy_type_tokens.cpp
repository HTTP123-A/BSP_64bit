// by hand: fix_scene, 15.12.2026; the judge: proven
#include "native_vertex_format_destroy_type_tokens_calls.h"

namespace game::render_native_vertex_format_destroy_type_tokens {
namespace {
// CE0C10
void NativeVertexFormat_DestroyTypeTokens() {
    exe::destroyArray(game::exe::var::data::data_108D5A8, 12, 17, game::exe::fn::other::BSP_PooledString_ReleaseStorage_00b2abb0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_NativeVertexFormat_DestroyTypeTokens), "render_native_vertex_format_destroy_type_tokens", "NativeVertexFormat_DestroyTypeTokens", GAME_STDCALL(NativeVertexFormat_DestroyTypeTokens)},
};
const bool installed = install(rows);
}  // namespace
}
