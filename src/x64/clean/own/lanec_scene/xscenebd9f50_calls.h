// xscenebd9f50_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebd9f50_types.h"

namespace game::xscenebd9f50 {
constexpr u32 kTable_VFS = game::exe::var::rdata::rdata_D68380;   // table of functions
inline s32& g_CE22CC = global<s32>(game::exe::var::shared::resumeThread);
namespace exe {
inline s32 FrameJobPool_DrainAndWait(Word self) { return callVia<s32>(k3_00BE2FA0, game::exe::fn::app::BSP_FrameJobPool_DrainAndWait, self); }
inline s32 FrameJobPool_WakeWorkers(Word self) { return callVia<s32>(k3_00BE3110, game::exe::fn::ocean::BSP_FrameJobPool_WakeWorkers, self); }
inline s32 FileStore_FindNativeName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE5A50, game::exe::fn::files::BSP_FileStore_FindNativeName, self, {a1, a2}); }
inline s32 FrameJobScope_Enter() { return callVia<s32>(k3_00BF2CE0, game::exe::fn::app::BSP_FrameJobScope_Enter, 0); }
inline s32 FrameJobScope_Leave() { return callVia<s32>(k3_00BF2CF0, game::exe::fn::app::BSP_FrameJobScope_Leave, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
