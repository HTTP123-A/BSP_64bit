// xmenu667fb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu667fb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu667fb0e {
namespace {
// 667FB0
void* function_667FB0(Object_1* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_2 part; u8 rest[4]; } local_{};
    Object_2& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0;
        auto* result = exe::function_665AE0(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return advance(child_4, 16);
}

// 6681D0
void function_6681D0(Object_5* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::function_6649D0(self, self, self->field_4->field_0, arg1, arg2, arg3, arg4, arg3);
}

// 668230
void function_668230(Object_7* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::function_664AF0(self, self, self->field_4->field_0, arg1, arg2, arg3, arg4, arg3);
}

// 668290
s32 function_668290(Object_9* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    return exe::function_664C10(self, self, self->field_4->field_0, arg1, arg2, arg3, arg4, arg3);
}

// 6682F0
void function_6682F0(Object_11* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::function_664D30(self, self, self->field_4->field_0, arg1, arg2, arg3, arg4, arg3);
}

// 668350
void function_668350(Object_13* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::function_664E50(self, self, self->field_4->field_0, arg1, arg2, arg3, arg4, arg3);
}

// 6683D0
void StringVectorHolder_Destruct(StringVectorHolder* self) {
    auto* object = &self->field_C;
    self->field_0 = kTable_ShipyardStockRecord;
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        exe::STL_StringRange_Destroy_1C(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
}

// 6684C0
void function_6684C0(Object_17* self) {
    auto* child_4 = self->field_4.field_4.get();
    auto* object = &self->field_4;
    u32 local[2]{};
    exe::function_6641B0(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
}

// 668540
IntListIntRecord* IntListIntRecord_Assign_668540(IntListIntRecord* self, Object_22* object) {
    self->field_0 = object->field_0;
    exe::function_5AAAF0(&self->field_4, &object->field_4);
    self->field_10 = object->field_10;
    return self;
}

// 668570
// to polish: block left with break
float HudSupportManagerScreen_SelectionHealth(HudSupportManagerScreen* self) {
    Object_24 local{};
    UnitInstance* unitInstance_8{};
    auto selected = [&]() {
        checked::checkIteratorNode(at<u32>(self, 0x300), self->selectedNode.address);
        return self->selectedNode.get();
    };
    if (self->field_1F4 != 0 && selected()->unitInstance_8 && selected()->unitInstance_8->field_5D == 0) {
        unitInstance_8 = selected()->unitInstance_8.get();
    }
    else {
        u32 value{};
        s32 value2{};
        do {
            if (self->field_34C == 0) {
                value = 0u;
            }
            else {
                checked::checkIteratorNode(at<u32>(self, 0x350), self->field_354.address);
                auto* child_354 = self->field_354.get();
                auto* unitInstance_0 = child_354->field_8.unitInstance_0.get();
                auto* object = &child_354->field_8;
                exe::function_5AAAF0(&local, &object->field_4);
                local.field_C = object->field_10;
                if (unitInstance_0) {
                    value = 1u;
                    value2 = 1;
                    break;
                }
                value = 1u;
            }
            value2 = 0;
        } while (false);
        if (value & 1) exe::function_5A0B80(&local);
        if (u8(value2) != 0) {
            checked::checkIteratorNode(at<u32>(self, 0x350), self->field_354.address);
            auto* child_3542 = self->field_354.get();
            auto* object2 = &child_3542->field_8;
            local.unitInstance_10.address = child_3542->field_8.unitInstance_0.address;
            exe::function_5AAAF0(&local.field_14, &object2->field_4);
            local.field_20 = object2->field_10;
            const float health = exe::UnitInstance_GetHealth(local.unitInstance_10);
            exe::function_5A0B80(&local.field_14);
            return health;
        }
        unitInstance_8 = g_E188D8.get();
        if (!unitInstance_8 || unitInstance_8->field_5D != 0 || unitInstance_8->field_5E != 0) return 1.0f;
    }
    return exe::UnitInstance_GetHealth(unitInstance_8);
}

// 6697A0
IntListIntRecord* IntListIntRecord_Assign_6697A0(IntListIntRecord* self, Object_29* object) {
    self->field_0 = object->field_0;
    auto* object2 = &object->field_4;
    auto* object3 = &self->field_4;
    if (object3 != object2) {
        auto* child_4 = object2->field_4.get();
        exe::function_665D20(object3, object2, *child_4, object2, child_4, object);
    }
    self->field_10 = object->field_10;
    return self;
}

// 6697E0
// to polish: block left with break, long
void HudSupportManager_CollectCatalog(HudSupportManager* self) {
    auto* object_36 = g_E188A8.get();
    const u32 selectedOwner = at<u32>(self, 0x350);
    s32 value_C = at<s32>(pointer<u8>(at<s32>(object_36, s32(u32(object_36->field_18EC) * 4 + 6348))), 40);
    struct { Object_33 part; u8 rest[4]; } local_{};
    Object_33& local = local_.part;
    part<s32>(local.items_3, 1) = addressOf(self);
    local.field_C = value_C;
    checked::checkIteratorNode(selectedOwner, self->field_354.address);
    auto* child_354 = self->field_354.get();
    auto* object = as<Object_38>(&child_354->field_8);
    local.field_64 = child_354->field_8;
    exe::function_5AAAF0(&local.field_68, advance(object, 4));
    local.field_74 = object->field_10;
    exe::function_5AAAF0(&local.field_4C, &local.field_68);
    exe::function_5A0B80(&local.field_68);
    auto* child_374 = self->field_374.get();
    auto* child_0 = child_374->field_0.get();
    auto* child_02 = local.field_50->field_0.get();
    child_374->field_0.address = addressOf(child_374);
    auto* child_3742 = self->field_374.get();
    child_3742->field_4.address = addressOf(child_3742);
    auto* child_3743 = self->field_374.get();
    local.field_30.address = addressOf(child_02);
    self->field_378 = 0;
    if (child_0 != child_3743) {
        for (;;) {
            auto* child_03 = child_0->field_0.get();
            exe::free(child_0);
            if (child_03 == self->field_374.get()) break;
            child_0 = child_03;
        }
    }
    self->field_4C = 0;
    auto* object2 = &self->field_50;
    exe::function_659400(object2, self->field_50.field_4->field_4);
    auto* child_4 = object2->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object2->field_4.get();
    object2->field_8 = 0;
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object2->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    local.field_8 = 0u;
    if (local.field_54 != 0u) {
        s32 length2{};
        SizedStoragePool* sizedStoragePool{};
        HudSupportManager* hudSupportManager{};
        char* characters{};
        Object_39* child_3744{};
        Object_42* child_05{};
        SizedStoragePool* singleton{};
        bool leave{};
        HudSupportManager* hudSupportManager2{};
        Object_18* object3{};
        Object_43* child_06{};
        Object_39* buyNode{};
        Object_18* object5{};
        Object_19* child_44{};
        SupportSite* supportSite_8{};
        Object_42* child_07{};
        Object_31* object4{};
        Object_45* child_3C{};
        bool leave2{};
        Object_43* child_45{};
        Object_46* find{};
        for (;;) {
            auto siteNode = [&]() {
                checked::checkIterator(child_02 != local.field_50.get());
                return child_02;
            };
            if (siteNode()->supportSite_8->field_54 == value_C || (siteNode()->supportSite_8->field_344 && siteNode()->supportSite_8->field_344->field_54 == value_C)) {
                do {
                    supportSite_8 = siteNode()->supportSite_8.get();
                    object4 = &self->field_40;
                    child_45 = object4->field_4.get();
                    local.field_10 = supportSite_8->field_174;
                    find = exe::STL_Tree_Find(object4, &local.field_3C, &local.field_10);
                    leave = false;
                    checked::checkIteratorOwner(at<u32>(find, 0), addressOf(object4));
                    if (find->field_4.get() == child_45) {
                        if (!supportSite_8->field_3C) break;
                    }
                    else {
                        child_06 = object4->field_4->field_0.get();
                        local.field_28.address = addressOf(child_06);
                        local.field_24.address = addressOf(object4);
                        leave2 = false;
                        for (;;) {
                            local.field_38.address = object4->field_4.address;
                            checked::checkIteratorOwner(local.field_24.address, addressOf(object4));
                            if (child_06 == local.field_38.get()) {
                                leave2 = true;
                                break;
                            }
                            checked::checkIteratorNode(local.field_24.address, addressOf(child_06));
                            if (child_06->field_C == supportSite_8->field_174) break;
                            exe::function_654F20(&local.field_24);
                            child_06 = local.field_28.get();
                        }
                        if (!leave2) {
                            hudSupportManager2 = pointer<HudSupportManager>(part<s32>(local.items_3, 1));
                            checked::checkIterator(addressOf(child_06) != at<u32>(local.field_24.address, 4));
                            hudSupportManager2->field_4C = child_06->field_10;
                            object3 = &child_06->field_14;
                            object5 = &hudSupportManager2->field_50;
                            if (object5 == object3) {
                                if (!supportSite_8->field_3C) break;
                            }
                            else {
                                child_44 = object5->field_4.get();
                                exe::function_6641B0(object5, &local.field_44, object5, child_44->field_0, object5, child_44);
                                exe::function_65CE20(object5, object3);
                                if (!supportSite_8->field_3C) break;
                            }
                        }
                        else if (!supportSite_8->field_3C) break;
                    }
                    do {
                        child_3C = supportSite_8->field_3C.get();
                        local.items_3[0] = 0;
                        if (!callVirtual<bool>(child_3C, 23, {69})) {
                            if (!callVirtual<bool>(supportSite_8->field_3C.get(), 23, {70})) break;
                            local.field_1C.construct(pointer<char>(kText_InferiorFailure));
                            callVirtual(supportSite_8->field_3C.get(), 102, {&local.field_1C, 0, as<Object_34>(local.items_3)});
                            characters = local.field_1C.characters.get();
                            if (!characters) break;
                            length2 = local.field_1C.length;
                        }
                        else {
                            local.field_14.construct(pointer<char>(kText_InferiorFailure));
                            callVirtual(supportSite_8->field_3C.get(), 102, {&local.field_14, 0, as<Object_34>(local.items_3)});
                            characters = local.field_14.characters.get();
                            if (!characters) break;
                            length2 = local.field_14.length;
                        }
                        sizedStoragePool = pointer<SizedStoragePool>(length2 + 1);
                        singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                    } while (false);
                    if (s32(local.items_3[0]) != 0) leave = true;
                } while (false);
                if (!leave) {
                    exe::SupportSite_BuildSupplyClassList(supportSite_8, &local.field_58, local.field_C, 1);
                    auto* child_5C = local.field_5C.get();
                    for (child_07 = child_5C->field_0.get(); child_07 != child_5C; child_07 = child_07->field_0.get()) {
                        hudSupportManager = pointer<HudSupportManager>(part<s32>(local.items_3, 1));
                        child_3744 = hudSupportManager->field_374.get();
                        buyNode = exe::STL_List_BuyNode(child_3744, child_3744->field_4, &child_07->field_8);
                        exe::function_662A70(&hudSupportManager->field_370, 1);
                        child_3744->field_4.address = addressOf(buyNode);
                        buyNode->field_4->field_0.address = addressOf(buyNode);
                        child_5C = local.field_5C.get();
                        checked::checkIterator(child_07 != child_5C);
                    }
                    auto* child_04 = child_5C->field_0.get();
                    child_5C->field_0.address = addressOf(child_5C);
                    auto* child_5C2 = local.field_5C.get();
                    child_5C2->field_4.address = addressOf(child_5C2);
                    auto* child_5C3 = local.field_5C.get();
                    local.field_60 = 0;
                    if (child_04 != child_5C3) {
                        for (;;) {
                            child_05 = child_04->field_0.get();
                            exe::free(child_04);
                            child_5C3 = local.field_5C.get();
                            if (child_05 == child_5C3) break;
                            child_04 = child_05;
                        }
                    }
                    exe::free(child_5C3);
                    local.field_5C.address = 0;
                }
                child_02 = local.field_30.get();
                self = pointer<HudSupportManager>(part<s32>(local.items_3, 1));
            }
            ++local.field_8;
            checked::checkIterator(child_02 != local.field_50.get());
            local.field_30.address = child_02->field_0.address;
            if (local.field_8 >= local.field_54) break;
            child_02 = local.field_30.get();
            value_C = local.field_C;
        }
    }
    auto* child_50 = local.field_50.get();
    auto* child_08 = child_50->field_0.get();
    child_50->field_0.address = addressOf(child_50);
    auto* child_502 = local.field_50.get();
    child_502->field_4.address = addressOf(child_502);
    auto* child_503 = local.field_50.get();
    local.field_54 = 0u;
    if (child_08 != child_503) {
        for (;;) {
            auto* child_09 = child_08->field_0.get();
            exe::free(child_08);
            child_503 = local.field_50.get();
            if (child_09 == child_503) break;
            child_08 = child_09;
        }
    }
    exe::free(child_503);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_667FB0), "auto_menu", "function_667FB0", GAME_MEMBER(function_667FB0)},
    {EXE_ROW(fn::menu::function_6681D0), "auto_menu", "function_6681D0", GAME_MEMBER(function_6681D0)},
    {EXE_ROW(fn::menu::function_668230), "auto_menu", "function_668230", GAME_MEMBER(function_668230)},
    {EXE_ROW(fn::menu::function_668290), "auto_menu", "function_668290", GAME_MEMBER(function_668290)},
    {EXE_ROW(fn::menu::fn_6682F0), "auto_menu", "function_6682F0", GAME_MEMBER(function_6682F0)},
    {EXE_ROW(fn::menu::function_668350), "auto_menu", "function_668350", GAME_MEMBER(function_668350)},
    {EXE_ROW(fn::other::BSP_StringVectorHolder_Destruct_006683D0), "auto_menu", "StringVectorHolder_Destruct", GAME_MEMBER(StringVectorHolder_Destruct)},
    {EXE_ROW(fn::menu::fn_6684C0), "auto_menu", "function_6684C0", GAME_MEMBER(function_6684C0)},
    {EXE_ROW(fn::other::BSP_IntListIntRecord_Assign_00668540), "auto_menu", "IntListIntRecord_Assign_668540", GAME_MEMBER(IntListIntRecord_Assign_668540)},
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_SelectionHealth), "auto_menu", "HudSupportManagerScreen_SelectionHealth", GAME_MEMBER(HudSupportManagerScreen_SelectionHealth)},
    {EXE_ROW(fn::other::BSP_IntListIntRecord_Assign_006697A0), "auto_menu", "IntListIntRecord_Assign_6697A0", GAME_MEMBER(IntListIntRecord_Assign_6697A0)},
    {EXE_ROW(fn::menu::HudSupportManager_CollectCatalog), "auto_menu", "HudSupportManager_CollectCatalog", GAME_MEMBER(HudSupportManager_CollectCatalog)},
};
extern "C" const x32::Fn k3a_00667FB0 = GAME_MEMBER(function_667FB0); extern "C" void k3_00667FB0(x32::Cpu& c) { k3a_00667FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006682F0 = GAME_MEMBER(function_6682F0); extern "C" void k3_006682F0(x32::Cpu& c) { k3a_006682F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006683D0 = GAME_MEMBER(StringVectorHolder_Destruct); extern "C" void k3_006683D0(x32::Cpu& c) { k3a_006683D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006684C0 = GAME_MEMBER(function_6684C0); extern "C" void k3_006684C0(x32::Cpu& c) { k3a_006684C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
