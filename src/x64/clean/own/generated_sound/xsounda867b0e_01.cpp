// xsounda867b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda867b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda867b0e {
namespace {
// A867B0
void SoundStream_Start(SoundStream* self, s32* to) {
    float x{};
    s32 recordByName{};
    if (*to == 0) {
        recordByName = -1;
        x = 1.0f;
    }
    else {
        recordByName = exe::DialogTable_FindRecordByName(self->dialogTable_3C, to);
        x = 0.0f;
    }
    s32 value = 0;
    s32 value2 = 0;
    while (value < self->field_48.field_4) {
        const float x2 = value != recordByName ? x : 1.0f;
        Object_4* object = pointer<Object_4>(self->field_48.field_0 + value2);
        ++value;
        object->field_0 = x2;
        object->field_4 = x2;
        value2 += 12;
    }
    const s32 value_20 = self->field_20;
    if (value_20 == 1 || value_20 == 2) return;
    self->field_20 = 1;
    self->field_8 = 0;
    self->field_9 = 0;
    self->field_A = 0;
    self->field_B = 0;
    self->field_C = 1.0f;
    if (self->field_18 != 0) {
        self->field_B = 1;
        self->field_C = 0.0f;
    }
    auto* characters = self->field_2C.characters.get();
    const s32 value_1C = self->dialogTable_3C->field_1C;
    if (!characters) characters = pointer<char>(game::exe::var::data::data_F8BBEE);
    const s32 value_44 = g_F8BBD8->field_44;
    if (exe::function_C2DED2(value_44, characters, (u8(value_1C) != 0 ? 2 : 0) | 0x100C0u, 0, &self->field_40) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    self->field_1C = 0;
}

// A868B0
void SoundStreamControls_Resize(SoundStreamControls* self, s32 count) {
    if (count > self->field_8) exe::SoundStreamControls_Reserve(self, count);
    s32 value_4 = self->field_4;
    if (count - value_4 >= 4) {
        s32 value = value_4 * 12;
        s32 value2 = (u32(count - value_4 - 4) >> 2) + 1;
        value_4 += value2 * 4;
        for (;;) {
            Object_7* object = pointer<Object_7>(self->field_0 + value);
            if (object) {
                object->field_0 = 1.0f;
                object->field_4 = 1.0f;
            }
            Object_8* object2 = pointer<Object_8>(value + self->field_0 + 12);
            if (object2) {
                object2->field_0 = 1.0f;
                object2->field_4 = 1.0f;
            }
            const s32 value3 = value + 36;
            Object_9* object3 = pointer<Object_9>(value3 + self->field_0 - 12);
            if (object3) {
                object3->field_0 = 1.0f;
                object3->field_4 = 1.0f;
            }
            Object_10* object4 = pointer<Object_10>(self->field_0 + value3);
            if (object4) {
                object4->field_0 = 1.0f;
                object4->field_4 = 1.0f;
            }
            value += 48;
            const s32 value4 = value2 - 1;
            if (value2 == 1) break;
            value2 = value4;
        }
    }
    if (value_4 < count) {
        s32 value5 = value_4 * 12;
        s32 value6 = count - value_4;
        for (;;) {
            Object_11* object5 = pointer<Object_11>(self->field_0 + value5);
            if (object5) {
                object5->field_0 = 1.0f;
                object5->field_4 = 1.0f;
            }
            value5 += 12;
            const s32 value7 = value6 - 1;
            if (value6 == 1) break;
            value6 = value7;
        }
    }
    while (count < self->field_4) --self->field_4;
    self->field_4 = count;
}

// A86DE0
void SoundStream_OnReady(SoundStream* self) {
    struct { StringBuilder part; u8 rest[20]; } stringBuilder_{};
    StringBuilder& stringBuilder = stringBuilder_.part;
    auto* construct = exe::StringBuilder_Construct(&stringBuilder);
    auto* string = &self->field_24;
    exe::StringBuilder_AppendHeader(exe::StringBuilder_AppendCString(construct, string, kText_Stream_OnReady), string);
    exe::StringBuilder_Destroy(&stringBuilder);
    auto* p = &self->field_44;
    if (exe::function_C2DE00(g_F8BBD8->field_44, -1, self->field_40, 1, p) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    exe::function_C2DEEA(*p, 0);
    u32 local{};
    u32 local2{};
    u32 local3{};
    u32 local4{};
    if (exe::function_C2DEE4(self->field_40, &local4, &local3, &local2, &local) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    if (self->field_18 == 0) return;
    auto* construct2 = exe::StringBuilder_Construct(&stringBuilder);
    const s32 value_18 = self->field_18;
    exe::StringBuilder_AppendUnsignedBits(exe::StringBuilder_AppendCString(exe::StringBuilder_AppendHeader(exe::StringBuilder_AppendCString(construct2, string, kText_Stream), string), string, kText_restarted_at_pos), value_18);
    exe::StringBuilder_Destroy(&stringBuilder);
    if (exe::function_C2DEDE(*p, self->field_18, 1) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    self->field_18 = 0;
}

// A86F40
void SoundStream_RequestStop(SoundStream* self, String* string) {
    struct { StringBuilder part; u8 rest[20]; } stringBuilder_{};
    StringBuilder& stringBuilder = stringBuilder_.part;
    exe::StringBuilder_AppendHeader(exe::StringBuilder_AppendCString(exe::StringBuilder_Construct(&stringBuilder), string, kText_Stream_TOSTOP), &self->field_24);
    exe::StringBuilder_Destroy(&stringBuilder);
    self->field_9 = 1;
}

// A877D0
// to polish: 8 places without a name
SoundStream* SoundStream_Construct(SoundStream* self, SoundStreamTable* soundStreamTable, char* to, s32 arg3) {
    String& string3 = argumentObject<String>(1);
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    auto* string4 = &self->field_24;
    self->field_0 = kTable_SoundStream;
    self->field_8 = 0;
    self->field_9 = 0;
    self->field_A = 0;
    self->field_B = 0;
    self->field_C = 1.0f;
    self->field_14 = 1.0f;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    string4->length = 0;
    string4->characters.address = 0;
    auto* string5 = &self->field_2C;
    string5->length = 0;
    string5->characters.address = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->dialogTable_3C.address = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48.field_0 = 0;
    self->field_48.field_4 = 0;
    self->field_48.field_8 = 0;
    string4->assign(string3);
    string5->assign(*string4);
    exe::VFS_ResolveExistingName(g_109CEEC, string5);
    struct { String part; u8 rest[16]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    String string{};
    string.construct(pointer<char>(kText_def));
    auto* characters = string.characters.get();
    auto* concat = exe::NativeString_Concat(exe::NativeString_Substring(string5, advance(&string2, 16), 0, string5->length - 4), advance(&string2, 8), &string);
    string2.assign(*concat);
    advance(&string2, 8)->destroy();
    advance(&string2, 16)->destroy();
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    DialogTable* dialogTable = pointer<DialogTable>(at<s32>(&string3, 8));
    if (!dialogTable) {
        auto* allocate2 = as<SoundStreamTable>(allocate(32u));
        string.length = addressOf(allocate2);
        DialogTable* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::SoundStreamTable_Construct(allocate2, &string2);
        }
        auto* dialogTable_3C = self->dialogTable_3C.get();
        if (dialogTable_3C) {
            letGo(dialogTable_3C);
            self->dialogTable_3C.address = 0;
        }
        self->dialogTable_3C.address = addressOf(construct);
        dialogTable = pointer<DialogTable>(at<s32>(&string3, 8));
    }
    else {
        auto* dialogTable_3C2 = self->dialogTable_3C.get();
        if (dialogTable_3C2 != dialogTable) {
            self->dialogTable_3C.address = addressOf(dialogTable);
            hold(dialogTable);
            if (dialogTable_3C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&dialogTable_3C2->field_4}) == 0) {
                callVirtual(dialogTable_3C2, 0);
            }
        }
    }
    auto* soundStreamControls = &self->field_48;
    exe::SoundStreamControls_Resize(soundStreamControls, self->dialogTable_3C->field_C);
    s32 value2 = 0;
    s32 value3 = 0;
    while (value2 < self->field_48.field_4) {
        Object_15* object = pointer<Object_15>(soundStreamControls->field_0 + value2 * 12);
        value3 = u16(value3 + 1);
        object->field_0 = 0.0f;
        object->field_4 = 0.0f;
        value2 = u16(value3);
    }
    string2.destroy();
    string3.destroy();
    if (dialogTable && call<s32>(imported(kImport_InterlockedDecrement), 0, {&dialogTable->field_4}) == 0) {
        callVirtual(dialogTable, 0);
    }
    return self;
}

// A87B60
s32 SoundSystem_GetStreamSpeakerLayout(SoundSystem* self) {
    return self->field_170;
}

// ---- functions whose arguments come in registers
void enter_A86F40(Cpu& c) { enterPrivate(c, 0, [&] { return SoundStream_RequestStop(incoming<SoundStream*>(c.ecx), incoming<String*>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundStream_Start), "auto_sound", "SoundStream_Start", GAME_MEMBER(SoundStream_Start)},
    {EXE_ROW(fn::files::BSP_SoundStreamControls_Resize), "auto_sound", "SoundStreamControls_Resize", GAME_MEMBER(SoundStreamControls_Resize)},
    {EXE_ROW(fn::sound::SoundStream_OnReady), "auto_sound", "SoundStream_OnReady", GAME_MEMBER(SoundStream_OnReady)},
    {s32(game::exe::fn::files::BSP_SoundStream_RequestStop), "auto_sound", "SoundStream_RequestStop", enter_A86F40},
    {EXE_ROW(fn::files::BSP_SoundStream_Construct), "auto_sound", "SoundStream_Construct", GAME_MEMBER(SoundStream_Construct)},
    {EXE_ROW(fn::sound::SoundSystem_GetStreamSpeakerLayout), "auto_sound", "SoundSystem_GetStreamSpeakerLayout", GAME_MEMBER(SoundSystem_GetStreamSpeakerLayout)},
};
extern "C" const x32::Fn k3a_00A867B0 = GAME_MEMBER(SoundStream_Start); extern "C" void k3_00A867B0(x32::Cpu& c) { k3a_00A867B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A868B0 = GAME_MEMBER(SoundStreamControls_Resize); extern "C" void k3_00A868B0(x32::Cpu& c) { k3a_00A868B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A877D0 = GAME_MEMBER(SoundStream_Construct); extern "C" void k3_00A877D0(x32::Cpu& c) { k3a_00A877D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A86F40 = &::game::xsounda867b0e::enter_A86F40; extern "C" void k3_00A86F40(x32::Cpu& c) { k3a_00A86F40(c); }   // K3 direct target (batch 6: adapter of this module)
