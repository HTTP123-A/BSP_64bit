// xsounda7b750e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7b750e_calls.h"

namespace game::xsounda7b750e {
namespace {
// A7B750
s32 SoundFile_FmodClose(Object_1* object, u32) {
    if (object && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(object, 4)}) == 0) callVirtual(object, 0);
    return 0;
}

// A7B7C0
SoundGroupEffectPointers* SoundGroupEffectPointers_Assign(SoundGroupEffectPointers* self, Object_3* source) {
    exe::SoundGroupEffectPointers_Resize(self, 0);
    exe::SoundGroupEffectPointers_Reserve(self, source->field_4);
    for (s32 i = 0; i < source->field_4; ++i) {
        const s32 value_8 = self->field_8;
        s32* p = pointer<s32>(source->field_0 + i * 4);
        if (self->field_4 == value_8) {
            s32 value = value_8 + 4;
            if (value <= 8) value = 8;
            exe::SoundGroupEffectPointers_Reserve(self, value);
        }
        s32* p2 = pointer<s32>(self->field_0 + self->field_4 * 4);
        if (p2) *p2 = *p;
        ++self->field_4;
    }
    return self;
}

// A7B9C0
void SoundSystem_StopRetainedPointers(SoundSystem* self) {
    auto* object = &self->field_74;
    s32 value = 3;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            callVirtual(child_0, 2, {0});
            auto* child_02 = object->field_0.get();
            if (child_02) {
                letGo(child_02);
                object->field_0.address = 0;
            }
            object->field_0.address = 0;
        }
        auto* child_C = object->field_C.get();
        if (child_C) {
            letGo(child_C);
            object->field_C.address = 0;
        }
        object->field_C.address = 0;
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundFile_FmodClose), "auto_sound", "SoundFile_FmodClose", GAME_STDCALL(SoundFile_FmodClose)},
    {EXE_ROW(fn::sound::BSP_SoundGroupEffectPointers_Assign), "auto_sound", "SoundGroupEffectPointers_Assign", GAME_MEMBER(SoundGroupEffectPointers_Assign)},
    {EXE_ROW(fn::sound::SoundSystem_StopRetainedPointers), "auto_sound", "SoundSystem_StopRetainedPointers", GAME_MEMBER(SoundSystem_StopRetainedPointers)},
};
const bool installed = install(rows);
}  // namespace
}
