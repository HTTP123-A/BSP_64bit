// xscenebd9f50_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscenebd9f50_types.h"

namespace game::xscenebd9f50 {
constexpr u32 kTable_VFS = 0xD68380;   // table of functions
inline s32& g_CE22CC = global<s32>(0xCE22CC);
namespace exe {
inline s32 FrameJobPool_DrainAndWait(Word self) { return call<s32>(0xBE2FA0, self); }
inline s32 FrameJobPool_WakeWorkers(Word self) { return call<s32>(0xBE3110, self); }
inline s32 FileStore_FindNativeName(Word self, Word a1, Word a2) { return call<s32>(0xBE5A50, self, {a1, a2}); }
inline s32 FrameJobScope_Enter() { return call<s32>(0xBF2CE0, 0); }
inline s32 FrameJobScope_Leave() { return call<s32>(0xBF2CF0, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
