// xscriptac5600e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptac5600e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptac5600e {
namespace {
// AC5600
GuiScreen* GuiScreen_ComposeScriptPath(GuiScreen* self, s32 arg1, char* to) {
    String& string3 = argumentObject<String>(1);
    String string{};
    string.construct(pointer<char>(kText_lua));
    String string2{};
    string2.construct(pointer<char>(kText_interface));
    auto* characters = string2.characters.get();
    struct { GuiScreen part; u8 rest[4]; } guiScreen_{};
    GuiScreen& guiScreen = guiScreen_.part;
    exe::NativeString_Concat(exe::NativeString_Concat(&string2, &guiScreen, &string3), self, &string);
    as<String>(&guiScreen)->destroy();
    if (characters) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string.destroy();
    string3.destroy();
    return self;
}

// AC5F60
void function_AC5F60(Object_4* self, s32 extra, s32* to, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0 = 0;
            const s32 to2 = *to;
            if (to2 != 0) {
                self->field_0 = to2;
                call(u32(global_CE221C), 0, {to2 + 4});
            }
        }
        --extra;
        self = advance(self, 4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_GuiScreen_ComposeScriptPath), "auto_script", "GuiScreen_ComposeScriptPath", GAME_MEMBER(GuiScreen_ComposeScriptPath)},
    {EXE_ROW(fn::script::function_AC5F60), "auto_script", "function_AC5F60", GAME_REGISTERS(function_AC5F60)},
};
extern "C" const x32::Fn k3a_00AC5600 = GAME_MEMBER(GuiScreen_ComposeScriptPath); extern "C" void k3_00AC5600(x32::Cpu& c) { k3a_00AC5600(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
