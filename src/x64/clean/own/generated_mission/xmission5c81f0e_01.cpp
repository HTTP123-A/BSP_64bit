// xmission5c81f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission5c81f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission5c81f0e {
namespace {
// 5C89B0
MissionRecord* MissionRecord_Construct_Provisional(MissionRecord* self) {
    self->playTime = 0;
    self->completed = 0;
    self->ranking.length = 0;
    self->ranking.characters.address = 0;
    self->difficulty.length = 0;
    self->difficulty.characters.address = 0;
    self->field_18.length = 0;
    self->field_18.characters.address = 0;
    self->scene.length = 0;
    self->scene.characters.address = 0;
    self->field_28.length = 0;
    self->field_28.characters.address = 0;
    self->mission.length = 0;
    self->mission.characters.address = 0;
    self->ship.length = 0;
    self->ship.characters.address = 0;
    self->command.length = 0;
    self->command.characters.address = 0;
    self->total.length = 0;
    self->total.characters.address = 0;
    self->field_50.length = 0;
    self->field_50.characters.address = 0;
    self->actionPoints.length = 0;
    self->actionPoints.characters.address = 0;
    self->unlockRequirements.field_4 = 0;
    self->unlockRequirements.field_8 = 0;
    self->unlockRequirements.field_C = 0;
    self->field_8C = 0;
    self->field_90 = 0;
    self->missionMedals = 0;
    self->field_98.length = 0;
    self->field_98.characters.address = 0;
    self->field_A0.address = 0;
    self->field_A4 = 0.0f;
    self->field_A8 = 0.0f;
    self->field_AC = 1.0f;
    self->field_B0 = 1.0f;
    exe::function_BF7CD1(&self->sides, 340, 2, kFunction_MissionSideBlock_Construct, kFunction_MissionSideBlock_Destruct);
    auto* object = &self->field_428;
    auto* result = exe::function_56A710();
    object->field_4.address = addressOf(result);
    result->field_1D = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 5C8AE0
void MissionRecord_Destroy_Provisional(MissionRecord* self) {
    auto* child_4 = self->field_428.field_4.get();
    auto* object = &self->field_428;
    u32 local[2]{};
    exe::function_576740(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    exe::destroyArray(&self->sides, 340, 2, kFunction_MissionSideBlock_Destruct);
    auto* child_A0 = self->field_A0.get();
    if (child_A0) {
        letGo(child_A0);
        self->field_A0.address = 0;
    }
    self->field_98.destroy();
    const s32 value_8C = self->field_8C;
    if (value_8C != 0) exe::free(value_8C);
    auto* object2 = &self->unlockRequirements;
    self->field_8C = 0;
    self->field_90 = 0;
    self->missionMedals = 0;
    const s32 value_4 = object2->field_4;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object2->field_8, object2, self);
        exe::free(object2->field_4);
    }
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    self->actionPoints.destroy();
    self->field_50.destroy();
    self->total.destroy();
    self->command.destroy();
    self->ship.destroy();
    self->mission.destroy();
    self->field_28.destroy();
    self->scene.destroy();
    self->field_18.destroy();
    self->difficulty.destroy();
    self->ranking.destroy();
    as<String>(self)->destroy();
}

// 5CF3D0
// to polish: 2 places without a name
void WarningManager_PostLossChatLine(WarningManager* self, s32 extra, s32 arg1, s32 arg2) {
    if (!self) {
        auto* object = advance(&self->field_4, 1);
        exe::Session_PostSystemChatLine(&object->field_4, object, extra, arg1, arg2);
        return;
    }
    if (self == pointer<WarningManager>(0x1)) {
        auto* object2 = &self->field_4;
        exe::Session_PostSystemChatLine(advance(&object2->field_4, 1), object2, extra, arg1, arg2);
    }
}

// 5D5130
s32 Game_GetLocalSlotRecord(Game* self) {
    const s32 localPlayer = self->localPlayer;
    if (localPlayer >= 0 && localPlayer <= 7) return at<s32>(self, localPlayer * 4 + 6348);
    return 0;
}

// 5F9A50
CommandWithTarget* CommandWithTarget_Clear(CommandWithTarget* self) {
    self->field_0 = 0;
    self->field_C = g_F87574;
    self->field_10 = g_F87578;
    self->field_14 = g_F8757C;
    self->field_4 = 0;
    self->field_8 = 0;
    part<u8>(self->field_4, 0) = 0;
    self->field_6 = 0;
    self->field_18 = 0.0f;
    return self;
}

// 5FD610
void PromptResult_QuitMission(PromptResult* self) {
    if (self == pointer<PromptResult>(0x1)) {
        auto* child_A8 = g_E198C4->field_A8.get();
        if (child_A8->field_4 != 0) callVirtual(child_A8, 7);
        exe::Game_EndScene(g_E188A8, 1);
        exe::HudPauseScreen_Resume(g_E198C4->hudPauseScreen_D8);
    }
}

// 623F30
void function_623F30() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 65D070
void SpawnRequest_OrderMembers(SpawnRequest* self, u32, Ref<Entity>* to, s32 arg3, u32) {
    u32 value = 0u;
    CommandTarget commandTarget{};
    while (to && value < u32(arg3 - s32(addressOf(to)) >> 2)) {
        auto* observer_14 = self->field_208.observer_14.get();
        auto* to2 = to[s32(value)].get();
        if (observer_14) {
            if (observer_14->field_54 == to2->side) {
                if (callVirtual<bool>(observer_14, 23, {6})) {
                    auto* observer_142 = self->field_208.observer_14.get();
                    commandTarget.place = g_F87574;
                    commandTarget.field_C = g_F87578;
                    commandTarget.field_10 = g_F8757C;
                    at<u16>(&commandTarget, 0) = 0;
                    commandTarget.unit.address = addressOf(observer_142);
                    s32 value_174{};
                    if (!observer_142) {
                        commandTarget.isUnit = 0;
                        value_174 = 0;
                    }
                    else {
                        commandTarget.isUnit = 1;
                        value_174 = observer_142->field_174;
                    }
                    commandTarget.unitId = u16(value_174);
                    commandTarget.radius = 0.0f;
                    exe::Entity_IssueCommand(to2, game::exe::var::ai::moveOrder, &commandTarget, 1);
                    ++value;
                    continue;
                }
            }
            else if (observer_14->field_54 != to2->side && ((!callVirtual<bool>(observer_14, 23, {15}) && !callVirtual<bool>(self->field_208.observer_14.get(), 23, {8})) || (callVirtual<bool>(self->field_208.observer_14.get(), 23, {15}) && callVirtual<bool>(to2, 23 /* IsKindOf */, {19})))) {
                exe::Entity_IssueCommand(to2, game::exe::var::attackMoveOrder, exe::CommandTarget_FromEntity(&commandTarget, self->field_208.observer_14, 0), 1);
            }
        }
        ++value;
    }
    auto* observer_143 = self->field_208.observer_14.get();
    auto* object = &self->field_208;
    if (observer_143) {
        exe::Observer_UnregisterPair(observer_143, object);
        object->observer_14.address = 0;
    }
    if (to) exe::free(to);
}

// 660540
IntStringIntRecord* IntStringIntRecord_CopyConstruct(IntStringIntRecord* self, Object_24* source) {
    auto* string = &self->field_4;
    auto* string2 = as<String>(advance(source, 4));
    self->field_0 = source->field_0;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_C = source->field_C;
    return self;
}

// 66AFA0
Object_25* function_66AFA0(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_25>(allocate(28u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    exe::STL_allocator_construct(&allocate2->field_8, arg3);
    return allocate2;
}

// ---- functions whose arguments come in registers
void enter_5CF3D0(Cpu& c) { enterPrivate(c, 2, [&] { return WarningManager_PostLossChatLine(incoming<WarningManager*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionRecord_Construct_Provisional), "auto_mission", "MissionRecord_Construct_Provisional", GAME_MEMBER(MissionRecord_Construct_Provisional)},
    {EXE_ROW(fn::script::BSP_MissionRecord_Destroy_Provisional), "auto_mission", "MissionRecord_Destroy_Provisional", GAME_MEMBER(MissionRecord_Destroy_Provisional)},
    {s32(game::exe::fn::other::BSP_WarningManager_PostLossChatLine), "auto_mission", "WarningManager_PostLossChatLine", enter_5CF3D0},
    {EXE_ROW(fn::other::BSP_Game_GetLocalSlotRecord), "auto_mission", "Game_GetLocalSlotRecord", GAME_MEMBER(Game_GetLocalSlotRecord)},
    {EXE_ROW(fn::mission::CommandWithTarget_Clear), "auto_mission", "CommandWithTarget_Clear", GAME_MEMBER(CommandWithTarget_Clear)},
    {EXE_ROW(fn::script::BSP_PromptResult_QuitMission), "auto_mission", "PromptResult_QuitMission", GAME_MEMBER(PromptResult_QuitMission)},
    {EXE_ROW(fn::mission::fn_623F30), "auto_mission", "function_623F30", GAME_STDCALL(function_623F30)},
    {EXE_ROW(fn::other::BSP_SpawnRequest_OrderMembers), "auto_mission", "SpawnRequest_OrderMembers", GAME_MEMBER(SpawnRequest_OrderMembers)},
    {EXE_ROW(fn::other::BSP_IntStringIntRecord_CopyConstruct_00660540), "auto_mission", "IntStringIntRecord_CopyConstruct", GAME_MEMBER(IntStringIntRecord_CopyConstruct)},
    {EXE_ROW(fn::mission::fn_66AFA0), "auto_mission", "function_66AFA0", GAME_STDCALL(function_66AFA0)},
};
extern "C" const x32::Fn k3a_005C8AE0 = GAME_MEMBER(MissionRecord_Destroy_Provisional); extern "C" void k3_005C8AE0(x32::Cpu& c) { k3a_005C8AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C89B0 = GAME_MEMBER(MissionRecord_Construct_Provisional); extern "C" void k3_005C89B0(x32::Cpu& c) { k3a_005C89B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00623F30 = GAME_STDCALL(function_623F30); extern "C" void k3_00623F30(x32::Cpu& c) { k3a_00623F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065D070 = GAME_MEMBER(SpawnRequest_OrderMembers); extern "C" void k3_0065D070(x32::Cpu& c) { k3a_0065D070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00660540 = GAME_MEMBER(IntStringIntRecord_CopyConstruct); extern "C" void k3_00660540(x32::Cpu& c) { k3a_00660540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0066AFA0 = GAME_STDCALL(function_66AFA0); extern "C" void k3_0066AFA0(x32::Cpu& c) { k3a_0066AFA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5130 = GAME_MEMBER(Game_GetLocalSlotRecord); extern "C" void k3_005D5130(x32::Cpu& c) { k3a_005D5130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005CF3D0 = &::game::xmission5c81f0e::enter_5CF3D0; extern "C" void k3_005CF3D0(x32::Cpu& c) { k3a_005CF3D0(c); }   // K3 direct target (batch 6: adapter of this module)
