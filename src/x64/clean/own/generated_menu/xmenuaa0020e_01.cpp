// xmenuaa0020e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuaa0020e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuaa0020e {
namespace {
// AA09D0
// to polish: 9 places without a name
void Localization_SetLanguage(Localization* self, String* lanfile) {
    auto* string6 = &self->field_4018;
    if (!exe::NativeString_EqualsInsensitive(lanfile, string6)) {
        string6->assign(*lanfile);
        exe::StringMap_Clear(&self->field_14);
        const s32 value_8 = self->field_8;
        if (value_8 != 0 && self->field_C - value_8 >> 3 != 0) {
            struct { String part; u8 rest[8]; } string_{};
            String& string = string_.part;
            String string2{};
            String string3{};
            String string4{};
            String string5{};
            if (self->field_4014 == 0) {
                exe::NativeString_Assign(&string2, kText_lockit);
                Stream* length2 = pointer<Stream>(string6->length);
                if (length2) {
                    Stream* length3 = pointer<Stream>(string2.length);
                    exe::NativeString_Resize(&string2, advance(length3, s32(addressOf(length2))), 1);
                    std::memcpy(string2.characters.get() + s32(addressOf(length3)), string6->characters.get(), addressOf(length2));
                }
                exe::NativeString_Assign(&string4, kText_lan);
                Stream* length4 = pointer<Stream>(string4.length);
                auto* characters = string4.characters.get();
                if (length4) {
                    Stream* length5 = pointer<Stream>(string2.length);
                    exe::NativeString_Resize(&string2, advance(length4, s32(addressOf(length5))), 1);
                    std::memcpy(string2.characters.get() + s32(addressOf(length5)), characters, addressOf(length4));
                }
                if (characters) {
                    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, advance(length4, 1), 1);
                }
                at<s32>(&string, 12) = 0;
                at<s32>(&string, 8) = 0;
                string.length = 0;
                string.characters.address = 0;
                if (&string != &string2) {
                    Stream* length6 = pointer<Stream>(string2.length);
                    exe::NativeString_Resize(&string, length6, 1);
                    if (length6) std::memcpy(string.characters.get(), string2.characters.get(), u32(string.length));
                }
                exe::Localization_ParseTableFile(self, string.length, string.characters, at<s32>(&string, 8), at<s32>(&string, 12));
                s32 value = 0;
                bool leave = false;
                do {
                    exe::NativeString_FromInt(&string3, value);
                    exe::NativeString_Concat(&string2, &string4, &string3);
                    if (!exe::VFS_ResolveExistingName(g_109CEEC, &string4)) {
                        leave = true;
                        break;
                    }
                    auto* concat = exe::NativeString_Concat(&string2, &string5, &string3);
                    string.length = 0;
                    string.characters.address = 0;
                    string.assign(*concat);
                    exe::Localization_ParseTableFile(self, string.length, string.characters, at<s32>(&string, 8), at<s32>(&string, 12));
                    string5.destroy();
                    string4.destroy();
                    string3.destroy();
                    ++value;
                } while (value < 99);
                char* characters2{};
                if (!leave) {
                    characters2 = string2.characters.get();
                    if (!characters2) {
                        exe::GuiManager_RefreshLocale(exe::GuiManager_GetOrCreate(0));
                        return;
                    }
                }
                else {
                    string4.destroy();
                    auto* characters3 = string3.characters.get();
                    if (!characters3) {
                        characters2 = string2.characters.get();
                        if (!characters2) {
                            exe::GuiManager_RefreshLocale(exe::GuiManager_GetOrCreate(0));
                            return;
                        }
                    }
                    else {
                        const s32 value2 = string3.length + 1;
                        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters3);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, value2, 1);
                        characters2 = string2.characters.get();
                        if (!characters2) {
                            exe::GuiManager_RefreshLocale(exe::GuiManager_GetOrCreate(0));
                            return;
                        }
                    }
                }
                const s32 value3 = string2.length + 1;
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, value3, 1);
                exe::GuiManager_RefreshLocale(exe::GuiManager_GetOrCreate(0));
            }
            else {
                exe::GuiManager_RefreshLocale(exe::GuiManager_GetOrCreate(0));
            }
        }
    }
}

// AA0D30
void Localization_RegisterTableName(Localization* self, s32 arg1) {
    // Only the growing append constructs a checked end iterator.
    const u32 first = self->field_8;
    const u32 last = self->field_C;
    if (!first || u32(s32(last - first) >> 3) >= u32(s32(self->tableNamesLimit - first) >> 3))
        checked::checkIteratorRange(first, last);
    exe::STL_CheckedNativeStringVector_Append(&self->field_4, arg1);
}

// AA2490
s32 GuiLayout_WidgetTypeForKey(GuiLayout* self) {
    s32 vtDefaultRes = self->vtDefaultRes;
    if (vtDefaultRes == 0) vtDefaultRes = game::exe::var::data::data_F8BC60;
    const s32 value = exe::NativeString_ReverseFindAnyByte(self, s32(game::exe::var::rdata::rdata_CE7890), 0x7fffffff) + vtDefaultRes + 1;
    if (exe::stricmp(value, kText_Icon) == 0) return 6;
    if (exe::stricmp(value, kText_Text) == 0) return 3;
    if (exe::stricmp(value, kText_Group) == 0) return 2;
    if (exe::stricmp(value, kText_Progbar) == 0) return 5;
    if (exe::stricmp(value, kText_Line) == 0) return 4;
    if (exe::stricmp(value, kText_Scrollbar) == 0) return 7;
    if (exe::stricmp(value, kText_Grid) == 0) return 8;
    if (exe::stricmp(value, kText_Model) == 0) return 9;
    if (exe::stricmp(value, kText_Movie) == 0) return 10;
    if (exe::stricmp(value, kText_Listbox) == 0) return 11;
    if (exe::stricmp(value, kText_AnimIcon) == 0) return 12;
    if (exe::stricmp(value, kText_Curve) == 0) return 13;
    if (exe::stricmp(value, kText_Sound) == 0) return 14;
    if (exe::stricmp(value, kText_Button) == 0) return 15;
    if (exe::stricmp(value, kText_ClipBox) == 0) return 16;
    if (exe::stricmp(value, kText_Section) != 0) return (exe::stricmp(value, kText_FrameBox) != 0 ? -18 : 0) + 18;
    return 17;
}

// AA3280
Object_23* GuiManager_FindCameraStore(GuiManager* self, Object_21* object) {
    auto* guiCameraStoreTree2 = &self->field_8;
    auto* child_0 = guiCameraStoreTree2->field_4->field_0.get();
    GuiCameraStoreTree guiCameraStoreTree{};
    guiCameraStoreTree.field_4.address = addressOf(child_0);
    guiCameraStoreTree.guiCameraStoreTree_0.address = addressOf(guiCameraStoreTree2);
    for (;;) {
        auto* child_4 = guiCameraStoreTree2->field_4.get();
        checked::checkIteratorOwner(guiCameraStoreTree.guiCameraStoreTree_0.address, addressOf(guiCameraStoreTree2));
        if (child_0 == child_4) return nullptr;
        checked::checkIteratorNode(guiCameraStoreTree.guiCameraStoreTree_0.address, addressOf(child_0));
        auto* child_10 = child_0->field_10.get();
        if (child_10->field_0 == object->field_0 && child_10->field_4 == object->field_4 && child_10->field_8 == object->field_8 && child_10->field_C == object->field_C && child_10->field_14 == object->field_14) {
            break;
        }
        exe::GuiCameraStoreTree_IncrementIterator(&guiCameraStoreTree);
        child_0 = guiCameraStoreTree.field_4.get();
    }
    checked::checkIterator(addressOf(child_0) != at<u32>(guiCameraStoreTree.guiCameraStoreTree_0.address, 4));
    auto* nameHeader = exe::Node_GetNameHeader(child_0->field_10->node_18);
    const s32 value_4 = nameHeader->field_4;
    const s32 value = value_4 != 0 ? value_4 : s32(game::exe::var::data::data_F8BC60);
    checked::checkIterator(addressOf(child_0) != at<u32>(guiCameraStoreTree.guiCameraStoreTree_0.address, 4));
    exe::function_4254B0(value_4, kText_cGuiManager_Re_use_camera_store_0x_x_s, child_0->field_10, value);
    checked::checkIterator(addressOf(child_0) != at<u32>(guiCameraStoreTree.guiCameraStoreTree_0.address, 4));
    return child_0->field_10.get();
}

// AA33A0
void function_AA33A0(s32 value, s32 arg1) {
    Object_25* object = pointer<Object_25>(value + 20);
    auto* child_4 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) return;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        exe::function_AA8E40(child_4->field_0, arg1);
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 4);
    }
}

// AA3C60
GuiButton* GuiButton_CopyConstruct(GuiButton* self, Object_28* object) {
    exe::GuiWidget_CopyConstruct(self, object);
    self->down = kTable_GuiButton;
    self->field_EC = object->field_EC;
    auto* string = &object->field_F4;
    auto* string2 = &self->labelName;
    self->field_F0 = object->field_F0;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

// AA40A0
void GuiManager_RefreshWidgetLocale(GuiManager* self, GuiText* guiText) {
    if (callVirtual<s32>(guiText, 23 /* GetTypeId */) == 3) {
        auto* string2 = &guiText->source;
        String string{};
        string.length = 0;
        string.characters.address = 0;
        string.assign(*string2);
        exe::GuiText_SetLocalisedCString(guiText, 0, s32(game::exe::var::strings::dot), 1);
        exe::GuiText_SetLocalisedSource(guiText, 0, &string, 1);
        string.destroy();
    }
    auto* child_0 = guiText->children.field_4->field_0.get();
    auto* object = &guiText->children;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return;
        checked::checkIterator(child_0 != object->field_4.get());
        exe::GuiManager_RefreshWidgetLocale(self, child_0->guiText_8);
        checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
    }
}

// AA4B30
void GuiManager_RemoveCameraStore(GuiManager* self, s32 extra, Object_23* object) {
    exe::function_4254B0_2(extra, kText_cGuiManager_Removing_camerastore_0x_x, object);
    auto* child_4 = self->field_8.field_4.get();
    auto* guiCameraStoreTree2 = &self->field_8;
    auto* child_0 = child_4->field_0.get();
    Object_32 local{};
    local.field_4.address = addressOf(child_4);
    GuiCameraStoreTree guiCameraStoreTree{};
    guiCameraStoreTree.guiCameraStoreTree_0.address = addressOf(guiCameraStoreTree2);
    guiCameraStoreTree.field_4.address = addressOf(child_0);
    auto* guiCameraStoreTree_0 = guiCameraStoreTree2;
    for (;;) {
        checked::checkIteratorOwner(guiCameraStoreTree.guiCameraStoreTree_0.address, addressOf(guiCameraStoreTree2));
        if (child_0 == local.field_4.get()) return;
        checked::checkIteratorNode(guiCameraStoreTree.guiCameraStoreTree_0.address, addressOf(child_0));
        if (child_0->field_10.get() == object) break;
        exe::GuiCameraStoreTree_IncrementIterator(&guiCameraStoreTree);
        child_0 = guiCameraStoreTree.field_4.get();
        guiCameraStoreTree_0 = guiCameraStoreTree.guiCameraStoreTree_0.get();
    }
    checked::checkIterator(addressOf(child_0) != at<u32>(guiCameraStoreTree.guiCameraStoreTree_0.address, 4));
    auto* nameHeader = exe::Node_GetNameHeader(child_0->field_10->node_18);
    s32 value_4 = nameHeader->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_F8BC60;
    checked::checkIterator(addressOf(child_0) != at<u32>(guiCameraStoreTree.guiCameraStoreTree_0.address, 4));
    auto* child_10 = child_0->field_10.get();
    exe::function_4254B0(child_10, kText_cGuiManager_Deleting_camerastore_0x_x_s, child_10, value_4);
    checked::checkIterator(addressOf(child_0) != at<u32>(guiCameraStoreTree.guiCameraStoreTree_0.address, 4));
    auto* child_102 = child_0->field_10.get();
    if (child_102) {
        exe::free_BF65AC(child_102);
        child_0->field_10.address = 0;
    }
    exe::GuiCameraStoreTree_EraseIterator(guiCameraStoreTree2, &local, guiCameraStoreTree_0, child_0);
}

// AA5070
Object_36* GuiManager_CreateCameraStore(GuiManager* self, Node* node, s32 arg2, Object_34* object) {
    auto* allocate2 = as<Object_36>(allocate(36u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = 0;
        allocate2->field_4 = 0.1f;
        allocate2->field_8 = 1e+03f;
        allocate2->field_C = 1.0f;
        allocate2->field_10 = 0;
        allocate2->field_14 = 0.0f;
    }
    allocate2->field_0 = object->field_0;
    allocate2->field_4 = object->field_4;
    const float x_8 = object->field_8;
    Object_35 local{};
    local.field_4.address = addressOf(allocate2);
    allocate2->field_8 = x_8;
    allocate2->field_C = object->field_C;
    allocate2->field_10 = object->field_10;
    allocate2->field_14 = object->field_14;
    allocate2->field_1C = arg2;
    allocate2->node_18.address = addressOf(node);
    allocate2->field_20 = 0;
    local.field_0 = object->field_14;
    u32 local2[3]{};
    exe::STL_tree_insert(&self->field_8, local2, &local);
    auto* nameHeader = exe::Node_GetNameHeader(allocate2->node_18);
    s32 value_4 = nameHeader->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_F8BC60;
    exe::function_4254B0(value_4, kText_cGuiManager_New_camerastore_0x_x_s, allocate2, value_4);
    return allocate2;
}

// AA52A0
void GuiManager_RegisterPageByPriority(GuiManager* self, Object_37* page) {
    Ref<Object_37> local2{};
    local2.address = addressOf(page);
    auto* local22 = local2.get();
    exe::GuiManager_RemovePagePointer(self, local22);
    auto* child_4 = self->pages.field_4.get();
    auto* object = &self->pages;
    u32 local[2]{};
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        if (local22->field_FC < child_4->field_0->field_FC) {
            exe::function_4D3B70(object, local, object, child_4, &local2);
            return;
        }
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 4);
    }
    auto* child_42 = object->field_4.get();
    const u32 value = child_42 ? u32(s32(object->field_8.address - addressOf(child_42)) >> 2) : 0u;
    if (!child_42 || value >= u32(object->field_C - s32(addressOf(child_42)) >> 2)) {
        auto* child_82 = object->field_8.get();
        checked::checkIteratorRange(addressOf(child_42), addressOf(child_82));
        exe::function_4D3B70(object, local, object, child_82, &local2);
        return;
    }
    auto* child_83 = object->field_8.get();
    child_83->field_0.address = addressOf(local22);
    object->field_8.address = addressOf(&child_83->field_4);
}

// AA5A00
GuiWidget* GuiWidget_CollectSortedChildren(GuiWidget* self, s32 extra) {
    self->head = 0;
    self->size.address = 0;
    self->position = 0;
    Object_40* object = pointer<Object_40>(extra + 100);
    auto* child_0 = object->field_4->field_0.get();
    u32 local[2]{};
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) break;
        checked::checkIterator(child_0 != object->field_4.get());
        const s32 head = self->head;
        auto* p = &child_0->field_8;
        const u32 value = head != 0 ? u32(s32(self->size.address) - head >> 2) : 0u;
        if (head != 0 && value < u32(self->position - head >> 2)) {
            auto* size = self->size.get();
            size->field_0 = *p;
            self->size.address = addressOf(&size->field_4);
        }
        else {
            auto* size2 = self->size.get();
            checked::checkIteratorRange(u32(head), addressOf(size2));
            exe::function_52EB90(self, local, self, size2, p);
        }
        checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
    }
    auto* size3 = self->size.get();
    checked::checkIteratorRange(u32(self->head), addressOf(size3));
    const s32 value2 = addressOf(object) & 0xFFFFFF00u;
    const s32 head2 = self->head;
    checked::checkIteratorRange(u32(head2), self->size.address);
    exe::STL_sort_loop(head2, size3, s32(addressOf(size3)) - head2 >> 2, value2);
    return self;
}

// ---- functions whose arguments come in registers
void enter_AA4B30(Cpu& c) { enterPrivate(c, 1, [&] { return GuiManager_RemoveCameraStore(incoming<GuiManager*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Object_23*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Localization_SetLanguage), "auto_menu", "Localization_SetLanguage", GAME_MEMBER(Localization_SetLanguage)},
    {EXE_ROW(fn::localization::registerTableName), "auto_menu", "Localization_RegisterTableName", GAME_MEMBER(Localization_RegisterTableName)},
    {EXE_ROW(fn::hud::BSP_GuiLayout_WidgetTypeForKey), "auto_menu", "GuiLayout_WidgetTypeForKey", GAME_MEMBER(GuiLayout_WidgetTypeForKey)},
    {EXE_ROW(fn::camera::BSP_GuiManager_FindCameraStore), "auto_menu", "GuiManager_FindCameraStore", GAME_MEMBER(GuiManager_FindCameraStore)},
    {EXE_ROW(fn::menu::fn_AA33A0), "auto_menu", "function_AA33A0", GAME_MEMBER(function_AA33A0)},
    {EXE_ROW(fn::menu::GuiButton_CopyConstruct), "auto_menu", "GuiButton_CopyConstruct", GAME_MEMBER(GuiButton_CopyConstruct)},
    {EXE_ROW(fn::guiManager::refreshWidgetLocale), "auto_menu", "GuiManager_RefreshWidgetLocale", GAME_MEMBER(GuiManager_RefreshWidgetLocale)},
    {s32(game::exe::fn::guiManager::removeCameraStore), "auto_menu", "GuiManager_RemoveCameraStore", enter_AA4B30},
    {EXE_ROW(fn::camera::BSP_GuiManager_CreateCameraStore), "auto_menu", "GuiManager_CreateCameraStore", GAME_MEMBER(GuiManager_CreateCameraStore)},
    {EXE_ROW(fn::hud::BSP_GuiManager_RegisterPageByPriority), "auto_menu", "GuiManager_RegisterPageByPriority", GAME_MEMBER(GuiManager_RegisterPageByPriority)},
    {EXE_ROW(fn::hud::BSP_GuiWidget_CollectSortedChildren), "auto_menu", "GuiWidget_CollectSortedChildren", GAME_REGISTERS(GuiWidget_CollectSortedChildren)},
};
extern "C" const x32::Fn k3a_00AA09D0 = GAME_MEMBER(Localization_SetLanguage); extern "C" void k3_00AA09D0(x32::Cpu& c) { k3a_00AA09D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA0D30 = GAME_MEMBER(Localization_RegisterTableName); extern "C" void k3_00AA0D30(x32::Cpu& c) { k3a_00AA0D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA3280 = GAME_MEMBER(GuiManager_FindCameraStore); extern "C" void k3_00AA3280(x32::Cpu& c) { k3a_00AA3280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA33A0 = GAME_MEMBER(function_AA33A0); extern "C" void k3_00AA33A0(x32::Cpu& c) { k3a_00AA33A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA40A0 = GAME_MEMBER(GuiManager_RefreshWidgetLocale); extern "C" void k3_00AA40A0(x32::Cpu& c) { k3a_00AA40A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA5070 = GAME_MEMBER(GuiManager_CreateCameraStore); extern "C" void k3_00AA5070(x32::Cpu& c) { k3a_00AA5070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA52A0 = GAME_MEMBER(GuiManager_RegisterPageByPriority); extern "C" void k3_00AA52A0(x32::Cpu& c) { k3a_00AA52A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA5A00 = GAME_REGISTERS(GuiWidget_CollectSortedChildren); extern "C" void k3_00AA5A00(x32::Cpu& c) { k3a_00AA5A00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
