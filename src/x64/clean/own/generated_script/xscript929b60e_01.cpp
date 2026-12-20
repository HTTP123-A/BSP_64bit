// xscript929b60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript929b60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript929b60e {
namespace {
// 929B60
void MissionEntity_OnKilledLua(NavPoint* self) {
    exe::MissionScoring_NotifyEntity(self);
    exe::SEntity_MirrorIdentityToThisTable(self);
    exe::MissionEntity_PublishLuaDead(self);
}

// 92BEB0
float function_92BEB0(Object_2* self) {
    return self->field_84;
}

// 93A390
void function_93A390(Object_3* self) {
    self->field_34 = 0.0f;
    self->field_38 = 0.0f;
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_18 = self->field_18.get();
        if (!child_18 || value >= u32(self->field_1C - s32(addressOf(child_18)) >> 4)) return;
        checked::checkIndexShift<4>(advance(self, 20), value);
        at<float>(self->field_18, value2 + 12) = 0.0f;
        ++value;
        value2 += 16;
    }
}

// 93BD80
// to polish: block left with break
void LuaBinding_AddEngineJamFailure(LuaBinding* self, LuaObject* luaObject) {
    struct { Object_7 part; u8 rest[16]; } local_{};
    Object_7& local = local_.part;
    s32 destruct{};
    u32 value{};
    do {
        local.field_4.length = 0;
        local.field_4.characters.address = 0;
        local.field_0 = 5;
        const s32 dword0C = exe::NativeTaggedB6_ReadDword0C(luaObject);
        if (dword0C < 3) {
            value = 0u;
            destruct = dword0C;
        }
        else {
            const bool isNumber = exe::LuaObject_IsNumber(exe::LuaObject_ArgumentAt(luaObject, &local.field_24, 2));
            if (isNumber) {
                local.field_C = exe::LuaObject_GetNumber(exe::LuaObject_ArgumentAt(luaObject, &local.field_10, 2));
                value = 3u;
                break;
            }
            value = 1u;
            destruct = isNumber;
        }
        local.field_C = 1e+10f;
    } while (false);
    if (value & 2) {
        value &= 0xFDu;
        destruct = exe::LuaObject_Destruct(&local.field_10, destruct);
    }
    if (value & 1) exe::LuaObject_Destruct(&local.field_24, destruct);
    exe::NativeString_Resize(&local.field_4, 9, 0);
    auto* characters = local.field_4.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_EngineJam), u32(local.field_4.length));
    exe::function_93BC30(&self->emissions, &local);
    local.field_4.destroy();
}

// 941AA0
bool LuaSpawn_RaySphere(LuaSpawn* self, Vec3* to, Vec3* to2, float x2, float* to3, float* to4) {
    const float x = to2->x;
    const float x_0 = self->field_0;
    const float y = to2->y;
    const float x_4 = self->field_4;
    const float x_8 = self->field_8;
    const float z = to2->z;
    const float y2 = to->y;
    const float x3 = to->x;
    const float z2 = to->z;
    const float x4 = x3 * (x - x_0) + y2 * (y - x_4) + z2 * (z - x_8);
    const float x5 = x_4 + y2 * x4 - y;
    const float x6 = x_0 + x3 * x4 - x;
    const float x7 = x_8 + x4 * z2 - z;
    const float x8 = x2 * x2;
    const float x9 = x5 * x5 + x6 * x6 + x7 * x7;
    if (x9 >= x8) return false;
    const float x10 = std::sqrt(x8 - x9);
    *to3 = x4 - x10;
    *to4 = x4 + x10;
    return true;
}

// 941FA0
void LuaSpawn_RingPoints(LuaSpawn* self, Vec3* to, Vec3* to2, float x2, float x3, float x4, float x5, float x6) {
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, x5, x6);
    const float x = -float(std::sin(double(uniformFloatRange)));
    const float x7 = float(std::cos(double(uniformFloatRange)));
    const float x8 = to2->y + 0.0f;
    const float x9 = to2->z + x2 * x7;
    self->field_0 = to2->x + x * x2;
    self->field_4 = x8;
    self->field_8 = x9;
    const float x10 = to2->z + x3 * x7;
    to->x = to2->x + x * x3;
    to->z = x10;
    self->field_4 = x4;
    to->y = x4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionEntity_OnKilledLua), "auto_script", "MissionEntity_OnKilledLua", GAME_MEMBER(MissionEntity_OnKilledLua)},
    {EXE_ROW(fn::script::function_92BEB0), "auto_script", "function_92BEB0", GAME_MEMBER(function_92BEB0)},
    {EXE_ROW(fn::script::clearAllFailuresCall), "auto_script", "function_93A390", GAME_MEMBER(function_93A390)},
    {EXE_ROW(fn::failure::jamEngine), "auto_script", "LuaBinding_AddEngineJamFailure", GAME_MEMBER(LuaBinding_AddEngineJamFailure)},
    {EXE_ROW(fn::script::LuaSpawn_RaySphere), "auto_script", "LuaSpawn_RaySphere", GAME_REGISTERS(LuaSpawn_RaySphere)},
    {EXE_ROW(fn::script::BSP_LuaSpawn_RingPoints), "auto_script", "LuaSpawn_RingPoints", GAME_REGISTERS(LuaSpawn_RingPoints)},
};
extern "C" const x32::Fn k3a_00941FA0 = GAME_REGISTERS(LuaSpawn_RingPoints); extern "C" void k3_00941FA0(x32::Cpu& c) { k3a_00941FA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
