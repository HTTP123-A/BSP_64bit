// xsounda79480e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda79480e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda79480e {
namespace {
// A79480
// to polish: 8 places without a name
void StreamedDialogManager_SetSlotRecord(StreamedDialogManager* self, String* string, s32 arg2, s32 arg3) {
    const s32 value = arg2 + arg3 + arg2 * 8;
    exe::LogicalDialogRecord_Assign(advance(self, value * 24 + 16), string);
    struct { String part; u8 rest[24]; } string3_{};
    String& string3 = string3_.part;
    string3.length = 0;
    string3.characters.address = 0;
    const s32 length2 = string->length;
    if (length2 == 0) {
        auto* child_1C0 = self->items_1C0[value].get();
        if (child_1C0) {
            letGo(child_1C0);
            self->items_1C0[value].address = 0;
        }
        self->items_1C0[value].address = 0;
    }
    else {
        String string2{};
        string2.length = 0;
        string2.characters.address = 0;
        if (&string2 != string) {
            exe::NativeString_Resize(&string2, length2, 1);
            if (string->length != 0) std::memcpy(string2.characters.get(), string->characters.get(), u32(string2.length));
        }
        exe::NativeString_Assign(advance(&string3, 8), kText_def);
        auto* concat = exe::NativeString_Concat(exe::NativeString_Substring(&string2, advance(&string3, 24), 0, string2.length - 4), advance(&string3, 16), advance(&string3, 8));
        string3.assign(*concat);
        advance(&string3, 16)->destroy();
        advance(&string3, 24)->destroy();
        advance(&string3, 8)->destroy();
        auto* allocate2 = as<SoundStreamTable>(allocate(32u));
        Object_4* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::SoundStreamTable_Construct(allocate2, &string3);
        }
        auto* child_1C02 = self->items_1C0[value].get();
        if (child_1C02) {
            letGo(child_1C02);
            self->items_1C0[value].address = 0;
        }
        auto* characters = string2.characters.get();
        self->items_1C0[value].address = addressOf(construct);
        if (characters) {
            const s32 value2 = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
    }
    string3.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_StreamedDialogManager_SetSlotRecord), "auto_sound", "StreamedDialogManager_SetSlotRecord", GAME_MEMBER(StreamedDialogManager_SetSlotRecord)},
};
extern "C" const x32::Fn k3a_00A79480 = GAME_MEMBER(StreamedDialogManager_SetSlotRecord); extern "C" void k3_00A79480(x32::Cpu& c) { k3a_00A79480(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
