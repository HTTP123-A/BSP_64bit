#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h992640_types.h"

namespace game::h992640 {
constexpr u32 kFunction_HardwareInfo_DirectSoundEnumFirst = 0x98D360;
constexpr u32 kImport_GlobalMemoryStatus = 0xCE229C;   // import
inline s32& g_F8A0E0 = global<s32>(0xF8A0E0);
inline u8& g_F8A0E8 = global<u8>(0xF8A0E8);
namespace exe {
inline s32 HardwareInfo_MeasureCpuClock() { return call<s32>(0x98C940, 0); }
inline bool HardwareInfo_DescribeOsVersion(Word self) { return call<bool>(0x98C9C0, self); }
inline s32 Hardware_QueryDisplayDriverVersion(Word self) { return call<s32>(0x991EF0, self); }
inline bool Hardware_QueryProcessorInfo(Word self) { return callVia<bool>(k3_00992180, 0x992180, self); }
inline s32 function_A4C2A2(Word a1, Word a2) { return call<s32>(0xA4C2A2, 0, {a1, a2}); }
}
}
