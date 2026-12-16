// xscript884ef0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript884ef0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript884ef0e {
namespace {
// 884EF0
Object_1* lua_key_copy(Object_1* self, Object_2* object) {
    auto* string = as<String>(advance(self, 4));
    string->length = 0;
    string->characters.address = 0;
    const s32 value_0 = object->field_0;
    self->field_0 = value_0;
    if (value_0 == 0) {
        self->field_C = object->field_C;
        return self;
    }
    if (value_0 == 1) {
        auto* string2 = &object->field_4;
        string->assign(*string2);
    }
    return self;
}

// 885110
// to polish: 7 places without a name
void MissionLuaHost_RunScriptFile(MissionLuaHost* self, s32 arg1) {
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 16) = addressOf(self);
    exe::NativeString_Assign(&string, arg1);
    auto* result = callVirtual<Object_5*>(g_109CEEC.get(), 1, {&string, 2});
    string.destroy();
    if (callVirtual<bool>(result, 6)) {
        const s32 new_ = exe::operator_new(callVirtual<s32>(result, 12));
        callVirtual(result, 9, {new_, callVirtual<s32>(result, 12), 0});
        at<s32>(&string, 8) = 0;
        at<s32>(&string, 12) = 0;
        const s32 result2 = callVirtual<s32>(result, 12);
        exe::LuaMachine_RunChunk(at<s32>(pointer<u8>(at<s32>(&string, 16)), 4), new_, result2, arg1, 0, advance(&string, 8), 2);
        exe::free(new_);
        letGo(result);
        advance(&string, 8)->destroy();
    }
}

// 885400
String* lua_key_to_text(Object_6* self, String* string) {
    if (self->field_0 != 1) {
        exe::NativeString_FromInt(string, self->field_C);
        return string;
    }
    auto* string2 = &self->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return string;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::lua_key_copy_00884ef0), "auto_script", "lua_key_copy", GAME_MEMBER(lua_key_copy)},
    {EXE_ROW(fn::script::BSP_MissionLuaHost_RunScriptFile), "auto_script", "MissionLuaHost_RunScriptFile", GAME_MEMBER(MissionLuaHost_RunScriptFile)},
    {EXE_ROW(fn::script::lua_key_to_text_00885400), "auto_script", "lua_key_to_text", GAME_MEMBER(lua_key_to_text)},
};
extern "C" const x32::Fn k3a_00884EF0 = GAME_MEMBER(lua_key_copy); extern "C" void k3_00884EF0(x32::Cpu& c) { k3a_00884EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00885400 = GAME_MEMBER(lua_key_to_text); extern "C" void k3_00885400(x32::Cpu& c) { k3a_00885400(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
