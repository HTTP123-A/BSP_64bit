// by hand: fix_scene, 15.12.2026; the judge: proven
#include "native_vertex_format_destroy_usage_tokens_calls.h"

namespace game::render_native_vertex_format_destroy_usage_tokens {
namespace {
// CE0C30
void NativeVertexFormat_DestroyUsageTokens() {
    exe::destroyArray(game::exe::var::data::data_108D678, 12, 8, game::exe::fn::other::BSP_PooledString_ReleaseStorage_00b2abb0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_NativeVertexFormat_DestroyUsageTokens), "render_native_vertex_format_destroy_usage_tokens", "NativeVertexFormat_DestroyUsageTokens", GAME_STDCALL(NativeVertexFormat_DestroyUsageTokens)},
};
const bool installed = install(rows);
}  // namespace
}
