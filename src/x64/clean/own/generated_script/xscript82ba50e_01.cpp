// xscript82ba50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript82ba50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript82ba50e {
namespace {
// 82BA50
void function_82BA50() {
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

// 82C6A0
s32 function_82C6A0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillN(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 82C6E0
void function_82C6E0(s32 i, s32 arg2) {
    for (; i != arg2; i += 16) exe::NativeStringPair_Destruct(i);
}

// 82D7F0
void function_82D7F0(Object_3* self, u32 arg1, Object_4* object) {
    Ref<Object_4> local2{};
    local2.address = addressOf(object);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 2) : 0u;
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (arg1 < u32(value_8 - value_4 >> 2)) {
                checked::checkIteratorRange(u32(value_4), u32(value_8));
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(u32(value_42), at<u32>(self, 8));
                Object_5 local{};
                local.field_4 = value_42;
                const s32 value2 = s32(u32(value_42) + arg1 * 4u);
                checked::checkIteratorPoint(self, u32(value2));
                exe::function_82C710(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 2;
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(u32(value_4), u32(value_82));
        exe::STL_Vector_InsertN(self, self, value_82, s32(arg1) - value3, &local2);
    }
    auto* local22 = local2.get();
    if (local22 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local22, 4)}) == 0) callVirtual(local22, 0);
}

// 839490
// to polish: 19 places without a name
SettingsRecord30* SettingsRecord30_Assign(SettingsRecord30* self, String* string) {
    as<String>(self)->assign(*string);
    const s32 global_CE221C = g_CE221C;
    self->field_8 = at<float>(string, 8);
    self->field_C = at<float>(string, 12);
    self->field_10 = at<u8>(string, 16);
    self->field_14 = at<float>(string, 20);
    self->field_18 = at<float>(string, 24);
    self->field_1C = at<float>(string, 28);
    self->field_20 = at<float>(string, 32);
    Object_8* object = pointer<Object_8>(at<s32>(string, 36));
    auto* child_24 = self->field_24.get();
    if (child_24 != object) {
        self->field_24.address = addressOf(object);
        if (object) call(u32(global_CE221C), 0, {advance(object, 4)});
        if (child_24 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_24, 4)}) == 0) callVirtual(child_24, 0);
    }
    Object_9* object2 = pointer<Object_9>(at<s32>(string, 40));
    auto* child_28 = self->field_28.get();
    if (child_28 != object2) {
        self->field_28.address = addressOf(object2);
        if (object2) call(u32(global_CE221C), 0, {advance(object2, 4)});
        if (child_28 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_28, 4)}) == 0) callVirtual(child_28, 0);
    }
    Object_10* object3 = pointer<Object_10>(at<s32>(string, 44));
    auto* child_2C = self->field_2C.get();
    if (child_2C != object3) {
        self->field_2C.address = addressOf(object3);
        if (object3) call(u32(global_CE221C), 0, {advance(object3, 4)});
        if (child_2C && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_2C, 4)}) == 0) callVirtual(child_2C, 0);
    }
    return self;
}

// 8397A0
SettingsKeyedString* SettingsKeyedString_CopyConstruct(SettingsKeyedString* self, Object_12* object) {
    auto* string = &self->field_4;
    auto* string2 = as<String>(advance(object, 4));
    self->field_0 = object->field_0;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_82BA50), "auto_script", "function_82BA50", GAME_STDCALL(function_82BA50)},
    {EXE_ROW(fn::script::fn_82C6A0), "auto_script", "function_82C6A0", GAME_MEMBER(function_82C6A0)},
    {EXE_ROW(fn::script::fn_82C6E0), "auto_script", "function_82C6E0", GAME_STDCALL(function_82C6E0)},
    {EXE_ROW(fn::script::fn_82D7F0), "auto_script", "function_82D7F0", GAME_MEMBER(function_82D7F0)},
    {EXE_ROW(fn::other::BSP_SettingsRecord30_Assign), "auto_script", "SettingsRecord30_Assign", GAME_MEMBER(SettingsRecord30_Assign)},
    {EXE_ROW(fn::other::BSP_SettingsKeyedString_CopyConstruct), "auto_script", "SettingsKeyedString_CopyConstruct", GAME_MEMBER(SettingsKeyedString_CopyConstruct)},
};
extern "C" const x32::Fn k3a_0082BA50 = GAME_STDCALL(function_82BA50); extern "C" void k3_0082BA50(x32::Cpu& c) { k3a_0082BA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082C6A0 = GAME_MEMBER(function_82C6A0); extern "C" void k3_0082C6A0(x32::Cpu& c) { k3a_0082C6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082C6E0 = GAME_STDCALL(function_82C6E0); extern "C" void k3_0082C6E0(x32::Cpu& c) { k3a_0082C6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082D7F0 = GAME_MEMBER(function_82D7F0); extern "C" void k3_0082D7F0(x32::Cpu& c) { k3a_0082D7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00839490 = GAME_MEMBER(SettingsRecord30_Assign); extern "C" void k3_00839490(x32::Cpu& c) { k3a_00839490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008397A0 = GAME_MEMBER(SettingsKeyedString_CopyConstruct); extern "C" void k3_008397A0(x32::Cpu& c) { k3a_008397A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
