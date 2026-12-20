// xweapons6ea240_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xweapons6ea240_calls.h"

namespace game::xweapons6ea240 {
namespace {
// 6EA240
s32 bullet_class_unavailable_aux(u32) {
    return 0;
}

// 6EB060
float Weapon_HitProbabilityForRange(Weapon* self, float x1, float x2) {
    const float x_60 = self->field_60;
    if (x1 >= x_60) return 0.0f;
    const s32 value_8 = self->field_8;
    const float x = x1 / x_60;
    if (value_8 == 4 || value_8 == 5 || value_8 == 6 || value_8 == 7) {
        return exe::GameSettings_WeaponHitAccuracy(exe::GameSettings_GetSingleton(self), 3, x2, x);
    }
    if (value_8 == 10) return exe::GameSettings_WeaponHitAccuracy(exe::GameSettings_GetSingleton(self), 7, x2, x);
    if (value_8 == 11 || value_8 == 19) return exe::GameSettings_WeaponHitAccuracy(exe::GameSettings_GetSingleton(self), 8, x2, x);
    if (value_8 != 1 && value_8 != 2 && value_8 != 3 && value_8 != 16) return 1.0f;
    return exe::GameSettings_WeaponHitAccuracy(exe::GameSettings_GetSingleton(self), 1, x2, x);
}

// 6EB1F0
UnitVehicleBase* function_6EB1F0(Cargo* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -16));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free(unitVehicleBase);
    return unitVehicleBase;
}

// 6EB200
UnitVehicleBase* function_6EB200(Cargo* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -36));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free(unitVehicleBase);
    return unitVehicleBase;
}

// 6EB210
UnitVehicleBase* function_6EB210(Cargo* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -1836));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free(unitVehicleBase);
    return unitVehicleBase;
}

// 6EB220
UnitVehicleBase* function_6EB220(Cargo* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -784));
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free(unitVehicleBase);
    return unitVehicleBase;
}

// 6EB5C0
bool Plane_IsLaunching(Plane* self) {
    return self->field_900 == 3;
}

// 6EBA20
void function_6EBA20(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction.field_0);
    exe::BitCursor_WriteWordBits(bitCursor, at<u16>(&self->entries, 0), 12);
}

// 6EBA50
void vehicle_launched_message_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadWordBits(bitCursor, &self->entries, 12);
}

// 6EBB10
void plane_takeoff_message_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction.field_0);
    exe::BitCursor_WriteBoolean(bitCursor, self->entries.field_0);
}

// 6EBB40
void plane_takeoff_message_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadBoolean(bitCursor, &self->entries);
}

// 6EBB70
SessionMessage* function_6EBB70(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6EC100
SessionMessage* CG_scalar_deleting_dtor(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6EC120
SessionMessage* function_6EC120(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6EC740
void function_6EC740(u32) {

}

// 6EC750
bool function_6EC750(u32) {
    return true;
}

// 6EC760
void function_6EC760() {

}

// 6EC7A0
void function_6EC7A0(u32) {

}

// 6F0E20
// to polish: block left with break
void FogCloudField_Update(FogCloudField* self, Vec3* to, float x2) {
    s32 value_4 = bitsOf(self->field_4);
    checked::checkIteratorRange(value_4, at<u32>(self, 8));
    u32 value = 0u;
    Vec3 place{};
    u32 value_18{};
    for (;;) {
        const s32 value_8 = bitsOf(self->field_8);
        checked::checkIteratorRange(at<u32>(self, 4), value_8);
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (value_4 == value_8) break;
        checked::checkIterator(addressOf(self) != 0);
        checked::checkIterator(u32(value_4) < at<u32>(self, 8));
        auto* transform_0 = pointer<Object_11>(value_4)->transform_0.get();
        if (!(transform_0->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_0);
        value_18 = self->field_18;
        const float x = transform_0->field_124 - to->y;
        const float x3 = transform_0->field_128 - to->z;
        const float x4 = floatOf(value_18);
        const float x5 = x4 + x4;
        const float x6 = x5;
        float x7 = std::fmod(transform_0->field_120 - to->x, x6);
        const float x8 = -0.0f - floatOf(value_18);
        if (x8 > x7) {
            x7 += x5;
        }
        else if (x7 > floatOf(value_18)) x7 -= x5;
        const float x_1C = self->field_1C;
        const float x9 = x_1C + x_1C;
        float x10 = std::fmod(x, x9);
        if (-x_1C > x10) {
            x10 += x9;
        }
        else if (x10 > x_1C) x10 -= x9;
        float x11 = std::fmod(x3, x6);
        if (x8 > x11) {
            x11 += x5;
        }
        else if (x11 > floatOf(value_18)) x11 -= x5;
        checked::checkIterator(u32(value_4) < at<u32>(self, 8));
        auto* transform_02 = pointer<Object_11>(value_4)->transform_0.get();
        place.x = to->x + x7;
        place.y = to->y + x10;
        place.z = x11 + to->z;
        callVirtual(transform_02, 12, {&place});
        checked::checkIterator(u32(value_4) < at<u32>(self, 8));
        auto* transform_03 = pointer<Object_11>(value_4)->transform_0.get();
        if (!(transform_03->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_03);
        const u32 value2 = bitsOf(transform_03->field_124 - to->y);
        const u32 value3 = bitsOf(transform_03->field_128 - to->z);
        const s32 value4 = (bitsOf(transform_03->field_120 - to->x)) & 0x7FFFFFFFu;
        checked::checkIterator(u32(value_4) < at<u32>(self, 8));
        if (pointer<Object_11>(value_4)->transform_0->field_184 > floatOf(value4)) {
            const s32 value5 = value2 & 0x7FFFFFFFu;
            checked::checkIterator(u32(value_4) < at<u32>(self, 8));
            if (pointer<Object_11>(value_4)->transform_0->field_188 > floatOf(value5)) {
                const s32 value6 = value3 & 0x7FFFFFFFu;
                checked::checkIterator(u32(value_4) < at<u32>(self, 8));
                if (pointer<Object_11>(value_4)->transform_0->field_18C > floatOf(value6)) value = (value & 0xFFFFFFu) | 0x1000000u;
            }
        }
        checked::checkIterator(u32(value_4) < at<u32>(self, 8));
        value_4 += 4;
    }
    do {
        const float x12 = x2 * 5e+02f;
        const float characters = floatOf(self->field_10.characters.address);
        float x13{};
        if (value >> 24 == 0u) {
            if (x12 > std::fabs(characters - 0.0f)) {
                self->field_10.characters.address = bitsOf(0.0f);
                break;
            }
            if (!(0.0f > characters)) {
                x13 = characters - x12;
                self->field_10.characters.address = bitsOf(x13);
                break;
            }
        }
        else {
            if (x12 > std::fabs(characters - 128.0f)) {
                self->field_10.characters.address = bitsOf(128.0f);
                break;
            }
            if (!(128.0f > characters)) {
                x13 = characters - x12;
                self->field_10.characters.address = bitsOf(x13);
                break;
            }
        }
        x13 = characters + x12;
        self->field_10.characters.address = bitsOf(x13);
    } while (false);
    GeneratedModel* length2 = pointer<GeneratedModel>(self->field_10.length);
    const u32 value7 = u8(s32(floatOf(self->field_10.characters.address))) * 0x1000000;
    const s32 value8 = (((((((value_18 & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu) | value7;
    length2->field_18C = value8;
    auto* vertexStream = exe::Geometry_GetVertexStream(exe::GeneratedModel_GetGeometry(length2, 0), 0);
    auto* result = callVirtual<Object_16*>(vertexStream, 4, {0, 0, 0});
    result->field_18 = value8;
    auto* object = &result->field_24;
    object->field_18 = value8;
    auto* object2 = &object->field_24;
    object2->field_18 = value8;
    object2->field_3C = value8;
    callVirtual(vertexStream, 5);
    auto* transform_19FC = g_E188A8->transform_19FC.get();
    if (!(transform_19FC->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_19FC);
    callVirtual(pointer<void>(self->field_10.length), 13, {&transform_19FC->world});
    const float characters2 = floatOf(self->field_10.characters.address);
    exe::DiagnosticPrintf(g_E188A8, 5e+02f, 5e+02f, kText_FOGALPHA_2f, lowWord(characters2), highWord(characters2));
}

// 6F13E0
// to polish: 6 places without a name
FogCloudRecord* FogCloudRecord_Assign(FogCloudRecord* self, String* string) {
    as<String>(self)->assign(*string);
    self->field_8 = at<float>(string, 8);
    self->field_C = at<float>(string, 12);
    self->field_10 = at<s32>(string, 16);
    self->field_14 = at<float>(string, 20);
    self->field_18 = at<float>(string, 24);
    self->field_1C = at<s32>(string, 28);
    return self;
}

// 6F1900
void function_6F1900() {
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

// 6F1C80
Object_23* FogCloudField_Build(FogCloudField* self) {
    auto* allocate2 = as<Object_23>(allocate(76u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_4.address = 0;
        allocate2->field_8 = 0;
        allocate2->field_C = 0;
        allocate2->field_28.field_0 = 0;
        allocate2->field_28.field_4 = 0;
    }
    allocate2->field_18 = self->field_0;
    allocate2->field_1C = self->field_4;
    allocate2->field_20 = self->field_8;
    allocate2->field_24 = self->field_C;
    exe::FogCloudRecord_Assign(&allocate2->field_28, &self->field_10);
    const s32 value = s32(self->field_8);
    exe::function_6F1B90(allocate2, value, 0);
    Vec3 place{};
    u32 value2{};
    for (s32 i = 0; i < value; ++i) {
        checked::checkIndex<4>(allocate2, i);
        const float x_0 = self->field_0;
        advance(allocate2->field_4, s32(u32(i) << 2))->address = 0;
        const float uniformFloatRange = exe::Random_UniformFloatRange(0, 0, x_0 + x_0);
        place.x = uniformFloatRange - self->field_0 * 2.0f * 0.5f;
        const float uniformFloatRange2 = exe::Random_UniformFloatRange(0, 0, 2.0f * self->field_4);
        place.y = uniformFloatRange2 - self->field_4 * 2.0f * 0.5f;
        const float uniformFloatRange3 = exe::Random_UniformFloatRange(0, 0, 2.0f * self->field_0);
        const float x_02 = self->field_0;
        value2 = bitsOf(x_02 + x_02);
        place.z = uniformFloatRange3 - floatOf(value2) * 0.5f;
        checked::checkIndex<4>(allocate2, i);
        callVirtual(advance(allocate2->field_4, s32(u32(i) << 2))->get(), 12, {&place});
    }
    const s32 value3 = ((((((value2 & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu;
    allocate2->field_14 = 0.0f;
    allocate2->field_10 = exe::FogCloudModel_Create(5.0f, value3);
    return allocate2;
}

// 6F1F80
void CommandBuilding_Die() {

}

// 6F3210
CommandBuilding* CompilerGlue_SessionMessage_CompilerScalarDelete(CommandBuilding* self, u32 arg1) {
    self->word18 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::bullet_class_unavailable_aux), "lanec_weapons", "bullet_class_unavailable_aux", GAME_STDCALL(bullet_class_unavailable_aux)},
    {EXE_ROW(fn::weapons::BSP_Weapon_HitProbabilityForRange), "lanec_weapons", "Weapon_HitProbabilityForRange", GAME_MEMBER(Weapon_HitProbabilityForRange)},
    {EXE_ROW(fn::weapons::function_6EB1F0), "lanec_weapons", "function_6EB1F0", GAME_MEMBER(function_6EB1F0)},
    {EXE_ROW(fn::weapons::function_6EB200), "lanec_weapons", "function_6EB200", GAME_MEMBER(function_6EB200)},
    {EXE_ROW(fn::weapons::function_6EB210), "lanec_weapons", "function_6EB210", GAME_MEMBER(function_6EB210)},
    {EXE_ROW(fn::weapons::function_6EB220), "lanec_weapons", "function_6EB220", GAME_MEMBER(function_6EB220)},
    {EXE_ROW(fn::weapons::Plane_IsLaunching), "lanec_weapons", "Plane_IsLaunching", GAME_MEMBER(Plane_IsLaunching)},
    {EXE_ROW(fn::weapons::function_6EBA20), "lanec_weapons", "function_6EBA20", GAME_MEMBER(function_6EBA20)},
    {EXE_ROW(fn::weapons::vehicle_launched_message_read), "lanec_weapons", "vehicle_launched_message_read", GAME_MEMBER(vehicle_launched_message_read)},
    {EXE_ROW(fn::weapons::plane_takeoff_message_write), "lanec_weapons", "plane_takeoff_message_write", GAME_MEMBER(plane_takeoff_message_write)},
    {EXE_ROW(fn::weapons::plane_takeoff_message_read), "lanec_weapons", "plane_takeoff_message_read", GAME_MEMBER(plane_takeoff_message_read)},
    {EXE_ROW(fn::weapons::function_6EBB70), "lanec_weapons", "function_6EBB70", GAME_MEMBER(function_6EBB70)},
    {EXE_ROW(fn::weapons::CG_scalar_deleting_dtor), "lanec_weapons", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::weapons::function_6EC120), "lanec_weapons", "function_6EC120", GAME_MEMBER(function_6EC120)},
    {EXE_ROW(fn::weapons::function_6EC740), "lanec_weapons", "function_6EC740", GAME_STDCALL(function_6EC740)},
    {EXE_ROW(fn::weapons::function_6EC750), "lanec_weapons", "function_6EC750", GAME_STDCALL(function_6EC750)},
    {EXE_ROW(fn::weapons::function_6EC760), "lanec_weapons", "function_6EC760", GAME_STDCALL(function_6EC760)},
    {EXE_ROW(fn::weapons::function_6EC7A0), "lanec_weapons", "function_6EC7A0", GAME_STDCALL(function_6EC7A0)},
    {EXE_ROW(fn::weapons::FogCloudField_Update), "lanec_weapons", "FogCloudField_Update", GAME_MEMBER(FogCloudField_Update)},
    {EXE_ROW(fn::render::BSP_FogCloudRecord_Assign), "lanec_weapons", "FogCloudRecord_Assign", GAME_MEMBER(FogCloudRecord_Assign)},
    {EXE_ROW(fn::weapons::function_6F1900), "lanec_weapons", "function_6F1900", GAME_STDCALL(function_6F1900)},
    {EXE_ROW(fn::weapons::FogCloudField_Build), "lanec_weapons", "FogCloudField_Build", GAME_MEMBER(FogCloudField_Build)},
    {EXE_ROW(fn::weapons::CommandBuilding_Die), "lanec_weapons", "CommandBuilding_Die", GAME_STDCALL(CommandBuilding_Die)},
    {EXE_ROW(fn::weapons::CompilerGlue_SessionMessage_CompilerScalarDelete_6F3210), "lanec_weapons", "CompilerGlue_SessionMessage_CompilerScalarDelete", GAME_MEMBER(CompilerGlue_SessionMessage_CompilerScalarDelete)},
};
const bool installed = install(rows);
}  // namespace
}
