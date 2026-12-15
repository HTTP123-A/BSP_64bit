// xscript839800e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript839800e_calls.h"

namespace game::xscript839800e {
namespace {
// 839800
// to polish: 13 places without a name
SettingsRecord30* SettingsRecord30_CopyConstruct(SettingsRecord30* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<float>(string, 8);
    const s32 global_CE221C = g_CE221C;
    self->field_C = at<float>(string, 12);
    self->field_10 = at<u8>(string, 16);
    self->field_14 = at<float>(string, 20);
    self->field_18 = at<float>(string, 24);
    self->field_1C = at<float>(string, 28);
    self->field_20 = at<float>(string, 32);
    self->field_24 = 0;
    const s32 value = at<s32>(string, 36);
    if (value != 0) {
        self->field_24 = value;
        call(u32(global_CE221C), 0, {value + 4});
    }
    self->field_28 = 0;
    const s32 value2 = at<s32>(string, 40);
    if (value2 != 0) {
        self->field_28 = value2;
        call(u32(global_CE221C), 0, {value2 + 4});
    }
    self->field_2C = 0;
    const s32 value3 = at<s32>(string, 44);
    if (value3 != 0) {
        self->field_2C = value3;
        call(u32(global_CE221C), 0, {value3 + 4});
    }
    return self;
}

// 839A50
s32 function_839A50(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackwardSettingsKeyedStrings(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

// 839C40
s32 function_839C40(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopySettingsKeyedStrings(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 + value * 20;
}

x32::Rep rows[] = {
    {0x839800, "auto_script", "SettingsRecord30_CopyConstruct", GAME_MEMBER(SettingsRecord30_CopyConstruct)},
    {0x839A50, "auto_script", "function_839A50", GAME_CDECL(function_839A50)},
    {0x839C40, "auto_script", "function_839C40", GAME_CDECL(function_839C40)},
};
const bool installed = install(rows);
}  // namespace
}
