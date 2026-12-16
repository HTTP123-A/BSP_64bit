// xweapons72adc0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons72adc0_types.h"

namespace game::xweapons72adc0 {
constexpr u32 kTable_NarrativeList = 0xCFE960;   // table of functions
constexpr u32 kTable_ShotCommandBase = 0xCFE2B8;   // table of functions
constexpr u32 kText_DT = 0xCFDF48;   // "DT"
constexpr u32 kText_barrelDelayTime = 0xCFDF1C;   // "barrelDelayTime"
constexpr u32 kText_barrelNum = 0xCFDEB8;   // "barrelNum"
constexpr u32 kText_barrelRecoilVec = 0xCFDF4C;   // "barrelRecoilVec"
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_contFiring = 0xCFDED4;   // "contFiring"
constexpr u32 kText_delay = 0xCF76F8;   // "delay"
constexpr u32 kText_delayGroupCnt = 0xCFDEE0;   // "delayGroupCnt"
constexpr u32 kText_delayGroupIndex = 0xCFDEF0;   // "delayGroupIndex"
constexpr u32 kText_delayGroupSize = 0xCFDF00;   // "delayGroupSize"
constexpr u32 kText_destroyed = 0xCE44D0;   // "destroyed"
constexpr u32 kText_dist = 0xCFD71C;   // "dist"
constexpr u32 kText_distErr = 0xCFD51C;   // "distErr"
constexpr u32 kText_fadeIn = 0xCFE9A8;   // "fadeIn"
constexpr u32 kText_fadeOut = 0xCFE9A0;   // "fadeOut"
constexpr u32 kText_fire = 0xCE6798;   // "fire"
constexpr u32 kText_fireMode = 0xCFDF5C;   // "fireMode"
constexpr u32 kText_fireModeAmmo = 0xCFDF68;   // "fireModeAmmo"
constexpr u32 kText_flak = 0xCFE738;   // "flak"
constexpr u32 kText_genParam = 0xCFDF10;   // "genParam"
constexpr u32 kText_gun = 0xCFDF78;   // "_gun"
constexpr u32 kText_initTime = 0xCFE98C;   // "initTime"
constexpr u32 kText_level = 0xCFE9B8;   // "level"
constexpr u32 kText_loadTime = 0xCFDF2C;   // "loadTime"
constexpr u32 kText_nextFireBarrel = 0xCFDEC4;   // "nextFireBarrel"
constexpr u32 kText_speed = 0xCE6748;   // "speed"
constexpr u32 kText_state = 0xCE7324;   // "state"
constexpr u32 kText_status = 0xCFE998;   // "status"
constexpr u32 kText_text = 0xCF1010;   // "text"
constexpr u32 kText_throwA = 0xCFDF40;   // "throwA"
constexpr u32 kText_throwB = 0xCFDF38;   // "throwB"
constexpr u32 kText_time = 0xCE37A8;   // "time"
constexpr u32 kText_title = 0xCFE9B0;   // "title"
constexpr u32 kText_titleList = 0xCFE980;   // "titleList"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline s32 DeviceEntity_SaveArchive(Word self, Word a1) { return callVia<s32>(k3_0043FEA0, 0x43FEA0, self, {a1}); }
inline Object_15* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_00718870, 0x718870, self, {a1, a2}); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, 0x7293D0, self); }
inline s32 Gun_Destruct(Word self) { return call<s32>(0x72D950, self); }
inline s32 GunClass_CopyMuzzleOffsets(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00732560, 0x732560, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 NarrativeEntry_Destruct(Word self) { return call<s32>(0x733DC0, self); }
inline s32 STL_NarrativeList_Incsize(Word self, Word a1) { return call<s32>(0x7341B0, self, {a1}); }
inline Object_23* NarrativeList_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_23*>(k3_007342B0, 0x7342B0, 0, {a1, a2, a3}); }
inline s32 DamageableClass_BindModelPoints(Word self) { return call<s32>(0x879AD0, self); }
}
}
