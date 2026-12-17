// xweapons72adc0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons72adc0_types.h"

namespace game::xweapons72adc0 {
constexpr u32 kTable_NarrativeList = game::exe::var::rdata::rdata_CFE960;   // table of functions
constexpr u32 kTable_ShotCommandBase = game::exe::var::rdata::rdata_CFE2B8;   // table of functions
constexpr u32 kText_DT = game::exe::var::text::DT;   // "DT"
constexpr u32 kText_barrelDelayTime = game::exe::var::text::barrelDelayTime;   // "barrelDelayTime"
constexpr u32 kText_barrelNum = game::exe::var::text::barrelNum;   // "barrelNum"
constexpr u32 kText_barrelRecoilVec = game::exe::var::text::barrelRecoilVec;   // "barrelRecoilVec"
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_contFiring = game::exe::var::text::contFiring;   // "contFiring"
constexpr u32 kText_delay = game::exe::var::text::delay;   // "delay"
constexpr u32 kText_delayGroupCnt = game::exe::var::text::delayGroupCnt;   // "delayGroupCnt"
constexpr u32 kText_delayGroupIndex = game::exe::var::text::delayGroupIndex;   // "delayGroupIndex"
constexpr u32 kText_delayGroupSize = game::exe::var::text::delayGroupSize;   // "delayGroupSize"
constexpr u32 kText_destroyed = game::exe::var::text::destroyed;   // "destroyed"
constexpr u32 kText_dist = game::exe::var::text::dist;   // "dist"
constexpr u32 kText_distErr = game::exe::var::text::distErr;   // "distErr"
constexpr u32 kText_fadeIn = game::exe::var::text::fadeIn;   // "fadeIn"
constexpr u32 kText_fadeOut = game::exe::var::text::fadeOut;   // "fadeOut"
constexpr u32 kText_fire = game::exe::var::text::fire;   // "fire"
constexpr u32 kText_fireMode = game::exe::var::text::fireMode;   // "fireMode"
constexpr u32 kText_fireModeAmmo = game::exe::var::text::fireModeAmmo;   // "fireModeAmmo"
constexpr u32 kText_flak = game::exe::var::text::flak;   // "flak"
constexpr u32 kText_genParam = game::exe::var::text::genParam;   // "genParam"
constexpr u32 kText_gun = game::exe::var::text::gun_CFDF78;   // "_gun"
constexpr u32 kText_initTime = game::exe::var::text::initTime;   // "initTime"
constexpr u32 kText_level = game::exe::var::text::level;   // "level"
constexpr u32 kText_loadTime = game::exe::var::text::loadTime;   // "loadTime"
constexpr u32 kText_nextFireBarrel = game::exe::var::text::nextFireBarrel;   // "nextFireBarrel"
constexpr u32 kText_speed = game::exe::var::text::speed;   // "speed"
constexpr u32 kText_state = game::exe::var::text::state;   // "state"
constexpr u32 kText_status = game::exe::var::text::status;   // "status"
constexpr u32 kText_text = game::exe::var::text::text;   // "text"
constexpr u32 kText_throwA = game::exe::var::text::throwA;   // "throwA"
constexpr u32 kText_throwB = game::exe::var::text::throwB;   // "throwB"
constexpr u32 kText_time = game::exe::var::text::time;   // "time"
constexpr u32 kText_title = game::exe::var::text::title;   // "title"
constexpr u32 kText_titleList = game::exe::var::text::titleList;   // "titleList"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return callVia<s32>(k3_004215D0, game::exe::fn::effect::appendMuzzle, self, {a1}); }
inline s32 DeviceEntity_SaveArchive(Word self, Word a1) { return callVia<s32>(k3_0043FEA0, game::exe::fn::files::BSP_DeviceEntity_SaveArchive, self, {a1}); }
inline Object_15* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_00718870, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, self, {a1, a2}); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, game::exe::fn::other::BSP_TickSubnodeOwner_DestructBase, self); }
inline s32 Gun_Destruct(Word self) { return callVia<s32>(k3_0072D950, game::exe::fn::weapons::BSP_Gun_Destruct, self); }
inline s32 GunClass_CopyMuzzleOffsets(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00732560, game::exe::fn::weapons::BSP_GunClass_CopyMuzzleOffsets, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 NarrativeEntry_Destruct(Word self) { return callVia<s32>(k3_00733DC0, game::exe::fn::other::BSP_NarrativeEntry_Destruct, self); }
inline s32 STL_NarrativeList_Incsize(Word self, Word a1) { return callVia<s32>(k3_007341B0, game::exe::fn::other::STL_NarrativeList_Incsize_007341b0, self, {a1}); }
inline Object_23* NarrativeList_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_23*>(k3_007342B0, game::exe::fn::other::BSP_NarrativeList_BuyNode, 0, {a1, a2, a3}); }
inline s32 DamageableClass_BindModelPoints(Word self) { return callVia<s32>(k3_00879AD0, game::exe::fn::models::BSP_DamageableClass_BindModelPoints_00879ad0, self); }
}
}
