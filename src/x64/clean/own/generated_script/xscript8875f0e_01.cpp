// xscript8875f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8875f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript8875f0e {
namespace {
// 8875F0
LuaScriptOverrideList* LuaScriptOverrideList_Construct(LuaScriptOverrideList* self, s32 arg1) {
    auto* luaVariantVector = &self->field_8;
    self->field_0 = kTable_MissionLuaResultSink;
    self->field_4 = 0;
    luaVariantVector->data = 0;
    luaVariantVector->size = 0;
    luaVariantVector->capacity = 0;
    if (self->field_4 == 0) {
        self->field_4 = arg1;
        return self;
    }
    exe::LuaVariantVector_Resize(luaVariantVector, 0);
    self->field_4 = arg1;
    return self;
}

// 887670
void LuaVariantVector_Tidy(LuaVariantVector* self) {
    auto* luaVariantVector = as<LuaVariantVector>(&self->capacity);
    self->data = kTable_MissionLuaResultSink;
    exe::LuaVariantVector_Resize(luaVariantVector, 0);
    exe::free(luaVariantVector->data);
}

// 887A10
// to polish: 8 places without a name
String* deferred_call_copy(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    auto* string2 = advance(self, 8);
    auto* string3 = advance(string, 8);
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string3);
    auto* missionLuaDeferredCall = as<MissionLuaDeferredCall>(advance(self, 16));
    missionLuaDeferredCall->table = 0;
    missionLuaDeferredCall->field_4 = 0;
    missionLuaDeferredCall->function = 0;
    exe::MissionLuaDeferredCall_CopyArguments(missionLuaDeferredCall, advance(string, 16));
    at<s32>(self, 28) = at<s32>(string, 28);
    at<s32>(self, 32) = at<s32>(string, 32);
    return self;
}

// 887AF0
MissionLuaResultSink* function_887AF0(MissionLuaResultSink* self, u32 arg1) {
    auto* luaVariantVector = &self->variants;
    self->vtable = kTable_MissionLuaResultSink;
    exe::LuaVariantVector_Resize(luaVariantVector, 0);
    exe::free(luaVariantVector->data);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 887B30
void MissionLuaHost_CallNamedForced(MissionLuaHost* self, Object_4* object, String* string, Object_6* object2, s32 arg4, s32 arg5) {
    exe::MissionLuaHost_CallNamed(self, object, string, object2, arg4, arg5, 0, 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::luaScriptOverrideList::construct), "auto_script", "LuaScriptOverrideList_Construct", GAME_MEMBER(LuaScriptOverrideList_Construct)},
    {EXE_ROW(fn::luaVariantVector::tidy), "auto_script", "LuaVariantVector_Tidy", GAME_MEMBER(LuaVariantVector_Tidy)},
    {EXE_ROW(fn::script::deferred_call_copy), "auto_script", "deferred_call_copy", GAME_MEMBER(deferred_call_copy)},
    {EXE_ROW(fn::script::function_887AF0), "auto_script", "function_887AF0", GAME_MEMBER(function_887AF0)},
    {EXE_ROW(fn::script::BSP_MissionLuaHost_CallNamedForced), "auto_script", "MissionLuaHost_CallNamedForced", GAME_MEMBER(MissionLuaHost_CallNamedForced)},
};
extern "C" const x32::Fn k3a_008875F0 = GAME_MEMBER(LuaScriptOverrideList_Construct); extern "C" void k3_008875F0(x32::Cpu& c) { k3a_008875F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00887670 = GAME_MEMBER(LuaVariantVector_Tidy); extern "C" void k3_00887670(x32::Cpu& c) { k3a_00887670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00887B30 = GAME_MEMBER(MissionLuaHost_CallNamedForced); extern "C" void k3_00887B30(x32::Cpu& c) { k3a_00887B30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
