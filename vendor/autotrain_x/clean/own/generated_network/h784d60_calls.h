#pragma once
#include "h784d60_types.h"

namespace game::h784d60 {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kTable_MNetworkClient = 0xD042A0;   // table of functions
inline s32& g_CE2210 = global<s32>(0xCE2210);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 MNetwork_Destruct(Word self) { return call<s32>(0x7844E0, self); }
}
}
