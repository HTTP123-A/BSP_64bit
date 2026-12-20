// xmenu58d9e0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu58d9e0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu58d9e0f {
namespace {
// 58D9E0
// to polish: long
void MainMenuScreen_BuildMissionMapIcons(MainMenuScreen* self, s32 arg) {
    if (u8(arg) != 0) {
        exe::function_AA83F0(self->field_314);
        exe::function_AA83F0(self->field_310);
        exe::function_AA83F0(self->field_320);
        exe::function_AA83F0(self->field_31C);
        exe::function_AA83F0(self->field_318);
        self->mapFrame = 0;
        return;
    }
    auto* child_5C = g_E198AC->field_5C.get();
    checked::checkIndex<52>(advance(child_5C, 20), 1);
    Object_7* object = pointer<Object_7>(child_5C->field_18 + 52);
    s32 value_4 = object->field_24.field_4;
    auto* object2 = &object->field_24;
    struct { Object_3 part; u8 rest[8]; } local_{};
    Object_3& local = local_.part;
    checked::checkIteratorRange(value_4, object2->field_8);
    local.field_28 = value_4;
    s32 value = 1;
    for (;;) {
        const s32 value_8 = object2->field_8;
        checked::checkIteratorRange(object2->field_4, value_8);
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (value_4 == value_8) break;
        checked::checkIterator(u32(value_4) < at<u32>(object2, 8));
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_114, self->field_314);
        local.guiWidget_0.address = addressOf(cloneSubtree);
        local.field_4.construct(pointer<char>(kText_Icon));
        local.field_14.construct(pointer<char>(kText_mission_mappoint));
        auto* characters = local.field_14.characters.get();
        callVirtual(cloneSubtree, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_14, &local.field_34, value), &local.field_2C, &local.field_4)});
        local.field_2C.destroy();
        local.field_34.destroy();
        if (characters) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_14.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        }
        local.field_4.destroy();
        const s32 value2 = local.field_28 + 108;
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree, value2);
        exe::function_43DCA0(&self->field_70, &local);
        auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(self->guiWidget_118, self->field_314);
        local.field_C.construct(pointer<char>(kText_Icon));
        local.field_1C.construct(pointer<char>(kText_mission_mapflag));
        auto* characters2 = local.field_1C.characters.get();
        callVirtual(cloneSubtree2, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_1C, &local.field_44, value), &local.field_3C, &local.field_C)});
        local.field_3C.destroy();
        local.field_44.destroy();
        if (characters2) {
            SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(local.field_1C.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, sizedStoragePool2, 1);
        }
        local.field_C.destroy();
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree2, value2);
        checked::checkIterator(u32(local.field_28) < at<u32>(object2, 8));
        local.field_28 += 1076;
        ++value;
        value_4 = local.field_28;
    }
    auto* child_5C2 = g_E198AC->field_5C.get();
    checked::checkIndex<52>(advance(child_5C2, 20), 2);
    Object_11* object3 = pointer<Object_11>(child_5C2->field_18 + 104);
    s32 value_42 = object3->field_24.field_4;
    auto* object4 = &object3->field_24;
    checked::checkIteratorRange(value_42, object4->field_8);
    local.field_28 = value_42;
    s32 value3 = 1;
    for (;;) {
        const s32 value_82 = object4->field_8;
        checked::checkIteratorRange(object4->field_4, value_82);
        checked::checkIterator(addressOf(object4) == addressOf(object4));
        if (value_42 == value_82) break;
        checked::checkIterator(u32(value_42) < at<u32>(object4, 8));
        auto* cloneSubtree3 = exe::GuiWidget_CloneSubtree(self->guiWidget_114, self->field_310);
        local.guiWidget_0.address = addressOf(cloneSubtree3);
        local.field_14.construct(pointer<char>(kText_Icon));
        auto* characters3 = local.field_14.characters.get();
        local.field_1C.construct(pointer<char>(kText_mission_mappoint));
        auto* characters4 = local.field_1C.characters.get();
        callVirtual(cloneSubtree3, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_1C, &local.field_3C, value3), &local.field_44, &local.field_14)});
        local.field_44.destroy();
        local.field_3C.destroy();
        if (characters4) {
            SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(local.field_1C.length + 1);
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, sizedStoragePool3, 1);
        }
        if (characters3) {
            SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(local.field_14.length + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters3, sizedStoragePool4, 1);
        }
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree3, local.field_28 + 108);
        const s32 value_43 = self->field_90.field_4;
        auto* object5 = &self->field_90;
        const u32 value4 = value_43 != 0 ? u32(s32(object5->field_8.address) - value_43 >> 2) : 0u;
        if (value_43 != 0 && value4 < u32(object5->field_C - value_43 >> 2)) {
            auto* child_8 = object5->field_8.get();
            child_8->guiWidget_0.address = addressOf(cloneSubtree3);
            object5->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = object5->field_8.get();
            checked::checkIteratorRange(value_43, addressOf(child_82));
            exe::function_43DB60(object5, &local.field_5C, object5, child_82, &local);
        }
        auto* cloneSubtree4 = exe::GuiWidget_CloneSubtree(self->guiWidget_118, self->field_310);
        local.field_4.construct(pointer<char>(kText_Icon));
        auto* characters5 = local.field_4.characters.get();
        local.field_C.construct(pointer<char>(kText_mission_mapflag));
        auto* characters6 = local.field_C.characters.get();
        callVirtual(cloneSubtree4, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_C, &local.field_2C, value3), &local.field_34, &local.field_4)});
        local.field_34.destroy();
        local.field_2C.destroy();
        if (characters6) {
            SizedStoragePool* sizedStoragePool5 = pointer<SizedStoragePool>(local.field_C.length + 1);
            auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters6, sizedStoragePool5, 1);
        }
        if (characters5) {
            SizedStoragePool* sizedStoragePool6 = pointer<SizedStoragePool>(local.field_4.length + 1);
            auto* singleton6 = exe::SizedStoragePool_GetSingleton(sizedStoragePool6);
            exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters5, sizedStoragePool6, 1);
        }
        const s32 value_28 = local.field_28;
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree4, value_28 + 108);
        callVirtual(cloneSubtree4, 34, {1, 0, 1.0f});
        checked::checkIterator(u32(value_28) < at<u32>(object4, 8));
        value_42 = value_28 + 1076;
        ++value3;
        local.field_28 = value_42;
    }
    auto* child_5C3 = g_E198AC->field_5C.get();
    checked::checkIndex<52>(advance(child_5C3, 20), 0);
    Object_14* object6 = pointer<Object_14>(child_5C3->field_18 + 36);
    s32 value_44 = object6->field_4;
    checked::checkIteratorRange(value_44, object6->field_8);
    local.field_28 = value_44;
    s32 value5 = 1;
    for (;;) {
        const s32 value_83 = object6->field_8;
        checked::checkIteratorRange(object6->field_4, value_83);
        checked::checkIterator(addressOf(object6) == addressOf(object6));
        if (value_44 == value_83) break;
        checked::checkIterator(u32(value_44) < at<u32>(object6, 8));
        auto* cloneSubtree5 = exe::GuiWidget_CloneSubtree(self->guiWidget_114, self->field_320);
        local.guiWidget_0.address = addressOf(cloneSubtree5);
        local.field_14.construct(pointer<char>(kText_Icon));
        auto* characters7 = local.field_14.characters.get();
        local.field_1C.construct(pointer<char>(kText_mission_mappoint));
        auto* characters8 = local.field_1C.characters.get();
        callVirtual(cloneSubtree5, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_1C, &local.field_3C, value5), &local.field_44, &local.field_14)});
        local.field_44.destroy();
        local.field_3C.destroy();
        if (characters8) {
            SizedStoragePool* sizedStoragePool7 = pointer<SizedStoragePool>(local.field_1C.length + 1);
            auto* singleton7 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters8, sizedStoragePool7, 1);
        }
        if (characters7) {
            SizedStoragePool* sizedStoragePool8 = pointer<SizedStoragePool>(local.field_14.length + 1);
            auto* singleton8 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters7, sizedStoragePool8, 1);
        }
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree5, local.field_28 + 108);
        const s32 value_45 = self->field_B0.field_4;
        auto* object7 = &self->field_B0;
        const u32 value6 = value_45 != 0 ? u32(s32(object7->field_8.address) - value_45 >> 2) : 0u;
        if (value_45 != 0 && value6 < u32(object7->field_C - value_45 >> 2)) {
            auto* child_83 = object7->field_8.get();
            child_83->guiWidget_0.address = addressOf(cloneSubtree5);
            object7->field_8.address = addressOf(&child_83->field_4);
        }
        else {
            auto* child_84 = object7->field_8.get();
            checked::checkIteratorRange(value_45, addressOf(child_84));
            exe::function_43DB60(object7, &local.field_5C, object7, child_84, &local);
        }
        auto* cloneSubtree6 = exe::GuiWidget_CloneSubtree(self->guiWidget_118, self->field_320);
        local.field_4.construct(pointer<char>(kText_Icon));
        auto* characters9 = local.field_4.characters.get();
        local.field_C.construct(pointer<char>(kText_mission_mapflag));
        auto* characters10 = local.field_C.characters.get();
        callVirtual(cloneSubtree6, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_C, &local.field_2C, value5), &local.field_34, &local.field_4)});
        local.field_34.destroy();
        local.field_2C.destroy();
        if (characters10) {
            SizedStoragePool* sizedStoragePool9 = pointer<SizedStoragePool>(local.field_C.length + 1);
            auto* singleton9 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters10, sizedStoragePool9, 1);
        }
        if (characters9) {
            SizedStoragePool* sizedStoragePool10 = pointer<SizedStoragePool>(local.field_4.length + 1);
            auto* singleton10 = exe::SizedStoragePool_GetSingleton(sizedStoragePool10);
            exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters9, sizedStoragePool10, 1);
        }
        const s32 value_282 = local.field_28;
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree6, value_282 + 108);
        checked::checkIterator(u32(value_282) < at<u32>(object6, 8));
        ++value5;
        local.field_28 = value_282 + 1076;
        value_44 = local.field_28;
    }
    auto* child_5C4 = g_E198AC->field_5C.get();
    checked::checkIndex<52>(advance(child_5C4, 20), 3);
    Object_15* object8 = pointer<Object_15>(child_5C4->field_18 + 156);
    s32 value_46 = object8->field_24.field_4;
    auto* object9 = &object8->field_24;
    checked::checkIteratorRange(value_46, object9->field_8);
    local.field_28 = value_46;
    s32 value7 = 1;
    for (;;) {
        const s32 value_84 = object9->field_8;
        checked::checkIteratorRange(object9->field_4, value_84);
        checked::checkIterator(addressOf(object9) == addressOf(object9));
        if (value_46 == value_84) break;
        checked::checkIterator(u32(value_46) < at<u32>(object9, 8));
        auto* cloneSubtree7 = exe::GuiWidget_CloneSubtree(self->guiWidget_114, self->field_31C);
        local.guiWidget_0.address = addressOf(cloneSubtree7);
        local.field_14.construct(pointer<char>(kText_Icon));
        auto* characters11 = local.field_14.characters.get();
        local.field_1C.construct(pointer<char>(kText_mission_mappoint));
        auto* characters12 = local.field_1C.characters.get();
        callVirtual(cloneSubtree7, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_1C, &local.field_3C, value7), &local.field_44, &local.field_14)});
        local.field_44.destroy();
        local.field_3C.destroy();
        if (characters12) {
            SizedStoragePool* sizedStoragePool11 = pointer<SizedStoragePool>(local.field_1C.length + 1);
            auto* singleton11 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters12, sizedStoragePool11, 1);
        }
        if (characters11) {
            SizedStoragePool* sizedStoragePool12 = pointer<SizedStoragePool>(local.field_14.length + 1);
            auto* singleton12 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, characters11, sizedStoragePool12, 1);
        }
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree7, local.field_28 + 108);
        const s32 value_47 = self->field_D0.field_4;
        auto* object10 = &self->field_D0;
        const u32 value8 = value_47 != 0 ? u32(s32(object10->field_8.address) - value_47 >> 2) : 0u;
        if (value_47 != 0 && value8 < u32(object10->field_C - value_47 >> 2)) {
            auto* child_85 = object10->field_8.get();
            child_85->guiWidget_0.address = addressOf(cloneSubtree7);
            object10->field_8.address = addressOf(&child_85->field_4);
        }
        else {
            auto* child_86 = object10->field_8.get();
            checked::checkIteratorRange(value_47, addressOf(child_86));
            exe::function_43DB60(object10, &local.field_5C, object10, child_86, &local);
        }
        auto* cloneSubtree8 = exe::GuiWidget_CloneSubtree(self->guiWidget_118, self->field_31C);
        local.field_4.construct(pointer<char>(kText_Icon));
        auto* characters13 = local.field_4.characters.get();
        local.field_C.construct(pointer<char>(kText_mission_mapflag));
        auto* characters14 = local.field_C.characters.get();
        callVirtual(cloneSubtree8, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_C, &local.field_2C, value7), &local.field_34, &local.field_4)});
        local.field_34.destroy();
        local.field_2C.destroy();
        if (characters14) {
            SizedStoragePool* sizedStoragePool13 = pointer<SizedStoragePool>(local.field_C.length + 1);
            auto* singleton13 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, characters14, sizedStoragePool13, 1);
        }
        if (characters13) {
            SizedStoragePool* sizedStoragePool14 = pointer<SizedStoragePool>(local.field_4.length + 1);
            auto* singleton14 = exe::SizedStoragePool_GetSingleton(sizedStoragePool14);
            exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, characters13, sizedStoragePool14, 1);
        }
        const s32 value_283 = local.field_28;
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree8, value_283 + 108);
        checked::checkIterator(u32(value_283) < at<u32>(object9, 8));
        ++value7;
        local.field_28 = value_283 + 1076;
        value_46 = local.field_28;
    }
    auto* child_5C5 = g_E198AC->field_5C.get();
    checked::checkIndex<52>(advance(child_5C5, 20), 4);
    Object_17* object11 = pointer<Object_17>(child_5C5->field_18 + 208);
    s32 value_48 = object11->field_24.field_4;
    auto* object12 = &object11->field_24;
    checked::checkIteratorRange(value_48, object12->field_8);
    local.field_28 = value_48;
    s32 value9 = 1;
    for (;;) {
        const s32 value_85 = object12->field_8;
        checked::checkIteratorRange(object12->field_4, value_85);
        checked::checkIterator(addressOf(object12) == addressOf(object12));
        if (value_48 == value_85) return;
        checked::checkIterator(u32(value_48) < at<u32>(object12, 8));
        auto* cloneSubtree9 = exe::GuiWidget_CloneSubtree(self->guiWidget_114, self->field_318);
        local.guiWidget_0.address = addressOf(cloneSubtree9);
        local.field_14.construct(pointer<char>(kText_Icon));
        auto* characters15 = local.field_14.characters.get();
        local.field_1C.construct(pointer<char>(kText_mission_mappoint));
        auto* characters16 = local.field_1C.characters.get();
        callVirtual(cloneSubtree9, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_1C, &local.field_3C, value9), &local.field_44, &local.field_14)});
        local.field_44.destroy();
        local.field_3C.destroy();
        if (characters16) {
            SizedStoragePool* sizedStoragePool15 = pointer<SizedStoragePool>(local.field_1C.length + 1);
            auto* singleton15 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton15, singleton15, characters16, sizedStoragePool15, 1);
        }
        if (characters15) {
            SizedStoragePool* sizedStoragePool16 = pointer<SizedStoragePool>(local.field_14.length + 1);
            auto* singleton16 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton16, singleton16, characters15, sizedStoragePool16, 1);
        }
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree9, local.field_28 + 108);
        const s32 value_49 = self->field_F0.field_4;
        auto* object13 = &self->field_F0;
        const u32 value10 = value_49 != 0 ? u32(s32(object13->field_8.address) - value_49 >> 2) : 0u;
        if (value_49 != 0 && value10 < u32(object13->field_C - value_49 >> 2)) {
            auto* child_87 = object13->field_8.get();
            child_87->guiWidget_0.address = addressOf(cloneSubtree9);
            object13->field_8.address = addressOf(&child_87->field_4);
        }
        else {
            auto* child_88 = object13->field_8.get();
            checked::checkIteratorRange(value_49, addressOf(child_88));
            exe::function_43DB60(object13, &local.field_5C, object13, child_88, &local);
        }
        auto* cloneSubtree10 = exe::GuiWidget_CloneSubtree(self->guiWidget_118, self->field_318);
        local.field_4.construct(pointer<char>(kText_Icon));
        auto* characters17 = local.field_4.characters.get();
        local.field_C.construct(pointer<char>(kText_mission_mapflag));
        auto* characters18 = local.field_C.characters.get();
        callVirtual(cloneSubtree10, 11 /* AssignNodeName */, {exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_C, &local.field_54, value9), &local.field_4C, &local.field_4)});
        local.field_4C.destroy();
        local.field_54.destroy();
        if (characters18) {
            SizedStoragePool* sizedStoragePool17 = pointer<SizedStoragePool>(local.field_C.length + 1);
            auto* singleton17 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton17, singleton17, characters18, sizedStoragePool17, 1);
        }
        if (characters17) {
            SizedStoragePool* sizedStoragePool18 = pointer<SizedStoragePool>(local.field_4.length + 1);
            auto* singleton18 = exe::SizedStoragePool_GetSingleton(sizedStoragePool18);
            exe::SizedStoragePool_ReturnBlock(singleton18, singleton18, characters17, sizedStoragePool18, 1);
        }
        const s32 value_284 = local.field_28;
        exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree10, value_284 + 108);
        callVirtual(cloneSubtree10, 34, {1, 0, 1.0f});
        checked::checkIterator(u32(value_284) < at<u32>(object12, 8));
        ++value9;
        local.field_28 = value_284 + 1076;
        value_48 = local.field_28;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mainMenuScreen::buildMissionMapIcons), "auto_menu", "MainMenuScreen_BuildMissionMapIcons", GAME_MEMBER(MainMenuScreen_BuildMissionMapIcons)},
};
extern "C" const x32::Fn k3a_0058D9E0 = GAME_MEMBER(MainMenuScreen_BuildMissionMapIcons); extern "C" void k3_0058D9E0(x32::Cpu& c) { k3a_0058D9E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
