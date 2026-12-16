// xsounda78ce0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda78ce0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda78ce0e {
namespace {
// A78CE0
// to polish: 4 places without a name
void StreamedDialogManager_PlayDialogStream(StreamedDialogManager* self, String* string, u32) {
    struct { String part; u8 rest[16]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    at<s32>(&string2, 8) = 0;
    at<s32>(&string2, 12) = 0;
    at<s32>(&string2, 16) = 0;
    at<float>(&string2, 20) = 1.0f;
    string2.assign(*string);
    Object_3 local{};
    local.field_4 = 0.0f;
    local.dialogStreamTable_0.address = 0;
    auto* dialogStreamTable_22C = self->dialogStreamTable_22C.get();
    if (dialogStreamTable_22C) {
        local.dialogStreamTable_0.address = addressOf(dialogStreamTable_22C);
        hold(dialogStreamTable_22C);
    }
    exe::StreamedDialogManager_RequestMusic(self->streamedDialogManager_C, &string2, local.dialogStreamTable_0, local.field_4);
    exe::StreamedDialogRecord_Destroy(&string2);
}

// A79150
SoundStreamTable* SoundStreamTable_Construct(SoundStreamTable* self, String* filename) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_0 = kTable_SoundStreamTable;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_14 = 1.0f;
    exe::DialogStreamTable_Parse(self, filename);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::StreamedDialogManager_PlayDialogStream), "auto_sound", "StreamedDialogManager_PlayDialogStream", GAME_MEMBER(StreamedDialogManager_PlayDialogStream)},
    {EXE_ROW(fn::files::BSP_SoundStreamTable_Construct), "auto_sound", "SoundStreamTable_Construct", GAME_MEMBER(SoundStreamTable_Construct)},
};
extern "C" const x32::Fn k3a_00A79150 = GAME_MEMBER(SoundStreamTable_Construct); extern "C" void k3_00A79150(x32::Cpu& c) { k3a_00A79150(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
