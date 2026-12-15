#pragma once
#include "h6d37e0_types.h"

namespace game::h6d37e0 {
constexpr u32 kText_airBase = 0xCF88BC;   // "_airBase"
constexpr u32 kText_airField = 0xCF8EA0;   // "_airField"
constexpr u32 kText_entityID = 0xCF8E70;   // "entityID"
constexpr u32 kText_entryPathID = 0xCF8E64;   // "entryPathID"
constexpr u32 kText_exitPathID = 0xCF8E58;   // "exitPathID"
constexpr u32 kText_gameUnit = 0xCF8E4C;   // "gameUnit"
constexpr u32 kText_hangars = 0xCF8E7C;   // "hangars"
constexpr u32 kText_runwayLength = 0xCF8E84;   // "runwayLength"
constexpr u32 kText_runwayWidth = 0xCF8E94;   // "runwayWidth"
namespace exe {
inline s32 AirOpsBlock_DeclareLuaProperties(Word self, Word a1) { return call<s32>(0x6C19D0, self, {a1}); }
inline s32 PathObject_GetEntity(Word self) { return call<s32>(0x7ACA30, self); }
inline s32 WeaponDirector_VisitProperties(Word self, Word a1) { return call<s32>(0x8360C0, self, {a1}); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return call<s32>(0x95BB10, self, {a1}); }
}
}
