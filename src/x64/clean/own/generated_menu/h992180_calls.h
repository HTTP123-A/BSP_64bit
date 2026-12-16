#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h992180_types.h"

namespace game::h992180 {
constexpr u32 kImport_RegCloseKey = 0xCE2008;   // import
constexpr u32 kImport_RegOpenKeyExA = 0xCE2010;   // import
constexpr u32 kText_AMD_Athlon_tm_64 = 0xD1D544;   // "AMD Athlon(tm) 64"
constexpr u32 kText_HARDWARE_DESCRIPTION_System_CentralProce = 0xD1D574;   // "HARDWARE\DESCRIPTION\System\CentralProcessor\0"
constexpr u32 kText_MHz = 0xD1D56C;   // "~MHz"
constexpr u32 kText_ProcessorNameString = 0xD1D558;   // "ProcessorNameString"
constexpr u32 kText_s = 0xCEB484;   // "%s"
constexpr u32 kImport_RegQueryValueExA = 0xCE200C;   // import
constexpr u32 kLocalMachine = 0x80000002;   // HKEY_LOCAL_MACHINE
namespace exe {
inline s32 function_991910(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991910, 0x991910, self, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline bool function_54AA40(Word self) { return call<bool>(0x54AA40, self); }
}
}
