// xmenuab3c10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuab3c10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuab3c10e {
namespace {
// AB3C10
GuiRecord40* GuiRecord40_Assign(GuiRecord40* self, Object_3* in) {
    auto* string = as<String>(advance(in, 4));
    auto* string2 = &self->field_4;
    self->field_0 = in->field_0;
    string2->assign(*string);
    self->field_C = in->field_C;
    self->field_10 = in->field_10;
    self->field_14 = in->field_14;
    self->field_18 = in->field_18;
    self->field_1C = in->field_1C;
    self->field_20 = in->field_20;
    self->field_24 = in->field_24;
    self->field_28 = in->field_28;
    self->field_2C = in->field_2C;
    self->field_30 = in->field_30;
    self->field_34 = in->field_34;
    self->field_38 = in->field_38;
    self->field_3C = in->field_3C;
    self->field_3D = in->field_3D;
    return self;
}

// AB4690
GuiNamedValue* GuiNamedValue_CopyConstruct(GuiNamedValue* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_8.address = at<s32>(string, 8);
    return self;
}

// AB4720
// to polish: 4 places without a name
void GuiNamedValueArray_Reserve(GuiNamedValueArray* self, s32 wanted) {
    if (wanted < 1) wanted = 1;
    if (self->capacity >= wanted) return;
    auto* new_ = exe::operator_new(wanted * 12);
    for (s32 i = 0; i < self->size; ++i) {
        const s32 value = i * 12;
        auto* string = as<String>(advance(new_, value));
        if (string) {
            auto* string2 = as<String>(advance(self->data.get(), value));
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            at<s32>(string, 8) = at<s32>(string2, 8);
        }
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->size; ++j) {
        auto* data = self->data.get();
        char* child_4 = pointer<char>(data->items_0[j].field_4);
        auto* guiNamedValue = &data->items_0[j];
        if (child_4) {
            const s32 value3 = guiNamedValue->field_0 + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(child_4);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, child_4, value3, 1);
        }
    }
    exe::free(self->data);
    self->data.address = addressOf(new_);
    self->capacity = wanted;
}

// AB4990
void GuiNamedValueArray_PushBack(GuiNamedValueArray* self, String* v) {
    const s32 capacity = self->capacity;
    if (self->size == capacity) {
        s32 value = capacity * 2;
        if (value <= 1) value = 1;
        exe::GuiNamedValueArray_Reserve(self, value);
    }
    auto* guiNamedValue = &self->data->items_0[self->size];
    if (guiNamedValue) exe::GuiNamedValue_CopyConstruct(guiNamedValue, v);
    ++self->size;
}

// AB4A70
void function_AB4A70() {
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

// AB4AF0
void function_AB4AF0(GuiRecord40* guiRecord40, GuiRecord40* guiRecord402, Object_3* object) {
    for (; guiRecord40 != guiRecord402; ++guiRecord40) exe::GuiRecord40_Assign(guiRecord40, object);
}

// AB4CE0
void GuiAnimIcon_VisitChildPaths(GuiIcon* self, String* string) {
    auto* firstPair = self->firstPair.get();
    auto* states = advance(self, 0xF0);
    checked::checkIteratorRange(addressOf(firstPair), at<u32>(states, 8));
    s32 value = 0;
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    String string8{};
    String string9{};
    String string10{};
    String string11{};
    String string12{};
    for (;;) {
        auto* child_F8 = self->field_F8.get();
        checked::checkIteratorRange(at<u32>(states, 4), addressOf(child_F8));
        checked::checkIteratorOwner(addressOf(states), addressOf(states));
        if (firstPair == child_F8) {
            exe::GuiWidget_VisitChildPaths(self, string);
            return;
        }
        checked::checkIterator(addressOf(states) != 0);
        checked::checkIterator(addressOf(firstPair) < at<u32>(states, 8));
        string4.construct(pointer<char>(game::exe::var::rdata::rdata_CE584C));
        string3.construct(pointer<char>(game::exe::var::rdata::rdata_CE5850));
        string2.construct(pointer<char>(game::exe::var::rdata::rdata_CF00B0));
        string5.construct(pointer<char>(game::exe::var::strings::dot));
        auto* characters = string5.characters.get();
        auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConcatInt(exe::NativeString_Concat(string, &string11, &string5), &string10, value), &string9, &string2), &string8, advance(firstPair, 4)), &string7, &string3);
        exe::NativeString_Concat(exe::NativeString_Concat(concat, &string6, exe::LogicalTextureBase_GetNameAddress(firstPair->logicalTextureBase_0)), &string12, &string4);
        string6.destroy();
        string7.destroy();
        string8.destroy();
        string9.destroy();
        string10.destroy();
        string11.destroy();
        if (characters) {
            const s32 value2 = string5.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
        string2.destroy();
        string3.destroy();
        string4.destroy();
        string12.destroy();
        checked::checkIterator(addressOf(firstPair) < at<u32>(states, 8));
        firstPair = advance(firstPair, 64);
        ++value;
    }
}

// AB50E0
// to polish: 5 places without a name
void GuiIconDelayedLoads_CancelOwner(GuiIconDelayedLoads* self, GuiIcon* guiIcon) {
    s32 value = 0;
    s32 value2 = 0;
    s32 value3 = 0;
    while (value2 < self->field_8) {
        if (at<s32>(self->entries, value + 8) == s32(addressOf(guiIcon))) {
            if (value2 != -1) {
                const s32 value_8 = self->field_8;
                if (value2 != value_8 - 1) {
                    auto* entries = self->entries.get();
                    auto* string = as<String>(advance(entries, value_8 * 12 + -12));
                    auto* string2 = as<String>(&entries->items_0[value]);
                    string2->assign(*string);
                    at<s32>(string2, 8) = at<s32>(string, 8);
                }
                auto* string3 = as<String>(advance(self->entries.get(), self->field_8 * 12 + -12));
                string3->destroy();
                --self->field_8;
                value2 = value3;
            }
        }
        else {
            ++value2;
            value += 12;
            value3 = value2;
        }
    }
}

// AB51B0
// to polish: 10 places without a name, block left with break
void GuiIconDelayedLoads_Deliver(GuiIconDelayedLoads* self, s32 arg1, String* string) {
    if (self->field_8 > 0) {
        s32 value = 0;
        Object_13* result = nullptr;
        s32 value2 = 0;
        s32 value3 = 0;
        Object_13* object = nullptr;
        struct { String part; u8 rest[4]; } string2_{};
        String& string2 = string2_.part;
        s32 value_8{};
        s32 stricmp{};
        s32 length2{};
        String* string3{};
        String* string4{};
        s32 value4{};
        Object_12* entries2{};
        String* string5{};
        Object_12* entries{};
        String* string6{};
        do {
            do {
                entries = self->entries.get();
                value4 = at<s32>(entries, value);
                length2 = string->length;
                string4 = as<String>(&entries->items_0[value]);
                if (value4 == length2) {
                    if (value4 == 0) {
                        stricmp = length2 != 0 ? -1 : 0;
                    }
                    else if (length2 == 0) {
                        stricmp = length2 + 1;
                    }
                    else {
                        stricmp = exe::stricmp(string4->characters, string->characters);
                    }
                    if (stricmp == 0) {
                        if (!result) {
                            result = callVirtual<Object_13*>(g_F8D394.get(), 25, {string, result});
                            object = result;
                        }
                        at<s32>(&string2, 8) = addressOf(result);
                        string2.length = 0;
                        string2.characters.address = 0;
                        string2.assign(*string);
                        exe::GuiIcon_ApplyDelayedTexture(at<s32>(self->entries, value + 8), string2.length, string2.characters, at<s32>(&string2, 8));
                        if (value2 != -1) {
                            value_8 = self->field_8;
                            if (value2 != value_8 - 1) {
                                entries2 = self->entries.get();
                                string6 = as<String>(advance(entries2, value_8 * 12 + -12));
                                string3 = as<String>(&entries2->items_0[value]);
                                string3->assign(*string6);
                                at<s32>(string3, 8) = at<s32>(string6, 8);
                                value = value3;
                            }
                            string5 = as<String>(advance(self->entries.get(), self->field_8 * 12 + -12));
                            string5->destroy();
                            --self->field_8;
                        }
                        result = object;
                        break;
                    }
                }
                ++value2;
                value += 12;
                value3 = value;
            } while (false);
        } while (value2 < self->field_8);
        if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    }
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), arg1);
}

// AB5650
s32 function_AB5650(Object_3* object, Object_3* object2, s32 arg3) {
    const s32 value = arg3 - (s32(addressOf(object2) - addressOf(object)) >> 6) * 64;
    if (object != object2) {
        const s32 value2 = arg3 - s32(addressOf(object2));
        do {
            --object2;
            exe::GuiRecord40_Assign(advance(object2, value2), object2);
        } while (object2 != object);
    }
    return value;
}

// AB56C0
s32 function_AB56C0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_AB5400(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 64 + arg1;
}

// AB57E0
void function_AB57E0(GuiTextureRef* guiTextureRef, GuiTextureRef* guiTextureRef2) {
    for (; guiTextureRef != guiTextureRef2; guiTextureRef += 16) exe::GuiTextureRef_Release(guiTextureRef);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_GuiRecord40_Assign), "auto_menu", "GuiRecord40_Assign", GAME_MEMBER(GuiRecord40_Assign)},
    {EXE_ROW(fn::hud::BSP_GuiNamedValue_CopyConstruct), "auto_menu", "GuiNamedValue_CopyConstruct", GAME_MEMBER(GuiNamedValue_CopyConstruct)},
    {EXE_ROW(fn::hud::BSP_GuiNamedValueArray_Reserve), "auto_menu", "GuiNamedValueArray_Reserve", GAME_MEMBER(GuiNamedValueArray_Reserve)},
    {EXE_ROW(fn::menu::GuiNamedValueArray_PushBack), "auto_menu", "GuiNamedValueArray_PushBack", GAME_MEMBER(GuiNamedValueArray_PushBack)},
    {EXE_ROW(fn::menu::fn_AB4A70), "auto_menu", "function_AB4A70", GAME_STDCALL(function_AB4A70)},
    {EXE_ROW(fn::menu::fn_AB4AF0), "auto_menu", "function_AB4AF0", GAME_CDECL(function_AB4AF0)},
    {EXE_ROW(fn::menu::GuiAnimIcon_VisitChildPaths), "auto_menu", "GuiAnimIcon_VisitChildPaths", GAME_MEMBER(GuiAnimIcon_VisitChildPaths)},
    {EXE_ROW(fn::menu::GuiIconDelayedLoads_CancelOwner), "auto_menu", "GuiIconDelayedLoads_CancelOwner", GAME_MEMBER(GuiIconDelayedLoads_CancelOwner)},
    {EXE_ROW(fn::guiIconDelayedLoads::deliver), "auto_menu", "GuiIconDelayedLoads_Deliver", GAME_MEMBER(GuiIconDelayedLoads_Deliver)},
    {EXE_ROW(fn::menu::fn_AB5650), "auto_menu", "function_AB5650", GAME_CDECL(function_AB5650)},
    {EXE_ROW(fn::menu::fn_AB56C0), "auto_menu", "function_AB56C0", GAME_MEMBER(function_AB56C0)},
    {EXE_ROW(fn::menu::fn_AB57E0), "auto_menu", "function_AB57E0", GAME_STDCALL(function_AB57E0)},
};
extern "C" const x32::Fn k3a_00AB3C10 = GAME_MEMBER(GuiRecord40_Assign); extern "C" void k3_00AB3C10(x32::Cpu& c) { k3a_00AB3C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB4690 = GAME_MEMBER(GuiNamedValue_CopyConstruct); extern "C" void k3_00AB4690(x32::Cpu& c) { k3a_00AB4690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB4720 = GAME_MEMBER(GuiNamedValueArray_Reserve); extern "C" void k3_00AB4720(x32::Cpu& c) { k3a_00AB4720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB4A70 = GAME_STDCALL(function_AB4A70); extern "C" void k3_00AB4A70(x32::Cpu& c) { k3a_00AB4A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB4AF0 = GAME_CDECL(function_AB4AF0); extern "C" void k3_00AB4AF0(x32::Cpu& c) { k3a_00AB4AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB51B0 = GAME_MEMBER(GuiIconDelayedLoads_Deliver); extern "C" void k3_00AB51B0(x32::Cpu& c) { k3a_00AB51B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB5650 = GAME_CDECL(function_AB5650); extern "C" void k3_00AB5650(x32::Cpu& c) { k3a_00AB5650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB56C0 = GAME_MEMBER(function_AB56C0); extern "C" void k3_00AB56C0(x32::Cpu& c) { k3a_00AB56C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB57E0 = GAME_STDCALL(function_AB57E0); extern "C" void k3_00AB57E0(x32::Cpu& c) { k3a_00AB57E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
