// by hand: fix_network, 15.12.2026; the judge: weak
#include "h4da780_calls.h"
#include "own/mission/mission_end.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h4da780 {
namespace {
// 4DA780
// to polish: long
void Game_TeardownSessionState(Game* self) {
    const s32 state = self->state;
    if (state != 1 && state != 2 && state != 4) {
        g_F874FD = 0;
        auto* engineMovie_38 = self->engineMovie_38.get();
        if (engineMovie_38 && engineMovie_38->field_60 == 1) {
            exe::EngineMovie_Stop(engineMovie_38, 0);
            auto* engineMovie_382 = self->engineMovie_38.get();
            if (engineMovie_382) {
                exe::CutscenePlayer_Destruct(engineMovie_382);
                exe::free(engineMovie_382);
                self->engineMovie_38.address = 0;
            }
            self->engineMovie_38.address = 0;
        }
        exe::GameDynamicsList_ReleaseAll(self->dynamics);
        exe::AvoidZoneManager_ClearGroups(exe::AvoidZoneManager_GetSingleton(0));
        exe::Game_SetCinematicMode(self, 1, 0, 1);
        exe::Session_PurgeNetEntityMessages(&self->session);
        const s32 global_F8BBD8 = g_F8BBD8;
        String string2{};
        if (at<float>(pointer<char>(global_F8BBD8), 108) != 1.0f) {
            string2.characters.address = global_F8BBD8;
            at<float>(pointer<char>(global_F8BBD8), 108) = 1.0f;
            const s32 global_F8BBD82 = g_F8BBD8;
            string2.characters.address = bitsOf(at<float>(pointer<char>(global_F8BBD82), 76));
            exe::SoundManager_ApplyGlobalLevel(global_F8BBD82, string2.characters);
        }
        exe::StreamedDialogManager_ClearChannels(g_F8BBCC);
        string2.characters.address = bitsOf(1.0f);
        exe::StreamedDialogManager_SetTargetLevel(g_F8BBCC, string2.characters);
        String string{};
        string.length = bitsOf(0.0f);
        string2.length = bitsOf(0.0f);
        string2.characters.address = bitsOf(0.0f);
        Object_10 local2{};
        local2.field_0 = 1.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local2.field_C = 0.0f;
        local2.field_10 = 0.0f;
        local2.field_14 = 1.0f;
        local2.field_18 = 0.0f;
        local2.field_1C = 0.0f;
        local2.field_20 = 0.0f;
        local2.field_24 = 0.0f;
        local2.field_28 = 1.0f;
        local2.field_2C = 0.0f;
        local2.field_30 = 0.0f;
        local2.field_34 = 0.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 1.0f;
        s32 local[2]{};
        *local = addressOf(&string);
        callVirtual(pointer<void>(g_F8BBD8), 1, {&local2, string.length, string2.length, string2.characters});
        string.length = bitsOf(0.0f);
        string2.length = bitsOf(0.0f);
        string2.characters.address = bitsOf(0.0f);
        local2.field_0 = 1.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local2.field_C = 0.0f;
        local2.field_10 = 0.0f;
        local2.field_14 = 1.0f;
        local2.field_18 = 0.0f;
        local2.field_1C = 0.0f;
        local2.field_20 = 0.0f;
        local2.field_24 = 0.0f;
        local2.field_28 = 1.0f;
        local2.field_2C = 0.0f;
        local2.field_30 = 0.0f;
        local2.field_34 = 0.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 1.0f;
        *local = addressOf(&string);
        callVirtual(pointer<void>(g_F8BBD8), 1, {&local2, string.length, string2.length, string2.characters});
        exe::GameInputContexts_PushLevel(self, 0);
        exe::GameInputContexts_PushLevel_4D8AE0(self, 0, string2.length, string2.characters);
        exe::GameInputContexts_PushLevel_4D8B70(self, 0, 0, string.length);
        exe::GameInputContexts_SetLevel4Set(self, 0, 0, 0);
        exe::FrontEndScreens_SetLevel1Set(0, 0, 0);
        exe::FrontEndScreens_SetLevel2Set(0, 0, 0);
        exe::FrontEndScreens_SetLevel3Set(0, 0, 0);
        exe::FrontEndScreens_SetLevel4Set(0, 0, 0);
        s32 value = 1;
        do {
            if (exe::InputManager_GetContextLevel(exe::InputManager_GetSingleton(0), value) > 1) {
                exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), value, 0);
            }
            ++value;
        } while (value <= 30);
        s32 length2 = at<s32>(pointer<u8>(self->field_5B0.field_4), 4);
        const s32 value2 = at<u8>(pointer<String>(length2), 17);
        auto* object = &self->field_5B0;
        *local = length2;
        if (value2 == 0) {
            s32 value3{};
            do {
                exe::STL_IntOnlyTree_DestroySubtree_N14(object, at<s32>(pointer<String>(length2), 8));
                length2 = pointer<String>(length2)->length;
                exe::free(*local);
                value3 = at<u8>(pointer<String>(length2), 17);
                *local = length2;
            } while (value3 == 0);
        }
        const s32 value_4 = object->field_4;
        pointer<String>(value_4)->characters.address = value_4;
        const s32 value_42 = object->field_4;
        object->field_8 = 0;
        pointer<String>(value_42)->length = value_42;
        const s32 value_43 = object->field_4;
        at<s32>(pointer<String>(value_43), 8) = value_43;
        auto* object2 = &self->field_5BC;
        exe::STL_GameStringPayloadTree_DestroySubtree_N28(object2, self->field_5BC.field_4->field_4);
        auto* child_4 = object2->field_4.get();
        child_4->field_4.address = addressOf(child_4);
        auto* child_42 = object2->field_4.get();
        object2->field_8 = 0;
        child_42->field_0.address = addressOf(child_42);
        auto* child_43 = object2->field_4.get();
        child_43->field_8.address = addressOf(child_43);
        exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 30, 0);
        exe::InputDeviceTable_ResetSlots(g_F8BBF4);
        exe::GuiManager_SetPointerVisible(exe::GuiManager_GetOrCreate(0), 1);
        auto* child_19D4 = self->field_19D4.get();
        const s32 global_CE2220 = g_CE2220;
        if (child_19D4) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_19D4, 4)}) == 0) callVirtual(child_19D4, 0);
            self->field_19D4.address = 0;
        }
        self->field_19D4.address = 0;
        auto* child_19DC = self->field_19DC.get();
        if (child_19DC) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_19DC, 4)}) == 0) callVirtual(child_19DC, 0);
            self->field_19DC.address = 0;
        }
        self->field_19DC.address = 0;
        auto* child_19E0 = self->field_19E0.get();
        if (child_19E0) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_19E0, 4)}) == 0) callVirtual(child_19E0, 0);
            self->field_19E0.address = 0;
        }
        self->field_19E0.address = 0;
        Object_19* object_19{};
        if (!self->missionEntity_1ED4) {
            object_19 = g_E198C4.get();
        }
        else {
            exe::function_4254B0(kText_new_cameramover_setted_d, 0);
            auto* missionEntity_1ED4 = self->missionEntity_1ED4.get();
            if (missionEntity_1ED4) {
                exe::MissionEntity_Kill(missionEntity_1ED4, 2);
                self->missionEntity_1ED4.address = 0;
            }
            self->missionEntity_1ED4.address = 0;
            object_19 = g_E198C4.get();
            if (object_19) g_E19894 = 0;
        }
        auto* camera = self->camera.get();
        if (camera) {
            exe::Node_UnlinkAndRelease(camera);
            self->camera.address = 0;
            object_19 = g_E198C4.get();
        }
        if (object_19) {
            callVirtual(object_19, 0, {1});
            g_E198C4.address = 0;
        }
        exe::Game_DestroyWorld(self);
        ::mission_end::forgetUnits();                                     // ours: the tables by unit address go with the units
        exe::ParentList_ClearRawHeaderStorage(&self->field_1964);
        exe::ParentList_ClearRawHeaderStorage(&self->field_1970);
        exe::ParentList_ClearRawHeaderStorage(&self->field_197C);
        exe::ParentList_ClearRawHeaderStorage(&self->field_1988);
        exe::ParentList_ClearRawHeaderStorage(&self->field_1994);
        exe::ParentList_ClearRawHeaderStorage(&self->field_19A0);
        exe::ParentList_ClearRawHeaderStorage(&self->field_19AC);
        exe::ParentList_ClearRawHeaderStorage(&self->allUnits);
        auto* sceneDatabase = g_E18680.get();
        if (sceneDatabase) exe::SceneDatabase_ReleaseRecordsAndPending(sceneDatabase);
        auto* object_23 = g_E18A78.get();
        if (object_23 && call<s32>(u32(global_CE2220), 0, {advance(object_23, 4)}) == 0) callVirtual(object_23, 0);
        g_E18A78.address = 0;
        exe::Recon_DestroyAllSlots();
        exe::Observer_PurgeLocked();
        exe::MarkerClasses_Clear();
        const u32 value_8 = self->field_718C.field_8;
        auto* object3 = &self->field_718C;
        s32 value_44 = object3->field_4;
        const u32 value_82 = object3->field_8;
        *local = value_44;
        if (u32(value_44) > value_82) value_44 = *local;
        exe::function_4D17C0(object3, local, object3, value_44, object3, value_8);
        if (self->sessionMode != 0) {
            auto* object4 = &self->chosenClasses;
            auto* object5 = &self->field_755;
            s32 value4 = 8;
            for (;;) {
                at<u8>(object5, -1) = 0;
                object5->field_0 = 1;
                object5->field_3 = 65533;
                object5->field_B = 0;
                object5->field_E = 0;
                object4->field_0 = 0;
                object5->field_103 = -1;
                object4 = advance(object4, 4);
                object5 = advance(object5, 280);
                const s32 value5 = value4 - 1;
                if (value4 == 1) break;
                value4 = value5;
            }
        }
        if (self->sessionMode == 1) {
            auto* child_2078 = self->field_2078.get();
            if (child_2078->field_9C == 4 && child_2078->field_9C != 3) child_2078->field_9C = 3;
        }
        if (self->sessionMode == 2) {
            auto* child_207C = self->field_207C.get();
            if (child_207C->field_9C == 8 && child_207C->field_9C != 7) child_207C->field_9C = 7;
        }
        exe::GamepadForce_ClearAllChannels();
        auto* luaMachine_4 = self->scriptHost->luaMachine_4.get();
        if (luaMachine_4) exe::LuaMachine_RunString(luaMachine_4, kText_collectgarbage_collect, 0, 0, 2);
        exe::Game_ReleaseSessionRenderResources(self);
        callVirtual(g_F8D394.get(), 58);
        string2.characters.address = bitsOf(0.0f);
        exe::MissionClock_ResetState(string2.characters);
        string.length = bitsOf(0.0f);
        string2.length = bitsOf(0.0f);
        string2.characters.address = bitsOf(0.0f);
        local2.field_0 = 1.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local2.field_C = 0.0f;
        local2.field_10 = 0.0f;
        local2.field_14 = 1.0f;
        local2.field_18 = 0.0f;
        local2.field_1C = 0.0f;
        local2.field_20 = 0.0f;
        local2.field_24 = 0.0f;
        local2.field_28 = 1.0f;
        local2.field_2C = 0.0f;
        local2.field_30 = 0.0f;
        local2.field_34 = 0.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 1.0f;
        *local = addressOf(&string);
        callVirtual(pointer<void>(g_F8BBD8), 1, {&local2, string.length, string2.length, string2.characters});
        string.length = bitsOf(0.0f);
        string2.length = bitsOf(0.0f);
        string2.characters.address = bitsOf(0.0f);
        local2.field_40 = 1.0f;
        local2.field_44 = 0.0f;
        local2.field_48 = 0.0f;
        local2.field_4C = 0.0f;
        local2.field_50 = 0.0f;
        local2.field_54 = 1.0f;
        local2.field_58 = 0.0f;
        local2.field_5C = 0.0f;
        local2.field_60 = 0.0f;
        local2.field_64 = 0.0f;
        local2.field_68 = 1.0f;
        local2.field_6C = 0.0f;
        local2.field_70 = 0.0f;
        local2.field_74 = 0.0f;
        local2.field_78 = 0.0f;
        local2.field_7C = 1.0f;
        *local = addressOf(&string);
        callVirtual(pointer<void>(g_F8BBD8), 1, {&local2.field_40, string.length, string2.length, string2.characters});
        exe::NativeStringSet_EraseSubtree(game::exe::var::data::data_E18A60, g_E18A64->field_4);
        auto* object_28 = g_E18A64.get();
        object_28->field_4.address = addressOf(object_28);
        auto* object_282 = g_E18A64.get();
        g_E18A68 = 0;
        object_282->field_0.address = addressOf(object_282);
        auto* object_283 = g_E18A64.get();
        object_283->field_8.address = addressOf(object_283);
        auto* object_29 = g_E18A70.get();
        auto* child_44 = object_29->field_4.get();
        if (child_44->field_19 == 0) {
            for (;;) {
                exe::function_4C1FF0(game::exe::var::data::data_E18A6C, child_44->field_8);
                auto* child_0 = child_44->field_0.get();
                exe::free(child_44);
                if (child_0->field_19 != 0) break;
                child_44 = child_0;
            }
            object_29 = g_E18A70.get();
        }
        object_29->field_4.address = addressOf(object_29);
        auto* object_292 = g_E18A70.get();
        g_E18A74 = 0;
        object_292->field_0.address = addressOf(object_292);
        auto* object_293 = g_E18A70.get();
        object_293->field_8.address = addressOf(object_293);
        g_E188BD = 0;
        exe::AllocationStats_LogStartupReport(kText_After_scene_term);
        callVirtual(g_F8D394.get(), 28, {kText_PostScnTermTextures});
        exe::SoundSystem_SampleFmodMemoryStats(kText_PostScnTermSounds);
        callVirtual(g_F8D394.get(), 30, {kText_PostScnTermShaders});
        exe::GuiManager_GetOrCreate(0);
        exe::function_AA0F30();
        *local = addressOf(&string2);
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, 17, 1);
        const s32 characters = string2.characters.address;
        String* string3{};
        if (characters == 0) {
            string3 = &string2;
        }
        else {
            string3 = pointer<String>(string2.length + 1);
            std::memcpy(pointer<void>(characters), pointer<void>(kText_PostScnTermModels), addressOf(string3));
        }
        auto* singleton = exe::ResourceManager_GetSingleton(0);
        exe::ResourceManager_DumpCsv(singleton, string2.length, string2.characters);
        exe::Game_SetCinematicMode(self, 0, 0, 1);
        auto* mainMenuCommandOwner = g_E1930C.get();
        if (mainMenuCommandOwner) exe::MainMenuCommandOwner_SetHelpVariant(mainMenuCommandOwner, 0);
        exe::GuiAnimatedValue_Restart(exe::GuiManager_GetOrCreate(0), 1);
        exe::Dyn_World_FlushPendingBodyRemovals(self->dyn_18, string3);
        exe::Game_NilScriptAddedGlobals(self);
        auto* object_32 = g_E188B4.get();
        while (object_32) {
            callVirtual(object_32, 0);
            object_32 = object_32->field_8.get();
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Game_TeardownSessionState), "auto_network", "Game_TeardownSessionState", GAME_MEMBER(Game_TeardownSessionState)},
};
extern "C" const x32::Fn k3a_004DA780 = GAME_MEMBER(Game_TeardownSessionState); extern "C" void k3_004DA780(x32::Cpu& c) { k3a_004DA780(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
