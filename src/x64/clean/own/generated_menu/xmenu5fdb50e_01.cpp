// xmenu5fdb50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5fdb50e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5fdb50e {
namespace {
// 5FDB50
// to polish: 4 places without a name
u8* HudPauseScreen_HandleGuiEvent(HudPauseScreen* self, Object_5* object) {
    if (callVirtual<s32>(object, 23) != 3) {
        if (object == self->field_70.get()) {
            exe::GuiScroller_BeginThumbDrag(&self->field_90);
        }
        else if (object == self->objectiveListSize.get()) {
            exe::GuiScroller_ScrollTowardEnd(&self->field_90, 0.5f);
        }
        else if (object == self->objectiveListHead.get()) exe::GuiScroller_ScrollTowardStart(&self->field_90, 0.5f);
        if (callVirtual<s32>(object, 23) == 6) return callVirtual<u8*>(object, 34, {2, 0, 1.0f});
        auto* result = callVirtual<u8*>(object, 23);
        if (result != pointer<u8>(0x12)) return result;
        auto* result2 = callVirtual<u8*>(object, 33, {2});
        return result2;
    }
    callVirtual(object, 19, {1.0f});
    auto* child_4 = object->field_EC.field_4.get();
    auto* object2 = &object->field_EC;
    if (!child_4) child_4 = pointer<u8>(game::exe::var::data::emptyWideRowText);
    if (*child_4 == 162) {
        const s32 stringListSize = self->stringListSize;
        Object_7* object3 = pointer<Object_7>(at<s32>(self, -4));
        const s32 inst = exe::STL_inst(stringListSize);
        return call<u8*>(u32(object3->field_4), advance(self, -4), {inst, stringListSize});
    }
    auto* child_42 = object2->field_4.get();
    if (!child_42) child_42 = pointer<u8>(game::exe::var::data::emptyWideRowText);
    if (*child_42 == 183) return child_42;
    auto* child_43 = object2->field_4.get();
    if (!child_43) child_43 = pointer<u8>(game::exe::var::data::emptyWideRowText);
    if (*child_43 == 184) return child_43;
    auto* child_44 = object2->field_4.get();
    if (!child_44) child_44 = pointer<u8>(game::exe::var::data::emptyWideRowText);
    if (*child_44 != 163) return child_44;
    g_E19660 = 0;
    return exe::HudPauseScreen_Resume(advance(self, -12));
}

// 5FDCA0
IdNamePair* IdNamePair_Construct(IdNamePair* self, s32* to, String* string) {
    auto* string2 = &self->field_4;
    self->field_0 = *to;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

// 5FE010
// to polish: 17 places without a name
HintDefinition* HintDefinition_CopyConstruct(HintDefinition* self, String* string) {
    self->title = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = &self->type;
    auto* string3 = advance(string, 8);
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string3);
    auto* string4 = &self->description;
    auto* string5 = advance(string, 16);
    string4->length = 0;
    string4->characters.address = 0;
    string4->assign(*string5);
    auto* string6 = &self->luaCommand;
    auto* string7 = advance(string, 24);
    string6->length = 0;
    string6->characters.address = 0;
    string6->assign(*string7);
    auto* string8 = &self->alliedTitle;
    auto* string9 = advance(string, 32);
    string8->length = 0;
    string8->characters.address = 0;
    string8->assign(*string9);
    auto* string10 = &self->alliedLuaCommand;
    auto* string11 = advance(string, 40);
    string10->length = 0;
    string10->characters.address = 0;
    string10->assign(*string11);
    auto* string12 = &self->alliedDescription;
    auto* string13 = advance(string, 48);
    string12->length = 0;
    string12->characters.address = 0;
    string12->assign(*string13);
    auto* string14 = &self->japaneseTitle;
    auto* string15 = advance(string, 56);
    string14->length = 0;
    string14->characters.address = 0;
    string14->assign(*string15);
    auto* string16 = &self->japaneseLuaCommand;
    auto* string17 = advance(string, 64);
    string16->length = 0;
    string16->characters.address = 0;
    string16->assign(*string17);
    auto* string18 = &self->japaneseDescription;
    auto* string19 = advance(string, 72);
    string18->length = 0;
    string18->characters.address = 0;
    string18->assign(*string19);
    self->field_50 = at<u8>(string, 80);
    exe::function_BF9A96(&self->titleDescList, advance(string, 84), 24, 8, kFunction_HintDefinition_CopyConstruct, kFunction_HintDefinitionRecord_Destruct);
    self->critical = at<u8>(string, 276);
    self->hidden = at<u8>(string, 277);
    auto* string20 = &self->repeatMode;
    auto* string21 = advance(string, 280);
    self->missionSpecific = at<u8>(string, 278);
    string20->length = 0;
    string20->characters.address = 0;
    string20->assign(*string21);
    self->cooldownTime = at<s32>(string, 288);
    self->duration = at<s32>(string, 292);
    return self;
}

// 5FE370
NamedValue* NamedValue_ConstructFromString(NamedValue* self, String* string, String* string2) {
    self->name = 0;
    self->value = 0;
    as<String>(self)->assign(*string);
    exe::HintDefinition_CopyConstruct(&self->field_8, string2);
    return self;
}

// 5FE430
// to polish: 2 places without a name
String* NativeStringRecord_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::HintDefinition_CopyConstruct(advance(self, 8), advance(string, 8));
    return self;
}

// 5FE8B0
void function_5FE8B0(RenderAliasList* self, String* key) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    s32 length2{};
    if (&string == key) {
        length2 = 0;
    }
    else {
        exe::NativeString_Resize(&string, key->length, 1);
        length2 = string.length;
        if (key->length != 0) std::memcpy(string.characters.get(), key->characters.get(), u32(length2));
    }
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* renderAliasList_0 = self;
    u32 local[2]{};
    for (;;) {
        checked::checkIteratorOwner(addressOf(renderAliasList_0), addressOf(self));
        if (child_0 == child_4) break;
        checked::checkIteratorNode(addressOf(renderAliasList_0), addressOf(child_0));
        const s32 value_8 = child_0->field_8;
        if (value_8 == length2) {
            s32 stricmp{};
            if (value_8 == 0) {
                stricmp = length2 != 0 ? -1 : 0;
            }
            else if (length2 == 0) {
                stricmp = length2 + 1;
            }
            else {
                stricmp = exe::stricmp(child_0->field_C, string.characters);
            }
            if (stricmp == 0) {
                auto* eraseNode = exe::RenderAliasList_EraseNode(self, local, renderAliasList_0, child_0);
                renderAliasList_0 = eraseNode->renderAliasList_0.get();
                child_0 = eraseNode->field_4.get();
                continue;
            }
        }
        checked::checkIterator(u32(addressOf(child_0)) != at<u32>(renderAliasList_0, 4));
        child_0 = child_0->field_0.get();
    }
    auto* characters = string.characters.get();
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// 5FEE90
// to polish: block left with break
Object_17* function_5FEE90(Length_error_std* self, Object_17* object, u32 arg2, Object_18* object2, String* string) {
    if (self->field_8 >= game::exe::var::rdata::rdata_D79434) {
        CharacterString characterString{};
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_map_set_T_too_long, 19);
        struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
        Logic_error_std& logic_error_std = logic_error_std_.part;
        exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_length_error_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    }
    auto* child_4 = self->field_4.get();
    auto* result = exe::function_5FEC30(child_4, object2, child_4, string, 0);
    auto* child_42 = self->field_4.get();
    ++self->field_8;
    if (object2 == child_42) {
        child_42->field_4.address = addressOf(result);
        self->field_4->field_0.address = addressOf(result);
        self->field_4->field_8.address = addressOf(result);
    }
    else if (u8(arg2) == 0) {
        object2->field_8.address = addressOf(result);
        auto* child_43 = self->field_4.get();
        if (object2 == child_43->field_8.get()) child_43->field_8.address = addressOf(result);
    }
    else {
        object2->field_0.address = addressOf(result);
        auto* child_44 = self->field_4.get();
        if (object2 == child_44->field_0.get()) child_44->field_0.address = addressOf(result);
    }
    auto* p = &result->field_4;
    auto* child_45 = result;
    Object_18* child_47{};
    Object_18* child_48{};
    Object_18* p2{};
    Object_18* child_8{};
    Object_18* child_0{};
    Object_18* child_49{};
    Object_18* child_46{};
    Object_18* child_82{};
    while (child_45->field_4->field_13C == 0) {
        do {
            p2 = (*p).get();
            child_48 = p2->field_4.get();
            if (p2 == child_48->field_0.get()) {
                child_8 = child_48->field_8.get();
                if (child_8->field_13C != 0) {
                    if (child_45 == p2->field_8.get()) {
                        exe::function_4B7A20(self, p2);
                    }
                    else {
                        p2 = child_45;
                    }
                    p2->field_4->field_13C = 1;
                    p2->field_4->field_4->field_13C = 0;
                    exe::function_4B7AC0(self, p2->field_4->field_4);
                    child_45 = p2;
                    break;
                }
            }
            else {
                child_8 = child_48->field_0.get();
                if (child_8->field_13C != 0) {
                    if (child_45 == p2->field_0.get()) {
                        exe::function_4B7AC0(self, p2);
                    }
                    else {
                        p2 = child_45;
                    }
                    p2->field_4->field_13C = 1;
                    p2->field_4->field_4->field_13C = 0;
                    child_46 = p2->field_4->field_4.get();
                    child_82 = child_46->field_8.get();
                    child_46->field_8.address = child_82->field_0.address;
                    child_0 = child_82->field_0.get();
                    if (child_0->field_13D == 0) child_0->field_4.address = addressOf(child_46);
                    child_82->field_4.address = child_46->field_4.address;
                    child_49 = self->field_4.get();
                    if (child_46 == child_49->field_4.get()) {
                        child_49->field_4.address = addressOf(child_82);
                    }
                    else {
                        child_47 = child_46->field_4.get();
                        if (child_46 == child_47->field_0.get()) {
                            child_47->field_0.address = addressOf(child_82);
                        }
                        else {
                            child_47->field_8.address = addressOf(child_82);
                        }
                    }
                    child_82->field_0.address = addressOf(child_46);
                    child_46->field_4.address = addressOf(child_82);
                    child_45 = p2;
                    break;
                }
            }
            p2->field_13C = 1;
            child_8->field_13C = 1;
            (*p)->field_4->field_13C = 0;
            child_45 = (*p)->field_4.get();
        } while (false);
        p = &child_45->field_4;
    }
    self->field_4->field_4->field_13C = 1;
    object->field_4.address = addressOf(result);
    object->length_error_std_0.address = addressOf(self);
    return object;
}

// 5FF3B0
Object_21* function_5FF3B0(Length_error_std* self, Object_21* object, String* string) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    u32 value{};
    bool yes{};
    if (child_42->field_13D == 0) {
        value = 1u;
        for (;;) {
            s32 stricmp{};
            if (string->length == 0) {
                stricmp = child_42->field_C.length != 0 ? -1 : 0;
            }
            else if (child_42->field_C.length == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(string->characters, child_42->field_C.characters);
            }
            yes = stricmp < 0;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_13D != 0) break;
            child_42 = object2;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_17 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_18* child_43{};
    if (!yes) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            auto* result = exe::function_5FEE90(self, &local, 1, child_42, string);
            auto* length_error_std_0 = result->length_error_std_0.get();
            object->field_4.address = result->field_4.address;
            object->field_8 = 1;
            object->length_error_std_0.address = addressOf(length_error_std_0);
            return object;
        }
        exe::function_5FCF50(&local);
        child_43 = local.field_4.get();
    }
    if (!exe::NativeString_LessCaseInsensitive(&child_43->field_C, string)) {
        auto* length_error_std_02 = local.length_error_std_0.get();
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        object->length_error_std_0.address = addressOf(length_error_std_02);
        return object;
    }
    auto* result2 = exe::function_5FEE90(self, &local, value, child_42, string);
    auto* length_error_std_03 = result2->length_error_std_0.get();
    object->field_4.address = result2->field_4.address;
    object->field_8 = 1;
    object->length_error_std_0.address = addressOf(length_error_std_03);
    return object;
}

// 5FF5D0
void* function_5FF5D0(Object_22* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_19 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_19 == 0);
    }
    String string{};
    u32 local[2]{};
    IdNamePair idNamePair{};
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        string.length = 0;
        string.characters.address = 0;
        auto* result = exe::function_5FF130(self, local, self, child_4, exe::IdNamePair_Construct(&idNamePair, key, &string));
        self = result->field_0.get();
        child_4 = result->field_4.get();
        idNamePair.field_4.destroy();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 5FF6F0
Object_17* function_5FF6F0(Length_error_std* self, Object_17* object, Length_error_std* length_error_std, Object_18* object2, String* string) {
    Object_17& local2 = argumentObject<Object_17>(2);
    if (self->field_8 == 0u) {
        exe::function_5FEE90(self, object, 1, self->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = self->field_4->field_0.get();
    auto* length_error_std_0 = local2.length_error_std_0.get();
    checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
    auto* child_4 = local2.field_4.get();
    Object_21 local{};
    String* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (exe::NativeString_LessCaseInsensitive(child_8, &child_4->field_C)) {
            exe::function_5FEE90(self, object, 1, child_4, child_8);
            return object;
        }
    }
    else {
        auto* child_42 = self->field_4.get();
        checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
        child_8 = local2.field_8.get();
        if (child_4 == child_42) {
            if (exe::NativeString_LessCaseInsensitive(&self->field_4->field_8->field_C, child_8)) {
                exe::function_5FEE90(self, object, 0, self->field_4->field_8, child_8);
                return object;
            }
        }
        else {
            if (exe::NativeString_LessCaseInsensitive(child_8, &child_4->field_C)) {
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                exe::function_5FCF50(&local2);
                if (exe::NativeString_LessCaseInsensitive(&local2.field_4->field_C, child_8)) {
                    auto* child_43 = local2.field_4.get();
                    if (child_43->field_8->field_13D == 0) {
                        exe::function_5FEE90(self, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_5FEE90(self, object, 0, child_43, child_8);
                    return object;
                }
            }
            if (exe::NativeString_LessCaseInsensitive(&child_4->field_C, child_8)) {
                auto* child_44 = self->field_4.get();
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                local.field_4.address = addressOf(child_44);
                local.length_error_std_0.address = addressOf(self);
                exe::function_4B7D60(&local2);
                const bool result = exe::function_4B7930(&local2, &local);
                auto* child_45 = local2.field_4.get();
                if (result || exe::NativeString_LessCaseInsensitive(child_8, &child_45->field_C)) {
                    if (child_4->field_8->field_13D == 0) {
                        exe::function_5FEE90(self, object, 1, child_45, child_8);
                        return object;
                    }
                    exe::function_5FEE90(self, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_5FF3B0(self, &local, child_8);
    object->length_error_std_0.address = result2->length_error_std_0.address;
    object->field_4.address = result2->field_4.address;
    return object;
}

// 5FF980
void HudPauseScreen_Destruct(HudPauseScreen* self) {
    self->vtable = kTable_HudPauseScreen;
    self->widgetListenerVtable = kTable_HudPauseScreen_;
    self->listListenerVtable = kTable_HudPauseScreen__;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->widgets);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_18);
    auto* orCreate3 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate3, self->field_1C);
    auto* pooledStringList = &self->stringList;
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    auto* child_4 = self->rowNames.field_4.get();
    auto* object = &self->rowNames;
    u32 local[2]{};
    exe::function_5FEDC0(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    exe::function_5822A0(&self->objectiveList);
    self->widgetListenerVtable = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

// 5FFB20
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_5FFB20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word270 = memory<u32>(entry - 0x270), &word274 = memory<u32>(entry - 0x274), &word278 = memory<u32>(entry - 0x278), &word27C = memory<u32>(entry - 0x27C);
    u32 &word280 = memory<u32>(entry - 0x280), &word284 = memory<u32>(entry - 0x284), &word288 = memory<u32>(entry - 0x288);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::fn_5FFB20;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word270 = ebp;
    ebp = arg1;
    word274 = esi;
    word278 = edi;
    word27C = ebp;
    esi = ecx;
    enter(c, entry - 0x27C, game::exe::fn::other::fn_5FD0C0, game::exe::fn::menu::fn_5FFB20 + 0x2D);
    { const u32 result = u32(esi); zero = result == 0; }
    edi = eax;
    if (!zero) goto at5FFB58;
    enter(c, entry - 0x278, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::fn_5FFB20 + 0x38);  // LIBCRT_unmatched_00bf6713
at5FFB58:
    if (edi == memory<u32>(esi + 4)) goto at5FFB6D;
    eax = edi + 0xC;
    word27C = eax;
    word280 = ebp;
    ecx = esi;
    enter(c, entry - 0x280, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, game::exe::fn::menu::fn_5FFB20 + 0x49);  // NativeString_LessCaseInsensitive
    if (u8(eax) == 0) goto at5FFBD3;
at5FFB6D:
    ecx = entry - 0x264;
    enter(c, entry - 0x278, game::exe::fn::menu::fn_5FD650, game::exe::fn::menu::fn_5FFB20 + 0x56);
    word27C = eax;
    word280 = ebp;
    ecx = entry - 0x13C;
    word4 = 0;
    enter(c, entry - 0x280, game::exe::fn::other::BSP_NamedValue_ConstructFromString_005fe370, game::exe::fn::menu::fn_5FFB20 + 0x6F);  // NamedValue_ConstructFromString_005fe370
    word27C = eax;
    word280 = edi;
    word284 = esi;
    ecx = entry - 0x26C;
    word288 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x288, game::exe::fn::menu::fn_5FF6F0, game::exe::fn::menu::fn_5FFB20 + 0x86);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    ecx = entry - 0x13C;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x278, game::exe::fn::other::BSP_LocalisedEntryVector_Destruct, game::exe::fn::menu::fn_5FFB20 + 0x9F);  // LocalisedEntryVector_Destruct
    ecx = entry - 0x264;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x278, game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, game::exe::fn::menu::fn_5FFB20 + 0xB3);  // HintDefinition_Destruct_004c8f00
at5FFBD3:
    if (esi != 0) goto at5FFBDC;
    enter(c, entry - 0x278, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::fn_5FFB20 + 0xBC);  // LIBCRT_unmatched_00bf6713
at5FFBDC:
    if (edi != memory<u32>(esi + 4)) goto at5FFBE6;
    enter(c, entry - 0x278, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::fn_5FFB20 + 0xC6);  // LIBCRT_unmatched_00bf6713
at5FFBE6:
    ecx = wordC;
    eax = edi + 0x14;
    edi = word278;
    esi = word274;
    ebp = word270;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudPauseScreen_HandleGuiEvent), "auto_menu", "HudPauseScreen_HandleGuiEvent", GAME_MEMBER(HudPauseScreen_HandleGuiEvent)},
    {EXE_ROW(fn::other::BSP_IdNamePair_Construct), "auto_menu", "IdNamePair_Construct", GAME_MEMBER(IdNamePair_Construct)},
    {EXE_ROW(fn::app::BSP_HintDefinition_CopyConstruct_005fe010), "auto_menu", "HintDefinition_CopyConstruct", GAME_MEMBER(HintDefinition_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_NamedValue_ConstructFromString_005fe370), "auto_menu", "NamedValue_ConstructFromString", GAME_MEMBER(NamedValue_ConstructFromString)},
    {EXE_ROW(fn::menu::NativeStringRecord_CopyConstruct), "auto_menu", "NativeStringRecord_CopyConstruct", GAME_MEMBER(NativeStringRecord_CopyConstruct)},
    {EXE_ROW(fn::menu::fn_5FE8B0), "auto_menu", "function_5FE8B0", GAME_MEMBER(function_5FE8B0)},
    {EXE_ROW(fn::menu::fn_5FEE90), "auto_menu", "function_5FEE90", GAME_MEMBER(function_5FEE90)},
    {EXE_ROW(fn::menu::fn_5FF3B0), "auto_menu", "function_5FF3B0", GAME_MEMBER(function_5FF3B0)},
    {EXE_ROW(fn::menu::fn_5FF5D0), "auto_menu", "function_5FF5D0", GAME_MEMBER(function_5FF5D0)},
    {EXE_ROW(fn::menu::fn_5FF6F0), "auto_menu", "function_5FF6F0", GAME_MEMBER(function_5FF6F0)},
    {EXE_ROW(fn::hud::BSP_HudPauseScreen_Destruct), "auto_menu", "HudPauseScreen_Destruct", GAME_MEMBER(HudPauseScreen_Destruct)},
    {EXE_ROW(fn::menu::fn_5FFB20), "auto_menu", "function_5FFB20", enter_5FFB20},
};
extern "C" const x32::Fn k3a_005FDCA0 = GAME_MEMBER(IdNamePair_Construct); extern "C" void k3_005FDCA0(x32::Cpu& c) { k3a_005FDCA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FE010 = GAME_MEMBER(HintDefinition_CopyConstruct); extern "C" void k3_005FE010(x32::Cpu& c) { k3a_005FE010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FE370 = GAME_MEMBER(NamedValue_ConstructFromString); extern "C" void k3_005FE370(x32::Cpu& c) { k3a_005FE370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FE8B0 = GAME_MEMBER(function_5FE8B0); extern "C" void k3_005FE8B0(x32::Cpu& c) { k3a_005FE8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FEE90 = GAME_MEMBER(function_5FEE90); extern "C" void k3_005FEE90(x32::Cpu& c) { k3a_005FEE90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FF3B0 = GAME_MEMBER(function_5FF3B0); extern "C" void k3_005FF3B0(x32::Cpu& c) { k3a_005FF3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FF5D0 = GAME_MEMBER(function_5FF5D0); extern "C" void k3_005FF5D0(x32::Cpu& c) { k3a_005FF5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FF6F0 = GAME_MEMBER(function_5FF6F0); extern "C" void k3_005FF6F0(x32::Cpu& c) { k3a_005FF6F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FFB20 = enter_5FFB20; extern "C" void k3_005FFB20(x32::Cpu& c) { k3a_005FFB20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
