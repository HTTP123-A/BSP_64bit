// xscript884460e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript884460e_calls.h"
#include "../auto/plain_support.h"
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_884BE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionLuaHost_Initialize;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    word18 = edi;
    word1C = 0xCu;
    edi = ecx;
    enter(c, entry - 0x1C, game::exe::fn::crt::newMemory, game::exe::fn::script::BSP_MissionLuaHost_Initialize + 0x21);  // operator_new_00bf681b
    word10 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0;
    if (zero) goto at884C1D;
    ecx = eax;
    enter(c, entry - 0x18, game::exe::fn::script::BSP_LuaMachine_Construct, game::exe::fn::script::BSP_MissionLuaHost_Initialize + 0x3B);  // LuaMachine_Construct
    goto at884C1F;
at884C1D:
    eax = 0;
at884C1F:
    word1C = 2;
    word20 = 0;
    word24 = 0;
    word28 = game::exe::var::text::PC_true;  // "PC=true"
    ecx = eax;
    word4 = 0xFFFFFFFFu;
    memory<u32>(edi + 4) = eax;
    enter(c, entry - 0x28, game::exe::fn::script::BSP_LuaMachine_RunString, game::exe::fn::script::BSP_MissionLuaHost_Initialize + 0x5C);  // LuaMachine_RunString
    ecx = memory<u32>(game::exe::var::data::data_E0B7BC);
    esi = 0;
    if (ecx == 0) goto at884C74;
    eax = 0;
    ebx = ebx;
at884C50:
    eax = memory<u32>(eax + game::exe::var::data::data_E0B7B8);
    word1C = ecx;
    ecx = memory<u32>(edi + 4);
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::script::BSP_LuaMachine_RegisterGlobalFunction, game::exe::fn::script::BSP_MissionLuaHost_Initialize + 0x80);  // LuaMachine_RegisterGlobalFunction
    esi += 1;
    eax = esi * 8;
    ecx = memory<u32>(eax + game::exe::var::data::data_E0B7BC);
    if (ecx != 0) goto at884C50;
at884C74:
    enter(c, entry - 0x18, game::exe::fn::script::BSP_LuaFundamentals_GetSingleton, game::exe::fn::script::BSP_MissionLuaHost_Initialize + 0x99);  // LuaFundamentals_GetSingleton
    esi = memory<u32>(eax + 8);
    enter(c, entry - 0x18, game::exe::fn::script::BSP_LuaFundamentals_GetSingleton, game::exe::fn::script::BSP_MissionLuaHost_Initialize + 0xA1);  // LuaFundamentals_GetSingleton
    ecx = memory<u32>(eax + 4);
    word1C = 2;
    word20 = 0;
    word24 = 0;
    word28 = game::exe::var::text::Scripts_fundamentals_lua;
    word2C = esi;
    word30 = ecx;
    ecx = memory<u32>(edi + 4);
    enter(c, entry - 0x30, game::exe::fn::models::BSP_LuaMachine_RunChunk, game::exe::fn::script::BSP_MissionLuaHost_Initialize + 0xB9);  // LuaMachine_RunChunk
    ecx = wordC;
    edi = word18;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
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
    {EXE_ROW(fn::script::BSP_MissionLuaHost_Initialize), "auto_script", "MissionLuaHost_Initialize", enter_884BE0},
    {EXE_ROW(fn::script::lua_key_construct_text_00884d90), "auto_script", "lua_key_construct_text", GAME_MEMBER(lua_key_construct_text)},
};
extern "C" const x32::Fn k3a_00884460 = GAME_MEMBER(lua_key_less); extern "C" void k3_00884460(x32::Cpu& c) { k3a_00884460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008844F0 = GAME_MEMBER(MissionLuaHost_ReleaseMachine); extern "C" void k3_008844F0(x32::Cpu& c) { k3a_008844F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00884BE0 = enter_884BE0; extern "C" void k3_00884BE0(x32::Cpu& c) { k3a_00884BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008849B0 = GAME_MEMBER(MissionLuaVariant_InitializeRaw20); extern "C" void k3_008849B0(x32::Cpu& c) { k3a_008849B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
