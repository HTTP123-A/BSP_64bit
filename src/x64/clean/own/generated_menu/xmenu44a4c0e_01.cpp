// xmenu44a4c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu44a4c0e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu44a4c0e {
namespace {
// 44A4C0
s32 DialogCommandSetPanel_Read(DialogCommand* self, Object_2* object) {
    auto* p = &self->field_4;
    callVirtual(object, 3, {0, kText_panel, 1, p, 1, 1});
    *p = 0;
    callVirtual(object, 4, {0, kText_name, 0, &self->value});
    return callVirtual<s32>(object, 4, {0, kText_character, 0, &self->field_10});
}

// 44B3B0
s32 DialogCommandSetPanel_GetType() {
    return 1;
}

// 44B450
void DialogCommandSetPanel_Destruct(DialogCommandSetPanel* self) {
    self->field_10.destroy();
    self->field_8.destroy();
    self->field_0 = kTable_DialogCommandHidePanel;
}

// 44BA00
Object_6* PanelSequenceMap_Find(PanelSequenceMap* self, Object_6* object, s32 arg2) {
    const s32 result = exe::function_44A790(self, arg2);
    Object_7 local{};
    local.field_4 = result;
    checked::checkIterator(self != nullptr);
    const s32 head = self->head;
    local.panelSequenceMap_0.address = addressOf(self);
    Object_7 local2{};
    Object_7* object2{};
    if (result != head && !exe::NativeString_LessCaseInsensitive(arg2, result + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->head;
        local2.panelSequenceMap_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_4 = object2->field_4;
    object->panelSequenceMap_0.address = object2->panelSequenceMap_0.address;
    object->field_4 = value_4;
    return object;
}

// 44C390
void PanelSequence_SelectCurrent(PanelSequence* self) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 0, 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(length2 + 1));
    auto* string2 = &self->states;
    s32 stricmp{};
    if (self->states.length == 0) {
        stricmp = length2 != 0 ? -1 : 0;
    }
    else if (length2 == 0) {
        stricmp = 1;
    }
    else {
        stricmp = exe::stricmp(string2->characters, characters);
    }
    const bool yes = stricmp != 0;
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    if (!yes) {
        string.length = 0;
        string.characters.address = 0;
        auto* object = &self->field_1C;
        auto* child_0 = object->field_4->field_0.get();
        Object_10 local{};
        local.field_4.address = addressOf(child_0);
        local.field_0.address = addressOf(object);
        float x_18 = -1e+10f;
        float x_1C{};
        for (;;) {
            auto* child_4 = object->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object));
            if (child_0 == child_4) break;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            const float x_182 = child_0->field_18;
            if (x_182 > x_18 || (x_182 == x_18 && x_1C > child_0->field_1C)) {
                checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                auto* string3 = &child_0->field_C;
                string.assign(*string3);
                x_18 = child_0->field_18;
                x_1C = child_0->field_1C;
            }
            exe::function_448C10(&local);
            child_0 = local.field_4.get();
        }
        string2->assign(string);
        string.destroy();
    }
}

// 44C620
PanelSequenceSlot* PanelSequenceSlot_CopyConstruct(PanelSequenceSlot* self, Object_14* object) {
    auto* string = &self->field_4;
    auto* string2 = as<String>(advance(object, 4));
    self->active00 = object->field_0;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_C;
    auto* string4 = &object->field_C;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    return self;
}

// 44D1E0
void function_44D1E0() {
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

// 44D250
void function_44D250() {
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

// 44D8D0
void function_44D8D0(PanelSequenceSlot* panelSequenceSlot, PanelSequenceSlot* panelSequenceSlot2, s32 arg3) {
    for (; panelSequenceSlot != panelSequenceSlot2; ++panelSequenceSlot) exe::PanelSequenceSlot_Assign(panelSequenceSlot, arg3);
}

// 44DC40
Object_17* function_44DC40(Object_17* self, Object_18* src) {
    const s32 value_4 = src->field_4;
    auto* bad_alloc_std = value_4 != 0 ? pointer<Bad_alloc_std>(src->field_8 - value_4 >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_44D1E0();
    const s32 result = exe::function_449330(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = src->field_8;
    checked::checkIteratorRange(src->field_4, value_8);
    const s32 value_42 = src->field_4;
    checked::checkIteratorRange(value_42, src->field_8);
    const s32 value_43 = self->field_4;
    const s32 value = value_8 - value_42 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + value_43;
    if (value != 0) exe::memmove_s(value_43, value2, value_42, value2);
    self->field_8 = value3;
    return self;
}

// 44E770
s32 function_44E770(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_44D900(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 20;
}

// 44EC00
void* PanelPalette_ValueForKey(PanelPalette* self, s32* to) {
    auto* node = self->node.get();
    auto* child_4 = node->field_4.get();
    if (child_4->field_21 == 0) {
        const s32 to2 = *to;
        do {
            if (child_4->field_C >= to2) {
                auto* child_0 = child_4->field_0.get();
                node = child_4;
                child_4 = child_0;
            }
            else {
                child_4 = child_4->field_8.get();
            }
        } while (child_4->field_21 == 0);
    }
    Object_21 local{};
    Object_22 local2{};
    if (node == self->node.get() || *to < node->field_C) {
        const s32 to3 = *to;
        local2.field_4 = local.field_0;
        local2.field_0 = to3;
        local2.field_C = local.field_8;
        local2.field_8 = local.field_4;
        local2.field_10 = local.field_C;
        auto* insertHint = exe::PanelPalette_InsertHint(self, &local, self, node, &local2);
        self = insertHint->panelPalette_0.get();
        node = insertHint->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(node));
    return &node->field_10;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::DialogCommandSetPanel_Read), "auto_menu", "DialogCommandSetPanel_Read", GAME_MEMBER(DialogCommandSetPanel_Read)},
    {EXE_ROW(fn::menu::DialogCommandSetPanel_GetType), "auto_menu", "DialogCommandSetPanel_GetType", GAME_STDCALL(DialogCommandSetPanel_GetType)},
    {EXE_ROW(fn::menu::DialogCommandSetPanel_Destruct), "auto_menu", "DialogCommandSetPanel_Destruct", GAME_MEMBER(DialogCommandSetPanel_Destruct)},
    {EXE_ROW(fn::other::BSP_PanelSequenceMap_Find), "auto_menu", "PanelSequenceMap_Find", GAME_MEMBER(PanelSequenceMap_Find)},
    {EXE_ROW(fn::menu::PanelSequence_SelectCurrent), "auto_menu", "PanelSequence_SelectCurrent", GAME_MEMBER(PanelSequence_SelectCurrent)},
    {EXE_ROW(fn::other::BSP_PanelSequenceSlot_CopyConstruct), "auto_menu", "PanelSequenceSlot_CopyConstruct", GAME_MEMBER(PanelSequenceSlot_CopyConstruct)},
    {EXE_ROW(fn::menu::fn_44D1E0), "auto_menu", "function_44D1E0", GAME_STDCALL(function_44D1E0)},
    {EXE_ROW(fn::menu::fn_44D250), "auto_menu", "function_44D250", GAME_STDCALL(function_44D250)},
    {EXE_ROW(fn::menu::fn_44D8D0), "auto_menu", "function_44D8D0", GAME_CDECL(function_44D8D0)},
    {EXE_ROW(fn::menu::fn_44DC40), "auto_menu", "function_44DC40", GAME_MEMBER(function_44DC40)},
    {EXE_ROW(fn::menu::fn_44E770), "auto_menu", "function_44E770", GAME_MEMBER(function_44E770)},
    {EXE_ROW(fn::other::BSP_PanelPalette_ValueForKey), "auto_menu", "PanelPalette_ValueForKey", GAME_MEMBER(PanelPalette_ValueForKey)},
};
extern "C" const x32::Fn k3a_0044BA00 = GAME_MEMBER(PanelSequenceMap_Find); extern "C" void k3_0044BA00(x32::Cpu& c) { k3a_0044BA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044C620 = GAME_MEMBER(PanelSequenceSlot_CopyConstruct); extern "C" void k3_0044C620(x32::Cpu& c) { k3a_0044C620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044D1E0 = GAME_STDCALL(function_44D1E0); extern "C" void k3_0044D1E0(x32::Cpu& c) { k3a_0044D1E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044D250 = GAME_STDCALL(function_44D250); extern "C" void k3_0044D250(x32::Cpu& c) { k3a_0044D250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044D8D0 = GAME_CDECL(function_44D8D0); extern "C" void k3_0044D8D0(x32::Cpu& c) { k3a_0044D8D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044DC40 = GAME_MEMBER(function_44DC40); extern "C" void k3_0044DC40(x32::Cpu& c) { k3a_0044DC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044E770 = GAME_MEMBER(function_44E770); extern "C" void k3_0044E770(x32::Cpu& c) { k3a_0044E770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044EC00 = GAME_MEMBER(PanelPalette_ValueForKey); extern "C" void k3_0044EC00(x32::Cpu& c) { k3a_0044EC00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
