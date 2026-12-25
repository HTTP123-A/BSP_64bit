// xmenu733bb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu733bb0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu733bb0e {
namespace {
// 733C80
NarrativeEntry* NarrativeEntry_CopyConstruct(NarrativeEntry* self, NarrativeEntry* narrativeEntry) {
    auto* string = &self->field_4;
    auto* string2 = &narrativeEntry->field_4;
    self->field_0 = kTable_NarrativeList;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_C;
    auto* string4 = &narrativeEntry->field_C;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    self->field_14 = narrativeEntry->field_14;
    return self;
}

// 733E70
void CountdownCallbackHolder_Destruct(CountdownCallbackHolder* self) {
    self->field_0 = kTable_CountdownCallbackHolder;
    auto* luaVariantVector_24 = self->luaVariantVector_24.get();
    if (luaVariantVector_24) {
        exe::LuaVariantVector_Resize(luaVariantVector_24, 0);
        exe::free(luaVariantVector_24->data);
        exe::free_BF65AC(luaVariantVector_24);
        self->luaVariantVector_24.address = 0;
    }
    self->field_1C.destroy();
}

// 733F00
void NarrativeCallbackHolder_Destruct(NarrativeCallbackHolder* self) {
    self->field_0 = kTable_NarrativeCallbackHolder;
    auto* luaVariantVector_1C = self->luaVariantVector_1C.get();
    if (luaVariantVector_1C) {
        exe::LuaVariantVector_Resize(luaVariantVector_1C, 0);
        exe::free(luaVariantVector_1C->data);
        exe::free_BF65AC(luaVariantVector_1C);
        self->luaVariantVector_1C.address = 0;
    }
    self->field_14.destroy();
}

// 734D20
Object_17* function_734D20(Object_16* self, Object_17* object, s32 arg2, Object_18* object2) {
    checked::checkIteratorNode(arg2, addressOf(object2));
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::NarrativeEntry_Destruct(&object2->field_8);
        exe::free_BF65AC(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_NarrativeEntry_CopyConstruct), "auto_menu", "NarrativeEntry_CopyConstruct", GAME_MEMBER(NarrativeEntry_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_CountdownCallbackHolder_Destruct), "auto_menu", "CountdownCallbackHolder_Destruct", GAME_MEMBER(CountdownCallbackHolder_Destruct)},
    {EXE_ROW(fn::other::BSP_NarrativeCallbackHolder_Destruct), "auto_menu", "NarrativeCallbackHolder_Destruct", GAME_MEMBER(NarrativeCallbackHolder_Destruct)},
    {EXE_ROW(fn::menu::eraseText), "auto_menu", "function_734D20", GAME_MEMBER(function_734D20)},
};
extern "C" const x32::Fn k3a_00733C80 = GAME_MEMBER(NarrativeEntry_CopyConstruct); extern "C" void k3_00733C80(x32::Cpu& c) { k3a_00733C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00733E70 = GAME_MEMBER(CountdownCallbackHolder_Destruct); extern "C" void k3_00733E70(x32::Cpu& c) { k3a_00733E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00733F00 = GAME_MEMBER(NarrativeCallbackHolder_Destruct); extern "C" void k3_00733F00(x32::Cpu& c) { k3a_00733F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734D20 = GAME_MEMBER(function_734D20); extern "C" void k3_00734D20(x32::Cpu& c) { k3a_00734D20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
