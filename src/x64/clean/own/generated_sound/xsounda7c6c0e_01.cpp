// xsounda7c6c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7c6c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7c6c0e {
namespace {
// A7C6C0
void SoundConfiguredType_DestroyStorage(SoundConfiguredType* self) {
    auto* soundSamplePointers = &self->listener;
    exe::SoundSamplePointers_Resize(soundSamplePointers, 0);
    exe::free(soundSamplePointers->field_0);
    as<String>(self)->destroy();
}

// A7D380
SoundListener* SoundListener_ConstructCopy(SoundListener* self, s32 arg1) {
    self->nativeVtable00 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    auto* string = &self->field_8;
    String* string2 = pointer<String>(arg1 + 8);
    self->nativeVtable00 = kTable_SoundListener;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return self;
}

// A7D410
s32 SoundFile_FmodOpen(s32 arg1, u32, s32* to, Ref<Object_5>* to2, u32) {
    String string{};
    exe::NativeString_Assign(&string, arg1);
    exe::VFS_ResolveExistingName(g_109CEEC, &string);
    auto* vfs = g_109CEEC.get();
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, string.length, 1);
    if (string.length != 0) std::memcpy(string2.characters.get(), string.characters.get(), u32(string2.length));
    (*to2).address = addressOf(callVirtual<Object_5*>(vfs, 1 /* OpenResource */, {&string2, 2}));
    string2.destroy();
    auto* to22 = (*to2).get();
    if (!to22) {
        string.destroy();
        return 23;
    }
    *to = callVirtual<s32>(to22, 11, {0});
    string.destroy();
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundConfiguredType_DestroyStorage), "auto_sound", "SoundConfiguredType_DestroyStorage", GAME_MEMBER(SoundConfiguredType_DestroyStorage)},
    {EXE_ROW(fn::sound::BSP_SoundListener_ConstructCopy), "auto_sound", "SoundListener_ConstructCopy", GAME_MEMBER(SoundListener_ConstructCopy)},
    {EXE_ROW(fn::files::BSP_SoundFile_FmodOpen), "auto_sound", "SoundFile_FmodOpen", GAME_STDCALL(SoundFile_FmodOpen)},
};
extern "C" const x32::Fn k3a_00A7D380 = GAME_MEMBER(SoundListener_ConstructCopy); extern "C" void k3_00A7D380(x32::Cpu& c) { k3a_00A7D380(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
