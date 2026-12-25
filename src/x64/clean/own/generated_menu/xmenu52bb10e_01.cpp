// xmenu52bb10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu52bb10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu52bb10e {
namespace {
// 52D290
s32 function_52D290(Object_31* self, s32 arg1) {
    checked::checkIndex<36>(self, arg1);
    return self->field_4 + arg1 * 36;
}

// 52E150
u32 CreditsScreen_Exit(CreditsScreen* self) {
    exe::SoundStream_RequestStop(g_E198AC->soundStream_54);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    auto* object = pointer<Object_37>(game::exe::var::data::data_E18E64);
    Object_37* object2{};
    for (;;) {
        object2 = advance(object, 1);
        if (object->field_0 == 0) break;
        object = object2;
    }
    exe::NativeString_Resize(&string, advance(object2, -0xE18E65), 1);
    auto* characters = string.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::data::data_E18E64), u32(string.length + 1));
    exe::SoundStream_Start(g_E198AC->soundStream_50, &string);
    string.destroy();
    auto* soundStream_50 = g_E198AC->soundStream_50.get();
    exe::SoundStream_RequestFadeIn(soundStream_50);
    u32 result = exe::function_AA33A0(exe::GuiManager_GetOrCreate(soundStream_50), 0);
    u32 value = 0u;
    for (;;) {
        auto* child_28 = self->field_28.get();
        if (!child_28) return result;
        const u32 value2 = self->field_2C - s32(addressOf(child_28)) >> 2;
        if (value >= value2) return value2;
        checked::checkIndex<4>(advance(self, 0x24), value);
        result = self->field_2C - s32(addressOf(child_28)) >> 2;
        auto* child_282 = self->field_28.get();
        auto* child_2822 = child_282[s32(value)].get();
        auto* p = as<s32>(child_282 + s32(value));
        if (child_2822) {
            result = callVirtual<u32>(child_2822, 1, {1});
            *p = 0;
        }
        ++value;
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_52D290), "auto_menu", "function_52D290", GAME_MEMBER(function_52D290)},
    {EXE_ROW(fn::menu::CreditsScreen_Exit), "auto_menu", "CreditsScreen_Exit", GAME_MEMBER(CreditsScreen_Exit)},
};
extern "C" const x32::Fn k3a_0052D290 = GAME_MEMBER(function_52D290); extern "C" void k3_0052D290(x32::Cpu& c) { k3a_0052D290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
