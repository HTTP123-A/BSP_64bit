#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h992640_types.h"

namespace game::h992640 {
constexpr u32 kFunction_HardwareInfo_DirectSoundEnumFirst = game::exe::fn::sound::BSP_HardwareInfo_DirectSoundEnumFirst;
constexpr u32 kImport_GlobalMemoryStatus = game::exe::var::import::kernel32_GlobalMemoryStatus;   // import
inline s32& g_F8A0E0 = global<s32>(game::exe::var::data::data_F8A0E0);
inline u8& g_F8A0E8 = global<u8>(game::exe::var::data::data_F8A0E8);
namespace exe {
inline s32 HardwareInfo_MeasureCpuClock() { return callVia<s32>(k3_0098C940, game::exe::fn::app::BSP_HardwareInfo_MeasureCpuClock, 0); }
inline bool HardwareInfo_DescribeOsVersion(Word self) { return callVia<bool>(k3_0098C9C0, game::exe::fn::other::BSP_HardwareInfo_DescribeOsVersion, self); }
inline s32 Hardware_QueryDisplayDriverVersion(Word self) { return callVia<s32>(k3_00991EF0, game::exe::fn::other::BSP_Hardware_QueryDisplayDriverVersion, self); }
inline bool Hardware_QueryProcessorInfo(Word self) { return callVia<bool>(k3_00992180, game::exe::fn::other::BSP_Hardware_QueryProcessorInfo, self); }
inline s32 function_A4C2A2(Word a1, Word a2) { return callVia<s32>(k3_00A4C2A2, game::exe::fn::menu::fn_A4C2A2, 0, {a1, a2}); }
}
}
