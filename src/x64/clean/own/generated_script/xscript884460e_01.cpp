// xscript884460e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript884460e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript884460e {
namespace {
// 884460
bool lua_key_less(Object_1* self, Object_2* right) {
    const s32 value_0 = self->field_0;
    const s32 value_02 = right->field_0;
    if (value_0 < value_02) return true;
    if (value_0 <= value_02) {
        if (value_0 == 0) return self->field_C < right->field_C;
        if (value_0 == 1) return exe::native_string_compare(&self->field_4, &right->field_4) < 0;
    }
    return false;
}

// 8844F0
void MissionLuaHost_ReleaseMachine(MissionLuaHost* self) {
    auto* luaMachine = self->luaMachine.get();
    if (luaMachine) {
        callVirtual(luaMachine, 0 /* base */, {1});
        self->luaMachine.address = 0;
    }
}

// 884660
// to polish: block left with break
Object_7* variant_map_lower_bound(Object_5* self, Object_6* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_31 == 0) {
        const s32 value_0 = key->field_0;
        bool yes{};
        do {
            const s32 value_C = child_42->field_C;
            if (value_C < value_0) {
                child_42 = child_42->field_8.get();
            }
            else {
                bool leave = false;
                do {
                    if (value_C <= value_0) {
                        if (value_C == 0) {
                            yes = child_42->field_18 < key->field_C;
                        }
                        else {
                            if (value_C != 1) break;
                            yes = exe::native_string_compare(&child_42->field_10, &key->field_4) < 0;
                        }
                        if (yes) {
                            child_42 = child_42->field_8.get();
                            leave = true;
                            break;
                        }
                    }
                } while (false);
                if (!leave) {
                    auto* child_0 = child_42->field_0.get();
                    child_4 = child_42;
                    child_42 = child_0;
                }
            }
        } while (child_42->field_31 == 0);
    }
    return child_4;
}

// 8849B0
MissionLuaVariant* MissionLuaVariant_InitializeRaw20(MissionLuaVariant* self) {
    self->field_0 = kTable_MissionLua;
    self->field_4 = -1;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    return self;
}

// 884BE0
void MissionLuaHost_Initialize(MissionLuaHost* self) {
    auto* allocate2 = as<LuaMachine>(allocate(12u));
    LuaMachine* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::LuaMachine_Construct(allocate2);
    }
    self->luaMachine.address = addressOf(construct);
    exe::LuaMachine_RunString(construct, kText_PC_true, 0, 0, 2);
    auto* luaFundamentals = g_E0B7BC.get();
    Object_10* object = nullptr;
    s32 value = 0;
    while (luaFundamentals) {
        exe::LuaMachine_RegisterGlobalFunction(self->luaMachine, object->field_E0B7B8, luaFundamentals);
        ++value;
        object = pointer<Object_10>(value * 8);
        luaFundamentals = object->luaFundamentals_E0B7BC.get();
    }
    auto* singleton = exe::LuaFundamentals_GetSingleton(luaFundamentals);
    const s32 value_8 = singleton->field_8;
    auto* singleton2 = exe::LuaFundamentals_GetSingleton(0);
    exe::LuaMachine_RunChunk(self->luaMachine, singleton2->field_4, value_8, kText_Scripts_fundamentals_lua, 0, 0, 2);
}

// 884D90
s32* lua_key_construct_text(s32* self, s32 arg1) {
    auto* string2 = as<String>(self + 1);
    string2->length = 0;
    string2->characters.address = 0;
    String string{};
    auto* assign = exe::NativeString_Assign(&string, arg1);
    string2->assign(*assign);
    string.destroy();
    *self = 1;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::lua_key_less_00884460), "auto_script", "lua_key_less", GAME_MEMBER(lua_key_less)},
    {EXE_ROW(fn::script::BSP_MissionLuaHost_ReleaseMachine), "auto_script", "MissionLuaHost_ReleaseMachine", GAME_MEMBER(MissionLuaHost_ReleaseMachine)},
    {EXE_ROW(fn::script::variant_map_lower_bound), "auto_script", "variant_map_lower_bound", GAME_MEMBER(variant_map_lower_bound)},
    {EXE_ROW(fn::script::BSP_MissionLuaVariant_InitializeRaw20), "auto_script", "MissionLuaVariant_InitializeRaw20", GAME_MEMBER(MissionLuaVariant_InitializeRaw20)},
    {EXE_ROW(fn::script::BSP_MissionLuaHost_Initialize), "auto_script", "MissionLuaHost_Initialize", GAME_MEMBER(MissionLuaHost_Initialize)},
    {EXE_ROW(fn::script::lua_key_construct_text_00884d90), "auto_script", "lua_key_construct_text", GAME_MEMBER(lua_key_construct_text)},
};
extern "C" const x32::Fn k3a_00884460 = GAME_MEMBER(lua_key_less); extern "C" void k3_00884460(x32::Cpu& c) { k3a_00884460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008844F0 = GAME_MEMBER(MissionLuaHost_ReleaseMachine); extern "C" void k3_008844F0(x32::Cpu& c) { k3a_008844F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00884BE0 = GAME_MEMBER(MissionLuaHost_Initialize); extern "C" void k3_00884BE0(x32::Cpu& c) { k3a_00884BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008849B0 = GAME_MEMBER(MissionLuaVariant_InitializeRaw20); extern "C" void k3_008849B0(x32::Cpu& c) { k3a_008849B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
