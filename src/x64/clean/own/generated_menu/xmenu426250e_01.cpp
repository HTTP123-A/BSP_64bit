// xmenu426250e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu426250e_calls.h"
#include "own/camera_input/view_bridge.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu426250e {
namespace {
// 426250
ProfileHintsOwner* ProfileHintsOwner_Construct(ProfileHintsOwner* self) {
    self->field_0 = kText_cB;
    self->field_8 = 0;
    self->field_C = 50;
    self->field_10 = 0;
    self->field_24 = 0;
    String string{};
    string.construct(pointer<char>(kText_auto__log));
    string.destroy();
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_30 = -1;
    return self;
}

// 427040
void AutoLog_Memory(s32 extra) {
    String string{};
    string.construct(pointer<char>(kText_Memory));
    exe::AutoLog_Group(&string);
    string.destroy();
    struct { StringBuilder part; u8 rest[20]; } stringBuilder_{};
    StringBuilder& stringBuilder = stringBuilder_.part;
    exe::StringBuilder_AppendCString(exe::StringBuilder_Construct(&stringBuilder), extra, kText_ENDGROUP);
    exe::StringBuilder_Destroy(&stringBuilder);
}

// 42A930
u8 function_42A930(Object_4* self, s32 extra) {
    ::camera_input::mover(self).shake = self->field_1C0 = 0.0f;
    return u8(extra);
}

// 4356F0
void VehicleClassRegistry_ResetIndexTables(VehicleClassRegistry* self) {
    auto* object = &self->field_2010;
    u32 value = 0u;
    for (;;) {
        at<s32>(object, -8192) = value;
        object->field_0 = value;
        ++value;
        object = advance(object, 4);
        if (value >= 2048u) return;
    }
}

// 436490
void NativeStringAt0C_DestroyStorage(s32 value) {
    as<String>(pointer<void>(value + 12))->destroy();
}

// 4394F0
s32 function_4394F0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 439AC0
// to be polished: plain form, because: takes a list of arguments
void enter_439AC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    ecx = arg1;
    eax = entry + 8;
    word4 = eax;
    word8 = ecx;
    wordC = 0x400u;
    word10 = game::exe::var::data::data_E177E8;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7289, game::exe::fn::other::BSP_String_FormatStatic + 0x19);
    eax = game::exe::var::data::data_E177E8;
    c.esp = entry + 4; return;
}

// 43A870
s32 Camera_ProjectWorldToScreenXY(Camera* self, Object_10* out, s32 a, s32 b) {
    struct { Object_11 part; u8 rest[4]; } local_{};
    Object_11& local = local_.part;
    const s32 projectWorldToScreen = exe::Camera_ProjectWorldToScreen(self, &local, a, b);
    out->field_0 = local.field_0;
    out->field_4 = local.field_4;
    return projectWorldToScreen;
}

// 43CC20
// to polish: block left with break
Text* Text_FormatPlayTime(Text* self, float x1) {
    struct { FixedStringBuilder part; u8 rest[8]; } fixedStringBuilder_{};
    FixedStringBuilder& fixedStringBuilder = fixedStringBuilder_.part;
    exe::FixedStringBuilder_Construct(&fixedStringBuilder, 128);
    const s32 value = s32(x1);
    if (value >= 3600) {
        const s32 value2 = value / 3600;
        exe::FixedStringBuilder_AppendCString(exe::FixedStringBuilder_AppendInteger(exe::FixedStringBuilder_AppendCString(&fixedStringBuilder, s32(game::exe::var::strings::dot)), value2), kText_x_____);
    }
    const s32 value3 = value / 60;
    const s32 value4 = value3;
    const s32 value5 = value4 % 60;
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    String string3{};
    String string4{};
    if (value >= 3600 && value5 < 10) {
        auto* concatInt = exe::NativeString_ConcatInt(exe::NativeString_Assign(&string4, s32(game::exe::var::rdata::rdata_CE43BC)), &string3, value5);
        string2.assign(*concatInt);
        string3.destroy();
    }
    else {
        auto* fromInt = exe::NativeString_FromInt(&string4, value5);
        string2.assign(*fromInt);
    }
    string4.destroy();
    String string{};
    do {
        exe::FixedStringBuilder_AppendCString(exe::FixedStringBuilder_AppendNativeString(exe::FixedStringBuilder_AppendCString(&fixedStringBuilder, s32(game::exe::var::strings::dot)), &string2), kText_x_____);
        const s32 value6 = value - value4 * 60;
        string.length = 0;
        string.characters.address = 0;
        s32 length2{};
        char* characters{};
        if (value6 >= 10) {
            auto* fromInt2 = exe::NativeString_FromInt(&string4, value6);
            string.assign(*fromInt2);
            characters = string4.characters.get();
            if (!characters) break;
            length2 = string4.length;
        }
        else {
            auto* concatInt2 = exe::NativeString_ConcatInt(exe::NativeString_Assign(&string3, s32(game::exe::var::rdata::rdata_CE43BC)), &string4, value6);
            string.assign(*concatInt2);
            string4.destroy();
            characters = string3.characters.get();
            if (!characters) break;
            length2 = string3.length;
        }
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    } while (false);
    exe::FixedStringBuilder_AppendNativeString(exe::FixedStringBuilder_AppendCString(&fixedStringBuilder, s32(game::exe::var::strings::dot)), &string);
    exe::NativeString_Assign(self, fixedStringBuilder.field_4);
    string.destroy();
    string2.destroy();
    exe::FixedStringBuilder_Destruct(&fixedStringBuilder);
    return self;
}

// 441440
void function_441440() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// ---- functions whose arguments come in registers
void enter_427040(Cpu& c) { enterPrivate(c, 0, [&] { return AutoLog_Memory(incoming<s32>(c.ebx)); }); }
void enter_42A930(Cpu& c) { enterPrivate(c, 0, [&] { return function_42A930(incoming<Object_4*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::ProfileHintsOwner_Construct), "auto_menu", "ProfileHintsOwner_Construct", GAME_MEMBER(ProfileHintsOwner_Construct)},
    {s32(game::exe::fn::other::BSP_AutoLog_Memory), "auto_menu", "AutoLog_Memory", enter_427040},
    {s32(game::exe::fn::menu::fn_42A930), "auto_menu", "function_42A930", enter_42A930},
    {EXE_ROW(fn::other::BSP_VehicleClassRegistry_ResetIndexTables), "auto_menu", "VehicleClassRegistry_ResetIndexTables", GAME_MEMBER(VehicleClassRegistry_ResetIndexTables)},
    {EXE_ROW(fn::other::BSP_NativeStringAt0C_DestroyStorage_00436490), "auto_menu", "NativeStringAt0C_DestroyStorage", GAME_MEMBER(NativeStringAt0C_DestroyStorage)},
    {EXE_ROW(fn::menu::function_4394F0), "auto_menu", "function_4394F0", GAME_MEMBER(function_4394F0)},
    {s32(game::exe::fn::other::BSP_String_FormatStatic), "auto_menu", "String_FormatStatic", enter_439AC0},
    {EXE_ROW(fn::camera::BSP_Camera_ProjectWorldToScreenXY), "auto_menu", "Camera_ProjectWorldToScreenXY", GAME_REGISTERS(Camera_ProjectWorldToScreenXY)},
    {EXE_ROW(fn::hud::BSP_Text_FormatPlayTime), "auto_menu", "Text_FormatPlayTime", GAME_MEMBER(Text_FormatPlayTime)},
    {EXE_ROW(fn::menu::fn_441440), "auto_menu", "function_441440", GAME_STDCALL(function_441440)},
};
extern "C" const x32::Fn k3a_00436490 = GAME_MEMBER(NativeStringAt0C_DestroyStorage); extern "C" void k3_00436490(x32::Cpu& c) { k3a_00436490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043A870 = GAME_REGISTERS(Camera_ProjectWorldToScreenXY); extern "C" void k3_0043A870(x32::Cpu& c) { k3a_0043A870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00441440 = GAME_STDCALL(function_441440); extern "C" void k3_00441440(x32::Cpu& c) { k3a_00441440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004356F0 = GAME_MEMBER(VehicleClassRegistry_ResetIndexTables); extern "C" void k3_004356F0(x32::Cpu& c) { k3a_004356F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00427040 = &::game::xmenu426250e::enter_427040; extern "C" void k3_00427040(x32::Cpu& c) { k3a_00427040(c); }   // K3 direct target (batch 6: adapter of this module)
