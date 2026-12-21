// xshared6d1db0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6d1db0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared6d1db0e {
namespace {
// 6D1DB0
AirField* function_6D1DB0(AirField* self, u32 arg1) {
    auto* airField = advance(self, -16);
    exe::AirField_Destruct(airField);
    if (arg1 & 1) exe::free(airField);
    return airField;
}

// 6D1EB0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_6D1EB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 0x38C);
    eax = memory<u32>(eax);
    ecx += 0x38Cu;
    { leaveTo(c, entry, eax); return; }
}

// 6D1F30
s32 Unit_GetClassTypeName(Battleship* self) {
    return self->field_538->field_54;
}

// 6D1F40
u8 Unit_VSlot1E4_GlobalFlag() {
    return g_E17BF2;
}

// 6D1FB0
s32 unit_class(DummyTargetVehicle* self) {
    return self->field_C4;
}

// 6D1FC0
s32 UnitTickElement_CommitStepPose(AirField* self) {
    // the pose without a jump of another machine (+1C8, +1D0) is the pose itself since N1: the game has no multiplayer
    return exe::Matrix_Copy4x4X87(&self->field_364, advance(self, -668));
}

// 6D2FA0
s32 Unit_VSlot1C0_Get6F4Field(DummyTargetVehicle* self) {
    auto* child_6F4 = self->field_6F4.get();
    if (!child_6F4) return 0;
    return child_6F4->field_160->field_C;
}

// 6D37A0
AirFieldLockSingleton* function_6D37A0(AirFieldLockSingleton* self, u32 arg1) {
    self->field_0 = kTable_AirFieldLockSingleton;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_E19954 = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6D43C0
SessionMessage* function_6D43C0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage;
    const s32 direction = self->direction;
    if (direction != 0) exe::free_BF65AC(direction);
    self->direction = 0;
    self->entries = 0;
    self->field_24 = 0;
    const s32 source = self->source;
    if (source != 0) exe::free_BF65AC(source);
    self->source = 0;
    self->kind = 0;
    self->sender = 0;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6D60B0
void air_field_send_create(AirField* self, s32 arg1) {
    auto* child_7AC = self->field_7AC.get();
    const s32 value = !child_7AC ? 0 : child_7AC->field_B4;
    const float x = !child_7AC ? 0.0f : child_7AC->field_B0;
    struct { SessionMessage part; u8 rest[288]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::Entity_SendMessageToPeer(self, arg1, exe::SessionMessage_AIRFIELD_CREATE_Construct(&sessionMessage, self, x, value));
    exe::SessionMessage_AIRFIELD_CREATE_Destruct(&sessionMessage);
}

// 6D8BC0
void MarkerClass_Destroy(MarkerClass* self) {
    self->field_0 = kTable_MarkerClass;
    auto* child_14 = self->field_14.get();
    if (child_14) {
        letGo(child_14);
        self->field_14.address = 0;
    }
    self->field_C.destroy();
    self->field_4.destroy();
}

// 6DD140
void function_6DD140(s32 value, Object_15* object) {
    u32 local[2]{};
    if (object->field_1D == 0) {
        for (;;) {
            exe::function_6DD140(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::function_6DB970(object2, local, object2, *child_4, object2, child_4);
            exe::free_BF65AC(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free_BF65AC(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_6D1DB0), "auto_mixed", "function_6D1DB0", GAME_MEMBER(function_6D1DB0)},
    {s32(game::exe::fn::other::BSP_Unit_SetSkillLevel_Forward), "auto_mixed", "Unit_SetSkillLevel_Forward", enter_6D1EB0},
    {EXE_ROW(fn::mixed::Unit_GetClassTypeName), "auto_mixed", "Unit_GetClassTypeName", GAME_MEMBER(Unit_GetClassTypeName)},
    {EXE_ROW(fn::mixed::Unit_VSlot1E4_GlobalFlag), "auto_mixed", "Unit_VSlot1E4_GlobalFlag", GAME_STDCALL(Unit_VSlot1E4_GlobalFlag)},
    {EXE_ROW(fn::mixed::unit_class), "auto_mixed", "unit_class", GAME_MEMBER(unit_class)},
    {EXE_ROW(fn::mixed::UnitTickElement_CommitStepPose), "auto_mixed", "UnitTickElement_CommitStepPose", GAME_MEMBER(UnitTickElement_CommitStepPose)},
    {EXE_ROW(fn::mixed::Unit_VSlot1C0_Get6F4Field), "auto_mixed", "Unit_VSlot1C0_Get6F4Field", GAME_MEMBER(Unit_VSlot1C0_Get6F4Field)},
    {EXE_ROW(fn::mixed::function_6D37A0), "auto_mixed", "function_6D37A0", GAME_MEMBER(function_6D37A0)},
    {EXE_ROW(fn::mixed::function_6D43C0), "auto_mixed", "function_6D43C0", GAME_MEMBER(function_6D43C0)},
    {EXE_ROW(fn::mixed::air_field_send_create), "auto_mixed", "air_field_send_create", GAME_MEMBER(air_field_send_create)},
    {EXE_ROW(fn::mixed::MarkerClass_Destroy), "auto_mixed", "MarkerClass_Destroy", GAME_MEMBER(MarkerClass_Destroy)},
    {EXE_ROW(fn::shared::fn_6DD140), "auto_mixed", "function_6DD140", GAME_MEMBER(function_6DD140)},
};
extern "C" const x32::Fn k3a_006DD140 = GAME_MEMBER(function_6DD140); extern "C" void k3_006DD140(x32::Cpu& c) { k3a_006DD140(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
