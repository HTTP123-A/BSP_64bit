#include "own/scene/world_state.h"
// xscene4c6890e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene4c6890e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4c6890e {
namespace {
// 4C6890
// to polish: 6 places without a name, block left with break
void Game_SelectSceneRecord(Game* self, s32 arg1) {
    const s32 value_0 = self->field_5F0.field_0;
    if (value_0 == 0 || arg1 < 0 || arg1 > value_0) arg1 = 0;
    bool leave = false;
    auto* child_5F4 = self->field_5F4.get();
    self->field_60C = arg1;
    Object_6* child_8{};
    Object_5* child_4{};
    if (arg1 > 0) {
        bool leave2 = false;
        while (child_5F4) {
            child_4 = child_5F4->field_4.get();
            if (!child_4) {
                child_4 = child_5F4;
                child_8 = child_4->field_8.get();
                leave = true;
                break;
            }
            --arg1;
            if (arg1 <= 0) {
                leave2 = true;
                break;
            }
            child_5F4 = child_4;
        }
        if (!leave && !leave2) {
            child_8 = nullptr;
            leave = true;
        }
    }
    else {
        child_4 = child_5F4;
    }
    if (!leave) child_8 = !child_4 ? nullptr : child_4->field_8.get();
    auto* string = &self->field_600;
    self->mission.address = addressOf(child_8);
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    if (self->mission) {
        self->field_2015 = g_E188A8->field_5FC->field_1098;
        auto* object_7 = g_E188A8.get();
        s32 value_614{};
        if (object_7->field_61C == 0) {
            value_614 = object_7->field_614;
            if (object_7->field_1FE4 == 0 && value_614 != 9 && value_614 != 8) value_614 = 8;
        }
        else {
            value_614 = object_7->field_614;
        }
        self->field_2028 = value_614;
        if (self->sessionMode == 1 && callVirtual<bool>(g_F8A2FC.get(), 102)) {
            callVirtual(g_F8A2FC.get(), 94, {at<s32>(g_E188A8->field_5FC, 4248)});
            const s32 value_2064 = self->field_2064;
            const s32 value_2060 = self->field_2060;
            const s32 value = s8(self->field_201D);
            const s32 value2 = s8(self->field_201C);
            void* p = &self->field_2020;
            callVirtual(g_F8A2FC.get(), 95, {p, value2, value, value_2060, value_2064, self->field_2068, self->field_206C});
        }
        do {
            s32 value3{};
            if (self->mission->field_988 <= 0) {
                value3 = 0;
            }
            else {
                auto* object = as<Object_9>(advance(self, -0xCE298C));
                s32 value4 = 0;
                value3 = 0;
                s32 value_02{};
                s32 value_03{};
                do {
                    object->field_CE399C = 1;
                    object->field_CE39BC = at<s32>(self->mission, value4 + 4);
                    object->field_CE39B8 = at<s32>(self->mission, value4 + 8);
                    auto* object3 = pointer<Object_11>(game::exe::var::strings::empty);
                    do {
                        value_03 = object3->field_0;
                        at<u8>(object, s32(addressOf(object3)) + -32) = u8(value_03);
                        object3 = advance(object3, 1);
                    } while (u8(value_03) != 0);
                    auto* object2 = pointer<Object_10>(game::exe::var::strings::empty);
                    do {
                        value_02 = object2->field_0;
                        object->items_0[s32(addressOf(object2))] = u8(value_02);
                        object2 = advance(object2, 1);
                    } while (u8(value_02) != 0);
                    ++value3;
                    value4 += 288;
                    object = advance(object, 280);
                } while (value3 < self->mission->field_988);
                if (value3 >= 8) break;
            }
            auto* object4 = as<Object_4>(advance(self, value3 * 280 + 4112));
            s32 value5 = 8 - value3;
            for (;;) {
                object4->field_0 = 0;
                object4 = advance(object4, 280);
                const s32 value6 = value5 - 1;
                if (value5 == 1) break;
                value5 = value6;
            }
        } while (false);
        if (self->sessionMode != 0) exe::Game_SetGameMode(self, self->gameMode, 0);
    }
}

// 4C6B00
void Game_SelectNextSceneRecord(Game* self) {
    const s32 value = (self->field_60C + 1) % self->field_5F0.field_0;
    self->field_60C = value;
    exe::Game_SelectSceneRecord(self, value);
}

// 4C6BA0
s32 Game_SpawnEntityByName(Game* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    const s32 entityByName = exe::SceneDatabase_CreateEntityByName(g_E18680, extra, arg1, arg2, arg3);
    if (self->sessionMode != 0) exe::Game_AssignPartyPlayerSlots(self, 0);
    return entityByName;
}

// 4C7150
void World_SetBorderZoneSide(World* self, s32 arg1, s32 arg2, s32 arg3) {
    auto* object = as<Object_14>(advance(self, s32((u32(arg1) * 3u + 7245u) * 4u)));
    auto* child_0 = object->field_4->field_0.get();
    s32 value = 0;
    for (;;) {
        auto* child_4 = object->field_4.get();
        ::game::checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return;
        if (value == arg2) {
            ::game::checked::checkIterator(child_0 != object->field_4.get());
            child_0->field_8->field_4 = arg3;
        }
        ::game::checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
        ++value;
    }
}

// 4C80A0
s32 function_4C80A0(Object_17* self) {
    const u32 value_C = self->field_C;
    ::game::checked::checkIteratorRange(value_C, value_C + at<u32>(self, 16));
    u32 value = value_C >> 2;
    const s32 value2 = value_C & 3;
    ::game::checked::checkIterator(value_C < at<u32>(self, 12) + at<u32>(self, 16));
    const u32 value_8 = self->field_8;
    if (value_8 <= value) value -= value_8;
    const s32 value3 = *advance(self->field_4.get(), s32(value * 4u)) + value2 * 4;
    return value3;
}

// 4C8260
// to polish: 6 places without a name
void NativeString_ReleaseStorage(String* self) {
    const s32 value = at<s32>(self, 12);
    if (value != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(self, 8) * 2 + 2);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value, sizedStoragePool, 1);
    }
}

// 4C8900
void Game_ClearSceneRecords(Game* self) {
    exe::SceneRecordList_DestroyAll(&self->field_5F0);
    self->mission.address = 0;
    auto* string = &self->field_600;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
}

// 4C9800
SceneRecordPlayerSlot* SceneRecordPlayerSlot_Construct(SceneRecordPlayerSlot* self) {
    exe::function_BF7CD1(&self->field_8, 56, 5, kFunction_SceneRecordSlotUnit_Construct, kFunction_NamedRecord_Destruct);
    return self;
}

// 4C9820
void SceneRecordPlayerSlot_Destroy(SceneRecordPlayerSlot* self) {
    exe::destroyArray(&self->field_8, 56, 5, kFunction_NamedRecord_Destruct);
}

// 4CB030
World* World_Construct(World* self) {
    self->table = kTable_World;
    self->size = 0;
    self->last = 0;
    self->first = 0;
    exe::function_BF7CD1(&self->headers, 12, 97, kFunction_ParentList_InitializeRawHeaderStorage, kFunction_ParentList_DestroyRawHeaderCallback);
    auto& state = ::world::start(self);
    auto* object = &self->field_4B0;
    object->field_4 = exe::World_CreateMatrixVectorSentinel();
    object->field_8 = 0;
    state.active = 1;
    return self;
}

// 4CB220
void GameReferenceSlots_ResizeActualStorage(GameReferenceSlots* self, s32 arg1) {
    if (arg1 > self->field_8) exe::GameReferenceSlots_ReserveActualStorage(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = arg1;
}

// 4CCB00
s32 function_4CCB00(s32 value) {
    exe::function_BF7CD1(value, 20, 3, kFunction_Record14_Clear, kFunction_SoundRetainedSourceRecord_Destruct);
    exe::function_BF7CD1(value + 60, 24, 18, kFunction_StreamedDialogRecord_Construct, kFunction_StreamedDialogRecord_Destroy);
    return value;
}

// ---- functions whose arguments come in registers
void enter_4C6BA0(Cpu& c) { enterPrivate(c, 3, [&] { return Game_SpawnEntityByName(incoming<Game*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Game_SelectSceneRecord), "auto_scene", "Game_SelectSceneRecord", GAME_MEMBER(Game_SelectSceneRecord)},
    {EXE_ROW(fn::scene::Game_SelectNextSceneRecord), "auto_scene", "Game_SelectNextSceneRecord", GAME_MEMBER(Game_SelectNextSceneRecord)},
    {s32(game::exe::fn::game::spawnEntityByName), "auto_scene", "Game_SpawnEntityByName", enter_4C6BA0},
    {EXE_ROW(fn::scene::World_SetBorderZoneSide), "auto_scene", "World_SetBorderZoneSide", GAME_MEMBER(World_SetBorderZoneSide)},
    {EXE_ROW(fn::scene::fn_4C80A0), "auto_scene", "function_4C80A0", GAME_MEMBER(function_4C80A0)},
    {EXE_ROW(fn::scene::NativeString_ReleaseStorage), "auto_scene", "NativeString_ReleaseStorage", GAME_MEMBER(NativeString_ReleaseStorage)},
    {EXE_ROW(fn::other::BSP_Game_ClearSceneRecords), "auto_scene", "Game_ClearSceneRecords", GAME_MEMBER(Game_ClearSceneRecords)},
    {EXE_ROW(fn::other::BSP_SceneRecordPlayerSlot_Construct), "auto_scene", "SceneRecordPlayerSlot_Construct", GAME_MEMBER(SceneRecordPlayerSlot_Construct)},
    {EXE_ROW(fn::other::BSP_SceneRecordPlayerSlot_Destroy), "auto_scene", "SceneRecordPlayerSlot_Destroy", GAME_MEMBER(SceneRecordPlayerSlot_Destroy)},
    {EXE_ROW(fn::scene::World_Construct), "auto_scene", "World_Construct", GAME_MEMBER(World_Construct)},
    {EXE_ROW(fn::other::BSP_GameReferenceSlots_ResizeActualStorage), "auto_scene", "GameReferenceSlots_ResizeActualStorage", GAME_MEMBER(GameReferenceSlots_ResizeActualStorage)},
    {EXE_ROW(fn::scene::fn_4CCB00), "auto_scene", "function_4CCB00", GAME_MEMBER(function_4CCB00)},
};
extern "C" const x32::Fn k3a_004C6890 = GAME_MEMBER(Game_SelectSceneRecord); extern "C" void k3_004C6890(x32::Cpu& c) { k3a_004C6890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C80A0 = GAME_MEMBER(function_4C80A0); extern "C" void k3_004C80A0(x32::Cpu& c) { k3a_004C80A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C8900 = GAME_MEMBER(Game_ClearSceneRecords); extern "C" void k3_004C8900(x32::Cpu& c) { k3a_004C8900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CB220 = GAME_MEMBER(GameReferenceSlots_ResizeActualStorage); extern "C" void k3_004CB220(x32::Cpu& c) { k3a_004CB220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CCB00 = GAME_MEMBER(function_4CCB00); extern "C" void k3_004CCB00(x32::Cpu& c) { k3a_004CCB00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004C6BA0 = &::game::xscene4c6890e::enter_4C6BA0; extern "C" void k3_004C6BA0(x32::Cpu& c) { k3a_004C6BA0(c); }   // K3 direct target (batch 6: adapter of this module)
