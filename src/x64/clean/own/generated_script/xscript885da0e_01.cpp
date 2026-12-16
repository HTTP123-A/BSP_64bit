// xscript885da0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript885da0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript885da0e {
namespace {
// 885DA0
void MissionLua_PushArgumentRecord(MissionLua* self, LuaMachine* env) {
    const s32 tag = self->tag;
    MissionLuaVariant missionLuaVariant{};
    switch (tag) {
    case 0: {
        exe::LuaMachine_PushNumber(env, self->numVal);
        return;
    }
    case 1: {
        auto* missionLuaVariant_4 = self->numVal->missionLuaVariant_4.get();
        if (!missionLuaVariant_4) missionLuaVariant_4 = pointer<MissionLuaVariant>(game::exe::var::data::data_F87904);
        exe::LuaMachine_PushString(env, missionLuaVariant_4);
        return;
    }
    case 2: {
        exe::LuaMachine_PushBoolean(env, part<u8>(self->numVal, 0));
        return;
    }
    case 3: {
        const s32 value = part<u16>(self->numVal, 0);
        if (u16(value) == 0) {
            exe::LuaMachine_PushNil(env);
            return;
        }
        exe::MissionLua_FormatSelfKey(&missionLuaVariant, kText_d, u16(value));
        exe::LuaMachine_GetGlobal(env, kText_thisTable);
        exe::LuaMachine_PushString(env, &missionLuaVariant);
        exe::LuaMachine_GetTable(env, -2);
        exe::LuaMachine_Remove(env, -2);
        return;
    }
    case 5: {
        exe::LuaMachine_CreateTable(env);
        auto* numVal = self->numVal.get();
        auto* missionLuaVariant_0 = numVal->missionLuaVariant_4->missionLuaVariant_0.get();
        missionLuaVariant.missionLuaVariant_4.address = addressOf(missionLuaVariant_0);
        missionLuaVariant.missionLuaVariant_0.address = addressOf(numVal);
        for (;;) {
            auto* numVal2 = self->numVal.get();
            auto* missionLuaVariant_42 = numVal2->missionLuaVariant_4.get();
            if (missionLuaVariant_0 == missionLuaVariant_42) break;
            void* p = &missionLuaVariant_0->field_C;
            exe::variant_store_in_table(&missionLuaVariant_0->field_1C, p, env);
            exe::MissionLuaVariant_AdvancePair(&missionLuaVariant);
            missionLuaVariant_0 = missionLuaVariant.missionLuaVariant_4.get();
            numVal = missionLuaVariant.missionLuaVariant_0.get();
        }
        break;
    }
    case 6: {
        exe::LuaMachine_PushNil(env);
        return;
    }
    }
}

// 8860B0
void MissionScript_RunFile(MissionScript* self, s32 arg1) {
    String string{};
    string.construct(pointer<char>(kText_lua));
    String string3{};
    exe::NativeString_Assign(&string3, arg1);
    String string2{};
    string2.construct(pointer<char>(kText_Scripts_missions));
    auto* characters = string2.characters.get();
    String string4{};
    String string5{};
    auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(&string2, &string5, &string3), &string4, &string);
    auto* characters2 = concat->characters.get();
    if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_F87904);
    exe::MissionLuaHost_RunScriptWithVariants(self, characters2, 1);
    string4.destroy();
    string5.destroy();
    if (characters) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string3.destroy();
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLua_PushArgumentRecord), "auto_script", "MissionLua_PushArgumentRecord", GAME_MEMBER(MissionLua_PushArgumentRecord)},
    {EXE_ROW(fn::script::BSP_MissionScript_RunFile), "auto_script", "MissionScript_RunFile", GAME_MEMBER(MissionScript_RunFile)},
};
extern "C" const x32::Fn k3a_00885DA0 = GAME_MEMBER(MissionLua_PushArgumentRecord); extern "C" void k3_00885DA0(x32::Cpu& c) { k3a_00885DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008860B0 = GAME_MEMBER(MissionScript_RunFile); extern "C" void k3_008860B0(x32::Cpu& c) { k3a_008860B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
