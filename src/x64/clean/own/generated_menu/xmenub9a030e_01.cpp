// xmenub9a030e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenub9a030e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenub9a030e {
namespace {
// B9A030
void SystemParameters_SetSlot0(SystemParameters* self, float x1, float x2, float x3, float x4) {
    auto* object = &self->field_3BC;
    object->field_4 = x2;
    object->field_8 = x3;
    object->field_C = x4;
    object->field_0 = x1 / 1e+03f;
    exe::SystemParameters_PublishSlot(0, object);
}

// B9A080
void SystemParameters_SetSlot2(SystemParameters* self, float x1, float x2, float x3) {
    auto* object = &self->field_5D0;
    object->field_0 = x1;
    self->field_5D0.field_4 = x2;
    self->field_5D0.field_8 = x3;
    self->field_5D0.field_C = 1.0f;
    exe::SystemParameters_PublishSlot(2, object);
}

// B9A0D0
void SystemParameters_SetSlot3AndReciprocal(SystemParameters* self, float x1, float x2, float x3) {
    auto* object = &self->field_5E0;
    object->field_0 = x1;
    self->field_5E0.field_4 = x2;
    self->field_5E0.field_8 = x3;
    self->field_5E0.field_C = 1.0f;
    self->field_5F0 = 1.0f / x1;
    exe::SystemParameters_PublishSlot(3, object);
}

// B9A130
void SystemParameters_SetSlot1(SystemParameters* self, float x1, float x2) {
    auto* object = &self->field_3CC;
    object->field_4 = x2;
    object->field_8 = 0.0f;
    object->field_C = 1.0f;
    object->field_0 = x1 / 1e+03f;
    exe::SystemParameters_PublishSlot(1, object);
}

// B9A3D0
s32 TaggedLeaf_ReadDword00BC(TaggedLeaf* self) {
    return self->field_BC;
}

// BD1E80
StringBuilder* StringBuilder_AppendPointer(StringBuilder* self, s32 arg1) {
    u32 local[16]{};
    exe::sprintf(local, kText__0x_p, arg1);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, s32(std::strlen(as<char>(local))), 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, local, u32(length2 + 1));
    if (length2 != 0) {
        const s32 value_0 = self->field_0;
        exe::NativeString_Resize(self, length2 + value_0, 1);
        std::memcpy(pointer<void>(self->field_4 + value_0), characters, u32(length2));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// BD2FD0
void RandomThreads_Seed(RandomThreads* self, s32 extra) {
    exe::RandomState_Seed(exe::RandomThreads_GetState(self), extra);
}

// BDF950
// to polish: 8 places without a name, block left with break
void FileBlock_PrepareIdentifier(FileBlock* self) {
    auto* string7 = &self->field_14;
    s32 value = 0;
    for (;;) {
        auto* characters = string7->characters.get();
        if (!characters) break;
        const s32 length2 = string7->length;
        if (length2 == 0) break;
        if (value >= 0) {
            if (u32(value) > u32(length2)) break;
        }
        else {
            value = 0;
        }
        value = exe::strcspn(characters + value, kText_x) + value;
        if (value == string7->length || value == -1) break;
        self->field_14.characters.get()[value] = 95;
    }
    if (u32(string7->length) <= 32u) return;
    Object_9 local{};
    local.field_0.address = 0;
    local.field_4 = 0;
    local.field_8 = 0;
    exe::String_SplitNonemptyOnByte(string7, 95, &local);
    const s32 value_4 = local.field_4;
    String string4{};
    String string5{};
    String string6{};
    if (value_4 >= 3 && value_4 * 3 - 1 <= 32) {
        exe::NativeString_AssignCString(string7, s32(game::exe::var::strings::empty));
        String string{};
        String string2{};
        String string3{};
        s32 value2{};
        if (local.field_4 - 1 <= 0) {
            value2 = 0;
        }
        else {
            value2 = 0;
            s32 length3{};
            s32 length4{};
            char* singleton{};
            s32 length5{};
            char* characters2{};
            s32 length6{};
            s32 length7{};
            String* concat{};
            String* concat2{};
            do {
                u8* p = pointer<u8>(at<s32>(local.field_0, value2 * 8 + 4));
                if (!p) p = pointer<u8>(game::exe::var::data::data_109CEF0);
                do {
                    if (exe::function_BF8417(p) == 0) {
                        exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE7890));
                        concat2 = exe::NativeString_Concat(exe::NativeString_ConstructByte(&string6, *pointer<u8>(at<s32>(local.field_0, value2 * 8 + 4))), &string5, &string2);
                        length5 = concat2->length;
                        if (length5 != 0) {
                            length7 = string7->length;
                            exe::NativeString_Resize(string7, length5 + length7, 1);
                            std::memcpy(string7->characters.get() + length7, concat2->characters.get(), u32(length5));
                        }
                        string5.destroy();
                        string6.destroy();
                        characters2 = string2.characters.get();
                        if (!characters2) break;
                        length3 = string2.length;
                    }
                    else {
                        exe::NativeString_Assign(&string, s32(game::exe::var::rdata::rdata_CE7890));
                        concat = exe::NativeString_Concat(exe::NativeString_CopyConstruct(&string4, local.field_0.get() + value2), &string3, &string);
                        length4 = concat->length;
                        if (length4 != 0) {
                            length6 = string7->length;
                            exe::NativeString_Resize(string7, length4 + length6, 1);
                            std::memcpy(string7->characters.get() + length6, concat->characters.get(), u32(length4));
                        }
                        string3.destroy();
                        string4.destroy();
                        characters2 = string.characters.get();
                        if (!characters2) break;
                        length3 = string.length;
                    }
                    singleton = exe::SizedStoragePool_GetSingleton(characters2);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, length3 + 1, 1);
                } while (false);
                ++value2;
            } while (value2 < local.field_4 - 1);
        }
        u8* p2 = pointer<u8>(at<s32>(local.field_0, value2 * 8 + 4));
        const s32 value3 = value2 * 8;
        if (!p2) p2 = pointer<u8>(game::exe::var::data::data_109CEF0);
        if (exe::function_BF8417(p2) == 0) {
            exe::NativeString_AppendByte(string7, *pointer<u8>(at<s32>(local.field_0, value3 + 4)));
        }
        else {
            auto* child_0 = local.field_0.get();
            const s32 value4 = at<s32>(child_0, value3);
            auto* object = as<Object_11>(&child_0->items_0[value3]);
            if (value4 != 0) {
                const s32 length8 = string7->length;
                exe::NativeString_Resize(string7, value4 + length8, 1);
                std::memcpy(string7->characters.get() + length8, pointer<void>(object->field_4), u32(value4));
            }
        }
    }
    else {
        auto* substring = exe::NativeString_Substring(string7, &string4, -64, 64);
        auto* concat3 = exe::NativeString_Concat(exe::NativeString_Substring(string7, &string5, 0, 64), &string6, substring);
        string7->assign(*concat3);
        string6.destroy();
        string5.destroy();
        string4.destroy();
    }
    exe::NativeStringVector_Resize(&local, 0);
    exe::free(local.field_0);
}

// BE0AE0
FileBlockScope* FileBlockScope_Construct(FileBlockScope* self, String* string, s32 arg2) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_0 = kTable_FileBlock;
    auto* string2 = &self->field_14;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    exe::FileBlock_PrepareIdentifier(self);
    exe::VFS_EnterFileBlock(g_109CEEC, string2, arg2);
    return self;
}

// BE8CA0
String* DebugFeatureOwner_CopySelectedProfileName(DebugFeatureOwner* self, String* string) {
    auto* child_30 = self->field_30.get();
    string->length = 0;
    string->characters.address = 0;
    string->assign(*child_30);
    return string;
}

// BEC7B0
Object_14* TextQueue_CreateNode(s32 arg1, s32 arg2, u16* to) {
    auto* allocate2 = as<Object_14>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// BECDA0
Win32Platform* Win32Platform_Construct(Win32Platform* self) {
    exe::WindowPlatformBase_Construct(self);
    auto* object = &self->field_174;
    self->field_0 = kTable_Win32Platform;
    object->field_4 = exe::TextQueue_CreateSentinel();
    object->field_8 = 0;
    self->loopFinished = 0;
    self->field_D = 0;
    self->field_30 = 0;
    self->field_40 = 0;
    self->field_41 = 0;
    self->field_42 = 0;
    self->field_43 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_170 = 0;
    self->field_181 = 0;
    self->field_180 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::look0), "auto_menu", "SystemParameters_SetSlot0", GAME_MEMBER(SystemParameters_SetSlot0)},
    {EXE_ROW(fn::ocean::look2), "auto_menu", "SystemParameters_SetSlot2", GAME_MEMBER(SystemParameters_SetSlot2)},
    {EXE_ROW(fn::ocean::look3), "auto_menu", "SystemParameters_SetSlot3AndReciprocal", GAME_MEMBER(SystemParameters_SetSlot3AndReciprocal)},
    {EXE_ROW(fn::ocean::look1), "auto_menu", "SystemParameters_SetSlot1", GAME_MEMBER(SystemParameters_SetSlot1)},
    {EXE_ROW(fn::menu::TaggedLeaf_ReadDword00BC), "auto_menu", "TaggedLeaf_ReadDword00BC", GAME_MEMBER(TaggedLeaf_ReadDword00BC)},
    {EXE_ROW(fn::other::BSP_StringBuilder_AppendPointer), "auto_menu", "StringBuilder_AppendPointer", GAME_MEMBER(StringBuilder_AppendPointer)},
    {EXE_ROW(fn::other::BSP_RandomThreads_Seed), "auto_menu", "RandomThreads_Seed", GAME_REGISTERS(RandomThreads_Seed)},
    {EXE_ROW(fn::other::BSP_FileBlock_PrepareIdentifier), "auto_menu", "FileBlock_PrepareIdentifier", GAME_MEMBER(FileBlock_PrepareIdentifier)},
    {EXE_ROW(fn::other::BSP_FileBlockScope_Construct), "auto_menu", "FileBlockScope_Construct", GAME_MEMBER(FileBlockScope_Construct)},
    {EXE_ROW(fn::other::BSP_DebugFeatureOwner_CopySelectedProfileName), "auto_menu", "DebugFeatureOwner_CopySelectedProfileName", GAME_MEMBER(DebugFeatureOwner_CopySelectedProfileName)},
    {EXE_ROW(fn::hud::BSP_TextQueue_CreateNode), "auto_menu", "TextQueue_CreateNode", GAME_STDCALL(TextQueue_CreateNode)},
    {EXE_ROW(fn::other::BSP_Win32Platform_Construct), "auto_menu", "Win32Platform_Construct", GAME_MEMBER(Win32Platform_Construct)},
};
extern "C" const x32::Fn k3a_00BD1E80 = GAME_MEMBER(StringBuilder_AppendPointer); extern "C" void k3_00BD1E80(x32::Cpu& c) { k3a_00BD1E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD2FD0 = GAME_REGISTERS(RandomThreads_Seed); extern "C" void k3_00BD2FD0(x32::Cpu& c) { k3a_00BD2FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDF950 = GAME_MEMBER(FileBlock_PrepareIdentifier); extern "C" void k3_00BDF950(x32::Cpu& c) { k3a_00BDF950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE0AE0 = GAME_MEMBER(FileBlockScope_Construct); extern "C" void k3_00BE0AE0(x32::Cpu& c) { k3a_00BE0AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE8CA0 = GAME_MEMBER(DebugFeatureOwner_CopySelectedProfileName); extern "C" void k3_00BE8CA0(x32::Cpu& c) { k3a_00BE8CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEC7B0 = GAME_STDCALL(TextQueue_CreateNode); extern "C" void k3_00BEC7B0(x32::Cpu& c) { k3a_00BEC7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BECDA0 = GAME_MEMBER(Win32Platform_Construct); extern "C" void k3_00BECDA0(x32::Cpu& c) { k3a_00BECDA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
