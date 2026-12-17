#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h992180_types.h"

namespace game::h992180 {
constexpr u32 kImport_RegCloseKey = game::exe::var::mission::closeKey;   // import
constexpr u32 kImport_RegOpenKeyExA = game::exe::var::mission::importRegOpenKeyExA;   // import
constexpr u32 kText_AMD_Athlon_tm_64 = game::exe::var::text::AMD_Athlon_tm_64;   // "AMD Athlon(tm) 64"
constexpr u32 kText_HARDWARE_DESCRIPTION_System_CentralProce = game::exe::var::text::HARDWARE_DESCRIPTION_System_CentralProce;   // "HARDWARE\DESCRIPTION\System\CentralProcessor\0"
constexpr u32 kText_MHz = game::exe::var::text::MHz;   // "~MHz"
constexpr u32 kText_ProcessorNameString = game::exe::var::text::ProcessorNameString;   // "ProcessorNameString"
constexpr u32 kText_s = game::exe::var::rdata::rdata_CEB484;   // "%s"
constexpr u32 kImport_RegQueryValueExA = game::exe::var::mission::importRegQueryValueExA;   // import
constexpr u32 kLocalMachine = 0x80000002;   // HKEY_LOCAL_MACHINE
namespace exe {
inline s32 function_991910(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991910, game::exe::fn::menu::fn_991910, self, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline bool function_54AA40(Word self) { return callVia<bool>(k3_0054AA40, game::exe::fn::other::fn_54AA40, self); }
}
}
