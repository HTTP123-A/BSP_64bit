// xmission5942a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission5942a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission5942a0e {
namespace {
// 5942A0
void MissionScorePair_Destroy(MissionScorePair* self) {
    exe::MissionScoreRecord_Destruct(&self->field_8);
    as<String>(self)->destroy();
}

// 594340
MissionScorePair* MissionScorePair_CopyConstruct(MissionScorePair* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* object = as<Object_4>(advance(string, 8));
    auto* missionScoreRecord = &self->field_8;
    exe::MissionScoreRecord_Assign(missionScoreRecord, object);
    missionScoreRecord->field_284 = object->field_284;
    return self;
}

// 5943D0
MissionScorePair* MissionScorePair_Construct(MissionScorePair* self, String* string, Object_4* object) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* missionScoreRecord = &self->field_8;
    exe::MissionScoreRecord_Assign(missionScoreRecord, object);
    missionScoreRecord->field_284 = object->field_284;
    return self;
}

// 5BCAB0
void function_5BCAB0(Object_5* self) {
    self->field_168 = 0;
}

// 5C27E0
bool MissionRecord_SideIndex(MissionRecord* self) {
    return self->sides == 0;
}

// 5C2F70
u8 MissionRecord_IsCompleted(MissionRecord* self) {
    return exe::MissionProgress_IsCompleted(g_E188A8->missionProgress_6B4, self);
}

// 5C4BE0
MissionSideBlock* MissionSideBlock_Construct(MissionSideBlock* self) {
    self->enabled = 0;
    self->briefingKey.length = 0;
    self->briefingKey.characters.address = 0;
    self->objectivesA.field_4 = 0;
    self->objectivesA.field_8 = 0;
    self->objectivesA.field_C = 0;
    self->objectivesB.field_4 = 0;
    self->objectivesB.field_8 = 0;
    self->objectivesB.field_C = 0;
    self->field_34.field_4 = 0;
    self->field_34.field_8 = 0;
    self->field_34.field_C = 0;
    self->field_44.field_4 = 0;
    self->field_44.field_8 = 0;
    self->field_44.field_C = 0;
    self->field_54.field_4 = 0;
    self->field_54.field_8 = 0;
    self->field_54.field_C = 0;
    self->loadingText.field_4 = 0;
    self->loadingText.field_8 = 0;
    self->loadingText.field_C = 0;
    self->field_74.field_4 = 0;
    self->field_74.field_8 = 0;
    self->field_74.field_C = 0;
    self->field_84.field_4 = 0;
    self->field_84.field_8 = 0;
    self->field_84.field_C = 0;
    self->field_94.field_4 = 0;
    self->field_94.field_8 = 0;
    self->field_94.field_C = 0;
    self->field_A4.field_4 = 0;
    self->field_A4.field_8 = 0;
    self->field_A4.field_C = 0;
    self->field_B4.field_4 = 0;
    self->field_B4.field_8 = 0;
    self->field_B4.field_C = 0;
    self->field_C4.field_4 = 0;
    self->field_C4.field_8 = 0;
    self->field_C4.field_C = 0;
    self->field_D4.field_4 = 0;
    self->field_D4.field_8 = 0;
    self->field_D4.field_C = 0;
    self->field_E4.field_4 = 0;
    self->field_E4.field_8 = 0;
    self->field_E4.field_C = 0;
    self->field_F4.field_4 = 0;
    self->field_F4.field_8 = 0;
    self->field_F4.field_C = 0;
    self->field_104.field_4 = 0;
    self->field_104.field_8 = 0;
    self->field_104.field_C = 0;
    self->field_114.field_4 = 0;
    self->field_114.field_8 = 0;
    self->field_114.field_C = 0;
    self->field_124.field_4 = 0;
    self->field_124.field_8 = 0;
    self->field_124.field_C = 0;
    self->field_134.field_4 = 0;
    self->field_134.field_8 = 0;
    self->field_134.field_C = 0;
    self->field_144.field_4 = 0;
    self->field_144.field_8 = 0;
    self->field_144.field_C = 0;
    return self;
}

// 5C4D40
// to polish: long
void MissionSideBlock_Destruct(MissionSideBlock* self) {
    const s32 value_4 = self->field_144.field_4;
    auto* object = &self->field_144;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_42 = self->field_134.field_4;
    auto* object2 = &self->field_134;
    if (value_42 != 0) {
        exe::STL_NativeStringRange_Destroy(value_42, object2->field_8, object2, self);
        exe::free(object2->field_4);
    }
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    const s32 value_43 = self->field_124.field_4;
    auto* object3 = &self->field_124;
    if (value_43 != 0) {
        exe::STL_NativeStringRange_Destroy(value_43, object3->field_8, object3, self);
        exe::free(object3->field_4);
    }
    object3->field_4 = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    const s32 value_44 = self->field_114.field_4;
    auto* object4 = &self->field_114;
    if (value_44 != 0) {
        exe::STL_NativeStringRange_Destroy(value_44, object4->field_8, object4, self);
        exe::free(object4->field_4);
    }
    object4->field_4 = 0;
    object4->field_8 = 0;
    object4->field_C = 0;
    const s32 value_45 = self->field_104.field_4;
    auto* object5 = &self->field_104;
    if (value_45 != 0) {
        exe::STL_NativeStringRange_Destroy(value_45, object5->field_8, object5, self);
        exe::free(object5->field_4);
    }
    object5->field_4 = 0;
    object5->field_8 = 0;
    object5->field_C = 0;
    const s32 value_46 = self->field_F4.field_4;
    auto* object6 = &self->field_F4;
    if (value_46 != 0) {
        exe::STL_NativeStringRange_Destroy(value_46, object6->field_8, object6, self);
        exe::free(object6->field_4);
    }
    object6->field_4 = 0;
    object6->field_8 = 0;
    object6->field_C = 0;
    const s32 value_47 = self->field_E4.field_4;
    auto* object7 = &self->field_E4;
    if (value_47 != 0) {
        exe::STL_NativeStringRange_Destroy(value_47, object7->field_8, object7, self);
        exe::free(object7->field_4);
    }
    object7->field_4 = 0;
    object7->field_8 = 0;
    object7->field_C = 0;
    const s32 value_48 = self->field_D4.field_4;
    auto* object8 = &self->field_D4;
    if (value_48 != 0) {
        exe::STL_NativeStringRange_Destroy(value_48, object8->field_8, object8, self);
        exe::free(object8->field_4);
    }
    object8->field_4 = 0;
    object8->field_8 = 0;
    object8->field_C = 0;
    const s32 value_49 = self->field_C4.field_4;
    auto* object9 = &self->field_C4;
    if (value_49 != 0) {
        exe::STL_NativeStringRange_Destroy(value_49, object9->field_8, object9, self);
        exe::free(object9->field_4);
    }
    object9->field_4 = 0;
    object9->field_8 = 0;
    object9->field_C = 0;
    const s32 value_410 = self->field_B4.field_4;
    auto* object10 = &self->field_B4;
    if (value_410 != 0) {
        exe::STL_NativeStringRange_Destroy(value_410, object10->field_8, object10, self);
        exe::free(object10->field_4);
    }
    object10->field_4 = 0;
    object10->field_8 = 0;
    object10->field_C = 0;
    const s32 value_411 = self->field_A4.field_4;
    auto* object11 = &self->field_A4;
    if (value_411 != 0) {
        exe::STL_NativeStringRange_Destroy(value_411, object11->field_8, object11, self);
        exe::free(object11->field_4);
    }
    object11->field_4 = 0;
    object11->field_8 = 0;
    object11->field_C = 0;
    const s32 value_412 = self->field_94.field_4;
    auto* object12 = &self->field_94;
    if (value_412 != 0) {
        exe::STL_NativeStringRange_Destroy(value_412, object12->field_8, object12, self);
        exe::free(object12->field_4);
    }
    object12->field_4 = 0;
    object12->field_8 = 0;
    object12->field_C = 0;
    const s32 value_413 = self->field_84.field_4;
    auto* object13 = &self->field_84;
    if (value_413 != 0) {
        exe::STL_NativeStringRange_Destroy(value_413, object13->field_8, object13, self);
        exe::free(object13->field_4);
    }
    object13->field_4 = 0;
    object13->field_8 = 0;
    object13->field_C = 0;
    const s32 value_414 = self->field_74.field_4;
    auto* object14 = &self->field_74;
    if (value_414 != 0) {
        exe::STL_NativeStringRange_Destroy(value_414, object14->field_8, object14, self);
        exe::free(object14->field_4);
    }
    object14->field_4 = 0;
    object14->field_8 = 0;
    object14->field_C = 0;
    const s32 value_415 = self->loadingText.field_4;
    auto* object15 = &self->loadingText;
    if (value_415 != 0) {
        exe::STL_NativeStringRange_Destroy(value_415, object15->field_8, object15, self);
        exe::free(object15->field_4);
    }
    object15->field_4 = 0;
    object15->field_8 = 0;
    object15->field_C = 0;
    const s32 value_416 = self->field_54.field_4;
    auto* object16 = &self->field_54;
    if (value_416 != 0) {
        exe::STL_NativeStringRange_Destroy(value_416, object16->field_8, object16, self);
        exe::free(object16->field_4);
    }
    object16->field_4 = 0;
    object16->field_8 = 0;
    object16->field_C = 0;
    const s32 value_417 = self->field_44.field_4;
    auto* object17 = &self->field_44;
    if (value_417 != 0) {
        exe::STL_NativeStringRange_Destroy(value_417, object17->field_8, object17, self);
        exe::free(object17->field_4);
    }
    object17->field_4 = 0;
    object17->field_8 = 0;
    object17->field_C = 0;
    const s32 value_418 = self->field_34.field_4;
    auto* object18 = &self->field_34;
    if (value_418 != 0) {
        exe::STL_NativeStringRange_Destroy(value_418, object18->field_8, object18, self);
        exe::free(object18->field_4);
    }
    object18->field_4 = 0;
    object18->field_8 = 0;
    object18->field_C = 0;
    const s32 value_419 = self->objectivesB.field_4;
    auto* object19 = &self->objectivesB;
    if (value_419 != 0) {
        exe::STL_NativeStringRange_Destroy(value_419, object19->field_8, object19, self);
        exe::free(object19->field_4);
    }
    object19->field_4 = 0;
    object19->field_8 = 0;
    object19->field_C = 0;
    const s32 value_420 = self->objectivesA.field_4;
    auto* object20 = &self->objectivesA;
    if (value_420 != 0) {
        exe::STL_NativeStringRange_Destroy(value_420, object20->field_8, object20, self);
        exe::free(object20->field_4);
    }
    object20->field_4 = 0;
    object20->field_8 = 0;
    object20->field_C = 0;
    self->briefingKey.destroy();
}

// 5C51F0
MissionSideBlock* MissionSideBlock_CopyConstruct(MissionSideBlock* self, Object_29* object) {
    auto* string = &self->briefingKey;
    auto* string2 = as<String>(advance(object, 4));
    self->enabled = object->field_0;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->objectivesA, &object->field_14);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->objectivesB, &object->field_24);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_34, &object->field_34);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_44, &object->field_44);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_54, &object->field_54);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->loadingText, &object->field_64);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_74, &object->field_74);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_84, &object->field_84);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_94, &object->field_94);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_A4, &object->field_A4);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_B4, &object->field_B4);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_C4, &object->field_C4);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_D4, &object->field_D4);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_E4, &object->field_E4);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_F4, &object->field_F4);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_104, &object->field_104);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_114, &object->field_114);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_124, &object->field_124);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_134, &object->field_134);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_144, &object->field_144);
    return self;
}

// 5C5470
MissionRecordHeader* MissionRecordHeader_Assign(MissionRecordHeader* self, Object_32* object) {
    auto* string = as<String>(advance(object, 4));
    auto* string2 = &self->field_4;
    self->field_0 = object->field_0;
    string2->assign(*string);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    exe::StringVector_Assign(&self->field_14, &object->field_14);
    exe::StringVector_Assign(&self->field_24, &object->field_24);
    exe::StringVector_Assign(&self->field_34, &object->field_34);
    exe::StringVector_Assign(&self->field_44, &object->field_44);
    exe::StringVector_Assign(&self->field_54, &object->field_54);
    exe::StringVector_Assign(&self->field_64, &object->field_64);
    exe::StringVector_Assign(&self->field_74, &object->field_74);
    exe::StringVector_Assign(&self->field_84, &object->field_84);
    exe::StringVector_Assign(&self->field_94, &object->field_94);
    exe::StringVector_Assign(&self->field_A4, &object->field_A4);
    exe::StringVector_Assign(&self->field_B4, &object->field_B4);
    exe::StringVector_Assign(&self->field_C4, &object->field_C4);
    exe::StringVector_Assign(&self->field_D4, &object->field_D4);
    exe::StringVector_Assign(&self->field_E4, &object->field_E4);
    exe::StringVector_Assign(&self->field_F4, &object->field_F4);
    exe::StringVector_Assign(&self->field_104, &object->field_104);
    exe::StringVector_Assign(&self->field_114, &object->field_114);
    exe::StringVector_Assign(&self->field_124, &object->field_124);
    exe::StringVector_Assign(&self->field_134, &object->field_134);
    exe::StringVector_Assign(&self->field_144, &object->field_144);
    return self;
}

// 5C5CD0
Object_34* function_5C5CD0(s32 arg1, s32 arg2, s32 arg3, Object_33* object, s32 arg5) {
    auto* allocate2 = as<Object_34>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_5C4A40(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionScorePair_Destroy), "auto_mission", "MissionScorePair_Destroy", GAME_MEMBER(MissionScorePair_Destroy)},
    {EXE_ROW(fn::mission::MissionScorePair_CopyConstruct), "auto_mission", "MissionScorePair_CopyConstruct", GAME_MEMBER(MissionScorePair_CopyConstruct)},
    {EXE_ROW(fn::mission::MissionScorePair_Construct), "auto_mission", "MissionScorePair_Construct", GAME_MEMBER(MissionScorePair_Construct)},
    {EXE_ROW(fn::menu::hideCountdown), "auto_mission", "function_5BCAB0", GAME_MEMBER(function_5BCAB0)},
    {EXE_ROW(fn::script::BSP_MissionRecord_SideIndex), "auto_mission", "MissionRecord_SideIndex", GAME_MEMBER(MissionRecord_SideIndex)},
    {EXE_ROW(fn::script::BSP_MissionRecord_IsCompleted), "auto_mission", "MissionRecord_IsCompleted", GAME_MEMBER(MissionRecord_IsCompleted)},
    {EXE_ROW(fn::script::BSP_MissionSideBlock_Construct), "auto_mission", "MissionSideBlock_Construct", GAME_MEMBER(MissionSideBlock_Construct)},
    {EXE_ROW(fn::script::BSP_MissionSideBlock_Destruct), "auto_mission", "MissionSideBlock_Destruct", GAME_MEMBER(MissionSideBlock_Destruct)},
    {EXE_ROW(fn::script::BSP_MissionSideBlock_CopyConstruct), "auto_mission", "MissionSideBlock_CopyConstruct", GAME_MEMBER(MissionSideBlock_CopyConstruct)},
    {EXE_ROW(fn::script::BSP_MissionRecordHeader_Assign), "auto_mission", "MissionRecordHeader_Assign", GAME_MEMBER(MissionRecordHeader_Assign)},
    {EXE_ROW(fn::mission::function_5C5CD0), "auto_mission", "function_5C5CD0", GAME_STDCALL(function_5C5CD0)},
};
extern "C" const x32::Fn k3a_005C2F70 = GAME_MEMBER(MissionRecord_IsCompleted); extern "C" void k3_005C2F70(x32::Cpu& c) { k3a_005C2F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005942A0 = GAME_MEMBER(MissionScorePair_Destroy); extern "C" void k3_005942A0(x32::Cpu& c) { k3a_005942A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C5470 = GAME_MEMBER(MissionRecordHeader_Assign); extern "C" void k3_005C5470(x32::Cpu& c) { k3a_005C5470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005BCAB0 = GAME_MEMBER(function_5BCAB0); extern "C" void k3_005BCAB0(x32::Cpu& c) { k3a_005BCAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C27E0 = GAME_MEMBER(MissionRecord_SideIndex); extern "C" void k3_005C27E0(x32::Cpu& c) { k3a_005C27E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
