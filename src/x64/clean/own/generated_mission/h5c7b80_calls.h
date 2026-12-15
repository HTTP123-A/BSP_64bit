#pragma once
#include "h5c7b80_types.h"

namespace game::h5c7b80 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
namespace exe {
inline s32 function_4F60E0(Word self, Word a1) { return call<s32>(0x4F60E0, self, {a1}); }
inline s32 StringVector_Assign(Word self, Word a1) { return call<s32>(0x506C80, self, {a1}); }
inline s32 function_576740(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x576740, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionRecordHeader_Assign(Word self, Word a1) { return call<s32>(0x5C5470, self, {a1}); }
inline s32 function_5C6790(Word self, Word a1) { return call<s32>(0x5C6790, self, {a1}); }
}
}
