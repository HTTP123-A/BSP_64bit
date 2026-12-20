// xai42c1b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai42c1b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai42c1b0e {
namespace {
// 42C1B0
void RandomWander_Retarget(RandomWander* self) {
    const float x_40 = self->field_40;
    const float x_44 = self->field_44;
    if (x_40 != x_44) {
        self->field_28 = exe::Random_UniformFloatRange(0, x_40, x_44);
    }
    else {
        self->field_28 = x_40;
    }
    float x_34 = self->field_34;
    const float x_38 = self->field_38;
    if (x_34 != x_38) x_34 = exe::Random_UniformFloatRange(0, x_34, x_38);
    self->field_24 = 0.0f;
    const float uniformFloatRange = exe::Random_UniformFloatRange(0, 0.5f, 0x40b90fdb);
    const float addWrappedAngle = exe::Math_AddWrappedAngle(self->field_3C, uniformFloatRange);
    self->field_3C = addWrappedAngle;
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(0, 0, 0x40490fdb);
    self->field_C = float(std::sin(double(addWrappedAngle))) * float(std::sin(double(uniformFloatRange2))) * x_34;
    self->field_10 = float(std::cos(double(addWrappedAngle))) * float(std::sin(double(uniformFloatRange2))) * x_34;
    self->field_14 = x_34 * float(std::cos(double(uniformFloatRange2)));
    self->start00 = self->field_18;
    self->field_4 = self->field_1C;
    self->field_8 = self->field_20;
}

// 42C3D0
void Target_AccumulateClampedShake(Target* self, float contribution) {
    self->field_1C0 = contribution + self->field_1C0;
    const float x_1C0 = self->field_1C0;
    const float x_1C8 = self->field_1C8;
    if (x_1C8 > x_1C0) {
        self->field_1C0 = x_1C8;
        return;
    }
    const float x_1C4 = self->field_1C4;
    if (!(x_1C0 > x_1C4)) {
        self->field_1C0 = x_1C0;
        return;
    }
    self->field_1C0 = x_1C4;
}

// 42EDD0
Object_4* function_42EDD0(Object_3* self, Object_4* object) {
    const s32 value_8 = self->field_8;
    const u32 first = at<u32>(self, 4);
    object->field_0.address = 0;
    checked::checkIteratorRange(first, value_8);
    object->field_0.address = addressOf(self);
    object->field_4 = value_8;
    return object;
}

// 42EE00
Object_6* function_42EE00(Object_5* self, Object_6* object) {
    const s32 value_4 = self->field_4;
    const u32 last = at<u32>(self, 8);
    object->field_0.address = 0;
    checked::checkIteratorRange(value_4, last);
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 431FE0
void function_431FE0() {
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

// 438F80
Object_9* construct_borrowed_cstring_key(Object_9* self, s32 arg1) {
    self->field_0 = arg1;
    self->field_4 = 0;
    return self;
}

// 439000
void destroy_cstring_key(Object_10* self) {
    if (self->field_4 != 0) exe::free(self->field_0);
}

// 43A610
bool compare_cstring_key_casefold(s32* self, s32* rightKey) {
    const s32 rightKey2 = *rightKey;
    const s32 value = *self;
    if (value != rightKey2) {
        if (value == 0) return true;
        if (rightKey2 != 0) return exe::stricmp(value, rightKey2) < 0;
    }
    return false;
}

// 4643A0
void FireTargetHolder_Apply(MovieAction* self, Object_12* object) {
    auto* result = callVirtual<WeaponDirector*>(object, 69);
    if (result) exe::WeaponDirector_SetFireTarget(result, self->entity, 1);
}

// 4684F0
UnitReference* UnitReference_Construct(UnitReference* self, Object_15* object) {
    self->field_8 = g_F87574;
    self->field_C = g_F87578;
    self->field_10 = g_F8757C;
    at<u16>(self, 0) = 0;
    self->field_4.address = addressOf(object);
    if (object) {
        self->field_0 = 1;
        self->field_2 = object->field_174;
        self->field_14 = 0.0f;
        return self;
    }
    self->field_0 = addressOf(object);
    self->field_2 = addressOf(object);
    self->field_14 = 0.0f;
    return self;
}

// 4B5510
bool ParticipantSlot_IsActiveAi(ParticipantSlot* self) {
    if (self->field_8 != 0 && self->field_9 != 0 && self->field_A != 0) return true;
    return false;
}

// 4F2B00
bool function_4F2B00(Math* self, s32 arg1, s32 arg2) {
    return exe::Math_BoxMeetsSegment2D(self, &self->field_8, arg1, arg2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::randomWander::retarget), "auto_ai", "RandomWander_Retarget", GAME_MEMBER(RandomWander_Retarget)},
    {EXE_ROW(fn::effect::shakeCamera), "auto_ai", "Target_AccumulateClampedShake", GAME_MEMBER(Target_AccumulateClampedShake)},
    {EXE_ROW(fn::AI::fn_42EDD0), "auto_ai", "function_42EDD0", GAME_MEMBER(function_42EDD0)},
    {EXE_ROW(fn::AI::fn_42EE00), "auto_ai", "function_42EE00", GAME_MEMBER(function_42EE00)},
    {EXE_ROW(fn::AI::fn_431FE0), "auto_ai", "function_431FE0", GAME_STDCALL(function_431FE0)},
    {EXE_ROW(fn::other::construct_borrowed_cstring_key_00438f80), "auto_ai", "construct_borrowed_cstring_key", GAME_MEMBER(construct_borrowed_cstring_key)},
    {EXE_ROW(fn::other::destroy_cstring_key_00439000), "auto_ai", "destroy_cstring_key", GAME_MEMBER(destroy_cstring_key)},
    {EXE_ROW(fn::other::compare_cstring_key_casefold_0043a610), "auto_ai", "compare_cstring_key_casefold", GAME_REGISTERS(compare_cstring_key_casefold)},
    {EXE_ROW(fn::ai::FireTargetHolder_Apply), "auto_ai", "FireTargetHolder_Apply", GAME_MEMBER(FireTargetHolder_Apply)},
    {EXE_ROW(fn::ai::UnitReference_Construct), "auto_ai", "UnitReference_Construct", GAME_MEMBER(UnitReference_Construct)},
    {EXE_ROW(fn::other::BSP_ParticipantSlot_IsActiveAi), "auto_ai", "ParticipantSlot_IsActiveAi", GAME_MEMBER(ParticipantSlot_IsActiveAi)},
    {EXE_ROW(fn::AI::fn_4F2B00), "auto_ai", "function_4F2B00", GAME_MEMBER(function_4F2B00)},
};
extern "C" const x32::Fn k3a_0042C1B0 = GAME_MEMBER(RandomWander_Retarget); extern "C" void k3_0042C1B0(x32::Cpu& c) { k3a_0042C1B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042EDD0 = GAME_MEMBER(function_42EDD0); extern "C" void k3_0042EDD0(x32::Cpu& c) { k3a_0042EDD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042EE00 = GAME_MEMBER(function_42EE00); extern "C" void k3_0042EE00(x32::Cpu& c) { k3a_0042EE00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00431FE0 = GAME_STDCALL(function_431FE0); extern "C" void k3_00431FE0(x32::Cpu& c) { k3a_00431FE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00439000 = GAME_MEMBER(destroy_cstring_key); extern "C" void k3_00439000(x32::Cpu& c) { k3a_00439000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043A610 = GAME_REGISTERS(compare_cstring_key_casefold); extern "C" void k3_0043A610(x32::Cpu& c) { k3a_0043A610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F2B00 = GAME_MEMBER(function_4F2B00); extern "C" void k3_004F2B00(x32::Cpu& c) { k3a_004F2B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00438F80 = GAME_MEMBER(construct_borrowed_cstring_key); extern "C" void k3_00438F80(x32::Cpu& c) { k3a_00438F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B5510 = GAME_MEMBER(ParticipantSlot_IsActiveAi); extern "C" void k3_004B5510(x32::Cpu& c) { k3a_004B5510(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
