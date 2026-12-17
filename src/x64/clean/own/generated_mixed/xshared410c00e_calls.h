// xshared410c00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared410c00e_types.h"

namespace game::xshared410c00e {
constexpr u32 kFunction_A31920 = game::exe::fn::shared::fn_A31920;
constexpr u32 kFunction_PooledString_ReleaseStorage = game::exe::fn::other::BSP_PooledString_ReleaseStorage;
constexpr u32 kText_freq = game::exe::var::text::freq;   // "freq"
constexpr u32 kText_time = game::exe::var::text::time;   // "time"
inline s32& g_F8AB5C = global<s32>(game::exe::var::data::data_F8AB5C);
inline s32& g_10904E8 = global<s32>(game::exe::var::data::data_10904E8);
namespace exe {
inline s32 GuiWidgetD5BBF8Pool_Destroy(Word self) { return callVia<s32>(k3_00A9AFD0, game::exe::fn::hud::BSP_GuiWidgetD5BBF8Pool_Destroy, self); }
inline s32 GuiWidgetPool_Destroy(Word self) { return callVia<s32>(k3_00AA7470, game::exe::fn::hud::BSP_GuiWidgetPool_Destroy, self); }
inline s32 GuiButtonPool_Destroy(Word self) { return callVia<s32>(k3_00AAB9F0, game::exe::fn::hud::BSP_GuiButtonPool_Destroy, self); }
inline s32 GuiMoviePool_Destroy(Word self) { return callVia<s32>(k3_00AAD040, game::exe::fn::hud::BSP_GuiMoviePool_Destroy, self); }
inline s32 GuiIconPool_Destroy(Word self) { return callVia<s32>(k3_00AB1FD0, game::exe::fn::hud::BSP_GuiIconPool_Destroy, self); }
inline s32 ParticleSystem_DestroyLock() { return callVia<s32>(k3_00AF2650, game::exe::fn::effects::BSP_ParticleSystem_DestroyLock, 0); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 ArchiveReaderRef_Destroy(Word self) { return callVia<s32>(k3_00410630, game::exe::fn::files::BSP_ArchiveReaderRef_Destroy, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
}
}
