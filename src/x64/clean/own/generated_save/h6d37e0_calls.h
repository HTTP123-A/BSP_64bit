#pragma once
#include "h6d37e0_types.h"

namespace game::h6d37e0 {
constexpr u32 kText_airBase = game::exe::var::text::airBase;   // "_airBase"
constexpr u32 kText_airField = game::exe::var::text::airField;   // "_airField"
constexpr u32 kText_entityID = game::exe::var::text::entityID;   // "entityID"
constexpr u32 kText_entryPathID = game::exe::var::text::entryPathID;   // "entryPathID"
constexpr u32 kText_exitPathID = game::exe::var::text::exitPathID;   // "exitPathID"
constexpr u32 kText_gameUnit = game::exe::var::text::gameUnit;   // "gameUnit"
constexpr u32 kText_hangars = game::exe::var::text::hangars;   // "hangars"
constexpr u32 kText_runwayLength = game::exe::var::text::runwayLength;   // "runwayLength"
constexpr u32 kText_runwayWidth = game::exe::var::text::runwayWidth;   // "runwayWidth"
namespace exe {
inline s32 AirOpsBlock_DeclareLuaProperties(Word self, Word a1) { return call<s32>(game::exe::fn::script::BSP_AirOpsBlock_DeclareLuaProperties, self, {a1}); }
inline s32 PathObject_GetEntity(Word self) { return call<s32>(game::exe::fn::other::BSP_PathObject_GetEntity, self); }
inline s32 WeaponDirector_VisitProperties(Word self, Word a1) { return call<s32>(game::exe::fn::weapons::BSP_WeaponDirector_VisitProperties, self, {a1}); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return call<s32>(game::exe::fn::files::BSP_VehicleUnit_LoadArchiveCommon, self, {a1}); }
}
}
