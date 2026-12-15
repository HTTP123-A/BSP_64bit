#pragma once
#include "h78c280_types.h"

namespace game::h78c280 {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kTable_NetworkPacketStatistics = 0xD04388;   // table of functions
inline s32& g_CE2210 = global<s32>(0xCE2210);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NetworkPacketStatistics_DestructSingletonBase(Word self) { return call<s32>(0x787C00, self); }
inline s32 function_78BA70(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x78BA70, self, edx_, {a1, a2}); }
inline s32 function_78BDB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x78BDB0, self, {a1, a2, a3, a4, a5}); }
}
}
