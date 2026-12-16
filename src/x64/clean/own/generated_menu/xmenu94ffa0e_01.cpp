// xmenu94ffa0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu94ffa0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu94ffa0e {
namespace {
// 94FFA0
Object_1* scene_text_writer_manipulator(Object_1* self, s32 code) {
    if (code == 0) {
        callVirtual(self, 0, {kText_x, 2});
        self->field_4 = 0;
        return self;
    }
    if (code == 1) {
        std::memset(pointer<void>(game::exe::var::data::numberBuffer), s8(self->field_10), u32(self->field_C));
        callVirtual(self, 0, {game::exe::var::data::numberBuffer, self->field_C});
    }
    return self;
}

// 9500A0
u8* SceneTextChunkList_Join(SceneTextChunkList* self) {
    auto* new_ = exe::operator_new(self->field_1C + 1);
    auto* child_14 = self->field_14.get();
    u8* p{};
    if (!child_14) {
        p = new_;
    }
    else {
        p = new_;
        do {
            std::memcpy(p, advance(child_14, 4), u32(child_14->field_804));
            p = advance(p, child_14->field_804);
            child_14 = child_14->field_808.get();
        } while (child_14);
    }
    *p = 0;
    return new_;
}

// 9502E0
void SceneTextChunkList_AppendChunk(SceneTextChunkList* self) {
    auto* allocate2 = as<Object_3>(allocate(2060u));
    if (!allocate2) {
        self->field_18.address = 0;
        self->field_14.address = 0;
        self->field_1C = 0;
        return;
    }
    allocate2->table = kTable_SceneTextChunkList;
    allocate2->field_804 = 0;
    allocate2->field_808.address = 0;
    self->field_18.address = addressOf(allocate2);
    self->field_14.address = addressOf(allocate2);
    self->field_1C = 0;
}

// 950320
void SceneTextChunkList_Clear(SceneTextChunkList* self) {
    auto* child_14 = self->field_14.get();
    if (child_14) {
        callVirtual(child_14, 0, {1});
        self->field_14.address = 0;
    }
    self->field_18.address = 0;
    self->field_14.address = 0;
    self->field_1C = 0;
}

// 96E8F0
void WarningManager_PostFriendlyFireText(WarningManager* self) {
    self->field_180 = 2;
    String string{};
    string.length = 0;
    self->field_17C = g_F876A4 + 0.25f;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 23, 1);
    auto* characters = string.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_ingame_warning_friendly), u32(string.length + 1));
    Object_6 local{};
    local.field_0 = 0.1f;
    local.field_8 = 0.1f;
    local.field_4 = 0.9f;
    local.field_C = 1.0f;
    exe::HudWarningScreen_ShowSecondText(g_E198C4->hudWarningScreen_C4, &string, &local, 2);
    string.destroy();
}

// 972CF0
void GuiSubscription_Load(GuiSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->guiName, 0, kText_guiName);
    exe::ArchiveReader_LoadBoolSet(archiveReader, &self->enter, 0, kText_enter);
}

// 97CAD0
GuiSubscription* GuiSubscription_Construct(GuiSubscription* self) {
    self->values = 0;
    self->field_8 = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_GuiSubscription;
    self->guiName = kTable_HitSubscription;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    object->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_20;
    self->enter = kTable_ExitZoneSubscription;
    auto* result = exe::function_96BAA0();
    object2->field_4.address = addressOf(result);
    result->field_E = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    return self;
}

// 985250
void WarningManager_DispatchGuiChannel(WarningManager* self, s32 arg1, s32 arg2) {
    auto* child_24 = self->field_24.get();
    struct { Object_14 part; u8 rest[16]; } local_{};
    Object_14& local = local_.part;
    local.field_C = kTable_WarningManager;
    local.field_10.address = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    self->field_104 = 0;
    self->field_105 = 0;
    local.field_4.length = 0;
    local.field_4.characters.address = 0;
    exe::NativeString_Resize(&local.field_4, 3, 1);
    auto* characters = local.field_4.characters.get();
    const s32 length2 = local.field_4.length;
    if (characters) std::memcpy(characters, pointer<void>(kText_gui), u32(length2 + 1));
    auto* channelIndex = exe::WarningManager_ChannelIndex(advance(self, 248), &local.field_4);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    if (channelIndex->field_8 != 0) {
        local.field_28.address = 0;
        local.field_2C = 0;
        local.field_30 = 0;
        auto* allocate2 = as<WarningEventRecord>(allocate(12u));
        local.warningEventRecord_0.address = addressOf(allocate2);
        String string{};
        WarningEventRecord* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            exe::NativeString_CopyConstruct(&string, arg1);
            construct = exe::WarningEventRecord_Construct(allocate2, string.length, string.characters);
        }
        local.warningEventRecord_0.address = addressOf(construct);
        exe::function_975EA0(&local.field_24, &local);
        auto* allocate3 = as<WarningEventRecord>(allocate(8u));
        if (!allocate3) {
            allocate3 = nullptr;
        }
        else {
            allocate3->field_0 = kTable_WarningManager_;
            allocate3->field_4 = u8(arg2);
        }
        local.warningEventRecord_0.address = addressOf(allocate3);
        exe::function_975EA0(&local.field_24, &local);
        local.field_18.address = 0;
        local.field_1C.address = 0;
        local.field_20 = 0;
        exe::WarningChannel_Evaluate(channelIndex, &local.field_24, &local.field_14);
        auto* child_28 = local.field_28.get();
        for (u32 i = 0u; child_28 && i < u32(local.field_2C - s32(addressOf(child_28)) >> 2); ++i) {
            auto* child_282 = child_28[i].get();
            auto* p = as<s32>(child_28 + i);
            if (child_282) {
                callVirtual(child_282, 0, {1});
                *p = 0;
                child_28 = local.field_28.get();
            }
        }
        auto* child_18 = local.field_18.get();
        if (child_18 && s32(local.field_1C.address - addressOf(child_18)) >> 3 != 0) {
            auto* allocate4 = as<LuaVariantVector>(allocate(12u));
            if (!allocate4) {
                allocate4 = nullptr;
            }
            else {
                allocate4->data = 0;
                allocate4->size = 0;
                allocate4->capacity = 0;
            }
            exe::variant_construct_string(&local.field_34, arg1);
            exe::LuaVariantVector_PushBack(allocate4, &local.field_34);
            exe::variant_destruct(&local.field_34);
            exe::variant_construct_bool(&local.field_34, arg2);
            exe::LuaVariantVector_PushBack(allocate4, &local.field_34);
            exe::variant_destruct(&local.field_34);
            u32 value = 0u;
            for (;;) {
                child_18 = local.field_18.get();
                if (!child_18 || value >= u32(s32(local.field_1C.address - addressOf(child_18)) >> 3)) break;
                exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, child_18 + s32(value), allocate4, 0, -1);
                ++value;
            }
            if (allocate4) {
                exe::LuaVariantVector_Resize(allocate4, 0);
                exe::free(allocate4->data);
                exe::free_BF65AC(allocate4);
                child_18 = local.field_18.get();
            }
            child_28 = local.field_28.get();
            self->field_105 = 1;
        }
        if (child_18) {
            auto* child_1C = local.field_1C.get();
            if (child_18 != child_1C) {
                do {
                    child_18->destroy();
                    ++child_18;
                } while (child_18 != child_1C);
                child_18 = local.field_18.get();
            }
            exe::free_BF65AC(child_18);
            child_28 = local.field_28.get();
        }
        local.field_18.address = 0;
        local.field_1C.address = 0;
        local.field_20 = 0;
        if (child_28) exe::free_BF65AC(child_28);
    }
    if (child_24) {
        --child_24->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
}

// 98C7F0
s32 HardwareInfo_CpuSpeed(HardwareInfo* self) {
    return self->field_30;
}

// 98C800
s32 HardwareInfo_MemorySize(HardwareInfo* self) {
    return self->field_2C;
}

// 98C810
s32 function_98C810(s32 value) {
    return value + 564;
}

// 98C870
s32 HardwareInfo_GpuDeviceId(HardwareInfo* self) {
    const s32 gpuRow = self->gpuRow;
    return at<s32>(game::exe::var::data::data_E0CFF4, s32(gpuRow & ((gpuRow < 0) - 1)) * 12);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::scene_text_writer_manipulator), "auto_menu", "scene_text_writer_manipulator", GAME_MEMBER(scene_text_writer_manipulator)},
    {EXE_ROW(fn::menu::SceneTextChunkList_Join), "auto_menu", "SceneTextChunkList_Join", GAME_MEMBER(SceneTextChunkList_Join)},
    {EXE_ROW(fn::menu::SceneTextChunkList_AppendChunk), "auto_menu", "SceneTextChunkList_AppendChunk", GAME_MEMBER(SceneTextChunkList_AppendChunk)},
    {EXE_ROW(fn::models::BSP_SceneTextChunkList_Clear), "auto_menu", "SceneTextChunkList_Clear", GAME_MEMBER(SceneTextChunkList_Clear)},
    {EXE_ROW(fn::menu::WarningManager_PostFriendlyFireText), "auto_menu", "WarningManager_PostFriendlyFireText", GAME_MEMBER(WarningManager_PostFriendlyFireText)},
    {EXE_ROW(fn::menu::GuiSubscription_Load), "auto_menu", "GuiSubscription_Load", GAME_MEMBER(GuiSubscription_Load)},
    {EXE_ROW(fn::menu::GuiSubscription_Construct), "auto_menu", "GuiSubscription_Construct", GAME_MEMBER(GuiSubscription_Construct)},
    {EXE_ROW(fn::hud::BSP_WarningManager_DispatchGuiChannel), "auto_menu", "WarningManager_DispatchGuiChannel", GAME_MEMBER(WarningManager_DispatchGuiChannel)},
    {EXE_ROW(fn::other::BSP_HardwareInfo_CpuSpeed), "auto_menu", "HardwareInfo_CpuSpeed", GAME_MEMBER(HardwareInfo_CpuSpeed)},
    {EXE_ROW(fn::other::BSP_HardwareInfo_MemorySize), "auto_menu", "HardwareInfo_MemorySize", GAME_MEMBER(HardwareInfo_MemorySize)},
    {EXE_ROW(fn::menu::fn_98C810), "auto_menu", "function_98C810", GAME_MEMBER(function_98C810)},
    {EXE_ROW(fn::other::BSP_HardwareInfo_GpuDeviceId), "auto_menu", "HardwareInfo_GpuDeviceId", GAME_MEMBER(HardwareInfo_GpuDeviceId)},
};
extern "C" const x32::Fn k3a_00950320 = GAME_MEMBER(SceneTextChunkList_Clear); extern "C" void k3_00950320(x32::Cpu& c) { k3a_00950320(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00985250 = GAME_MEMBER(WarningManager_DispatchGuiChannel); extern "C" void k3_00985250(x32::Cpu& c) { k3a_00985250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098C7F0 = GAME_MEMBER(HardwareInfo_CpuSpeed); extern "C" void k3_0098C7F0(x32::Cpu& c) { k3a_0098C7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098C800 = GAME_MEMBER(HardwareInfo_MemorySize); extern "C" void k3_0098C800(x32::Cpu& c) { k3a_0098C800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098C810 = GAME_MEMBER(function_98C810); extern "C" void k3_0098C810(x32::Cpu& c) { k3a_0098C810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098C870 = GAME_MEMBER(HardwareInfo_GpuDeviceId); extern "C" void k3_0098C870(x32::Cpu& c) { k3a_0098C870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
