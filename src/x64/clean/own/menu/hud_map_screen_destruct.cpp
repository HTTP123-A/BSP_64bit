// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_map_screen_destruct_calls.h"

namespace game::menu_hud_map_screen_destruct {
namespace {
// 5A8600
// to polish: block left with break, long
void HudMapScreen_Destruct(HudMapScreen* self) {
    self->table = game::exe::var::rdata::inGameInterfaceScreenVtable;
    self->field_8.field_0 = game::exe::var::rdata::mapSceneVtable;
    self->unitObserver.field_0 = game::exe::var::rdata::mapObserverVtable;
    String string2{};
    if (self->hiddenRoot != 0) {
        auto* node_C = self->scene->node_C.get();
        u32 value = 0u;
        String string{};
        bool leave{};
        bool yes{};
        s32 stricmp{};
        char* characters{};
        s32 stricmp2{};
        s32 length2{};
        char* characters2{};
        s32 value2{};
        Object_18* nameHeader{};
        Object_18* nameHeader2{};
        while (node_C) {
            auto* nameHeader3 = exe::Node_GetNameHeader(node_C);
            const s32 value_4 = nameHeader3->field_4;
            if (value_4 != 0 && exe::stricmp(value_4, game::exe::var::text::Terrain_Visibility_Group) == 0) {
                auto* firstChild = node_C->firstChild.get();
                while (firstChild) {
                    string2.length = 0;
                    string2.characters.address = 0;
                    exe::NativeString_Resize(&string2, 9, 1);
                    characters = string2.characters.get();
                    length2 = string2.length;
                    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::text::BushGroup), u32(length2 + 1));
                    do {
                        leave = false;
                        do {
                            value = u8(value | 1);
                            nameHeader2 = exe::Node_GetNameHeader(firstChild);
                            if (nameHeader2->field_0 == 0) {
                                stricmp = length2 != 0 ? -1 : 0;
                            }
                            else {
                                if (length2 == 0) break;
                                stricmp = exe::stricmp(nameHeader2->field_4, characters);
                            }
                            if (stricmp == 0) {
                                yes = false;
                                leave = true;
                                break;
                            }
                        } while (false);
                        if (leave) break;
                        string.construct(pointer<char>(game::exe::var::text::TreeGroup));
                        characters2 = string.characters.get();
                        value = u8(value | 2);
                        nameHeader = exe::Node_GetNameHeader(firstChild);
                        if (nameHeader->field_0 == 0) {
                            stricmp2 = string.length != 0 ? -1 : 0;
                        }
                        else {
                            if (string.length == 0) {
                                yes = true;
                                break;
                            }
                            stricmp2 = exe::stricmp(nameHeader->field_4, characters2);
                        }
                        yes = stricmp2 != 0;
                    } while (false);
                    if (value & 2) {
                        value &= 0xFDu;
                        string.destroy();
                    }
                    if (value & 1) {
                        value &= 0xFEu;
                        if (characters) {
                            value2 = string2.length + 1;
                            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value2, 1);
                        }
                    }
                    if (yes) exe::SceneNode_SetVisibilityFactor(firstChild, 1.0f, 0);
                    firstChild = firstChild->next.get();
                }
                const s32 value_578 = self->field_578;
                auto* pointerArray = &self->terrain;
                if (self->terrain.count == value_578) {
                    s32 value3 = value_578 * 2;
                    if (value3 <= 1) value3 = 1;
                    exe::PointerArray_Reserve(pointerArray, value3);
                }
                auto* p = as<Ref<Node>>(advance(pointerArray->block.get(), pointerArray->count * 4));
                if (p) (*p).address = addressOf(node_C);
                ++pointerArray->count;
            }
            node_C = node_C->next.get();
        }
        for (s32 i = 0; i < self->terrain.count; ++i) {
            exe::Node_PropagateRootRegistration(at<s32>(self->terrain.block, i * 4), self->hiddenRoot);
        }
        exe::PointerArray_Resize(&self->terrain, 0);
    }
    g_E188A8->field_19C4 = 0;
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_8C);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_90);
    auto* child_0 = self->field_498.field_4->field_0.get();
    auto* object = &self->field_498;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) break;
        auto* child_8 = child_0->field_8.get();
        letGo(child_8);
        child_0 = child_0->field_0.get();
    }
    auto* object2 = &self->field_2B4;
    s32 value4 = 97;
    for (;;) {
        Object_25* object3 = pointer<Object_25>(at<s32>(object2, -388));
        if (object3) {
            letGo(object3);
            at<s32>(object2, -388) = 0;
        }
        auto* child_02 = object2->field_0.get();
        if (child_02) {
            letGo(child_02);
            object2->field_0.address = 0;
        }
        object2 = advance(object2, 4);
        const s32 value5 = value4 - 1;
        if (value4 == 1) break;
        value4 = value5;
    }
    auto* object4 = &self->field_438;
    s32 value6 = 6;
    for (;;) {
        auto* child_03 = object4->field_0.get();
        if (child_03) {
            letGo(child_03);
            object4->field_0.address = 0;
        }
        object4 = advance(object4, 4);
        const s32 value7 = value6 - 1;
        if (value6 == 1) break;
        value6 = value7;
    }
    auto* object5 = &self->field_450;
    s32 value8 = 5;
    for (;;) {
        auto* child_04 = object5->field_0.get();
        if (child_04) {
            letGo(child_04);
            object5->field_0.address = 0;
        }
        object5 = advance(object5, 4);
        const s32 value9 = value8 - 1;
        if (value8 == 1) break;
        value8 = value9;
    }
    auto* child_464 = self->field_464.get();
    if (child_464) {
        letGo(child_464);
        self->field_464.address = 0;
    }
    auto* object6 = &self->field_474;
    s32 value10 = 3;
    for (;;) {
        Object_30* object7 = pointer<Object_30>(at<s32>(object6, -12));
        if (object7) {
            letGo(object7);
            at<s32>(object6, -12) = 0;
        }
        auto* child_05 = object6->field_0.get();
        if (child_05) {
            letGo(child_05);
            object6->field_0.address = 0;
        }
        auto* child_C = object6->field_C.get();
        if (child_C) {
            letGo(child_C);
            object6->field_C.address = 0;
        }
        auto* child_18 = object6->field_18.get();
        if (child_18) {
            letGo(child_18);
            object6->field_18.address = 0;
        }
        object6 = advance(object6, 4);
        const s32 value11 = value10 - 1;
        if (value10 == 1) break;
        value10 = value11;
    }
    auto* object8 = &self->field_4A4;
    s32 value12 = 3;
    for (;;) {
        auto* child_06 = object8->field_0.get();
        if (child_06) {
            letGo(child_06);
            object8->field_0.address = 0;
        }
        object8 = advance(object8, 4);
        const s32 value13 = value12 - 1;
        if (value12 == 1) break;
        value12 = value13;
    }
    auto* object9 = &self->field_108;
    s32 value14 = 6;
    for (;;) {
        auto* child_07 = object9->field_0.get();
        if (child_07) {
            letGo(child_07);
            object9->field_0.address = 0;
        }
        object9 = advance(object9, 4);
        const s32 value15 = value14 - 1;
        if (value14 == 1) break;
        value14 = value15;
    }
    auto* child_5A0 = self->field_5A0.get();
    if (child_5A0) {
        letGo(child_5A0);
        self->field_5A0.address = 0;
    }
    auto* child_5A4 = self->field_5A4.get();
    if (child_5A4) {
        letGo(child_5A4);
        self->field_5A4.address = 0;
    }
    auto* child_5A8 = self->field_5A8.get();
    if (child_5A8) {
        letGo(child_5A8);
        self->field_5A8.address = 0;
    }
    auto* object10 = &self->field_600;
    self->field_128 = 0;
    auto* child_42 = object10->field_4.get();
    exe::function_5A6350(object10, &string2, object10, *child_42, object10, child_42);
    exe::free(object10->field_4);
    object10->field_4.address = 0;
    object10->field_8 = 0;
    const s32 value_580 = self->field_580;
    if (value_580 != 0) exe::free(value_580);
    self->field_580 = 0;
    self->field_584 = 0;
    self->field_588 = 0;
    const s32 value_5782 = self->field_578;
    if (value_5782 < 0 && value_5782 < 1) {
        auto* new_ = exe::operator_new(4);
        auto* object11 = new_;
        for (s32 j = 0; j < self->terrain.count; ++j) {
            if (object11) at<s32>(object11, j * 4) = at<s32>(self->terrain.block, j * 4);
        }
        exe::free_BF6989(self->terrain.block);
        self->terrain.block.address = addressOf(new_);
        self->field_578 = 1;
    }
    const s32 count = self->terrain.count;
    if (count < 0) {
        s32 value16 = count * 4;
        do {
            auto* p2 = as<s32>(&self->terrain.block->items_0[value16]);
            if (p2) *p2 = 0;
            value16 += 4;
        } while (value16 < 0);
    }
    while (self->terrain.count > 0) --self->terrain.count;
    self->terrain.count = 0;
    exe::free_BF6989(self->terrain.block);
    exe::free_BF6989(self->iconArray);
    self->iconArray = 0;
    const s32 value_514 = self->field_514;
    if (value_514 != 0) exe::free(value_514);
    self->field_514 = 0;
    self->field_518 = 0;
    self->field_51C = 0;
    const s32 value_504 = self->field_504;
    if (value_504 != 0) exe::free(value_504);
    auto* object12 = &self->field_4F4;
    self->field_504 = 0;
    self->field_508 = 0;
    self->field_50C = 0;
    auto* child_43 = object12->field_4.get();
    exe::function_538360(object12, &string2, object12, *child_43, object12, child_43);
    exe::free(object12->field_4);
    object12->field_4.address = 0;
    object12->field_8 = 0;
    const s32 value_4E0 = self->field_4E0;
    if (value_4E0 != 0) exe::free(value_4E0);
    self->field_4E0 = 0;
    self->field_4E4 = 0;
    self->field_4E8 = 0;
    const s32 value_4CC = self->field_4CC;
    if (value_4CC != 0) exe::free(value_4CC);
    self->field_4CC = 0;
    self->field_4D0 = 0;
    self->field_4D4 = 0;
    const s32 value_4B8 = self->field_4B8;
    if (value_4B8 != 0) exe::free(value_4B8);
    self->field_4B8 = 0;
    self->field_4BC = 0;
    self->field_4C0 = 0;
    auto* child_44 = self->field_498.field_4.get();
    auto* child_08 = child_44->field_0.get();
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = self->field_498.field_4.get();
    child_45->field_4.address = addressOf(child_45);
    self->field_4A0 = 0;
    if (child_08 != self->field_498.field_4.get()) {
        for (;;) {
            auto* child_09 = child_08->field_0.get();
            exe::free(child_08);
            if (child_09 == self->field_498.field_4.get()) break;
            child_08 = child_09;
        }
    }
    exe::free(self->field_498.field_4);
    self->field_498.field_4.address = 0;
    const s32 value_F4 = self->field_F4;
    if (value_F4 != 0) exe::free(value_F4);
    self->field_F4 = 0;
    self->field_F8 = 0;
    self->field_FC = 0;
    const s32 value_D8 = self->field_D8;
    if (value_D8 != 0) exe::free(value_D8);
    auto* object13 = &self->field_78;
    self->field_D8 = 0;
    self->field_DC = 0;
    self->field_E0 = 0;
    auto* child_46 = object13->field_4.get();
    exe::function_5A5E40(object13, &string2, object13, *child_46, object13, child_46);
    exe::free(object13->field_4);
    object13->field_4.address = 0;
    object13->field_8 = 0;
    exe::CallbackOwner_Destroy(&self->unitObserver);
    exe::Simple3dScene_Destruct(&self->field_8);
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudMapScreen_Destruct), "menu_hud_map_screen_destruct", "HudMapScreen_Destruct", GAME_MEMBER(HudMapScreen_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
