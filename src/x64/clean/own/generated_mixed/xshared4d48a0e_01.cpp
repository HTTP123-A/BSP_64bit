// xshared4d48a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared4d48a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared4d48a0e {
namespace {
// 4D48A0
PooledStringList* PooledStringList_CopyConstruct(PooledStringList* self, Object_2* source) {
    auto* allocateSentinel = exe::PooledStringList_AllocateSentinel();
    self->field_4.address = addressOf(allocateSentinel);
    self->field_8 = 0;
    auto* child_4 = source->field_4.get();
    exe::RenderAliasList_InsertRange(self, self, *allocateSentinel, source, *child_4, source, child_4, source);
    return self;
}

// 4D4AB0
void GameRecord_00ce78fc_Destruct(GameRecord* self) {
    const s32 value_78 = self->field_78;
    if (value_78 != 0) exe::free(value_78);
    self->field_78 = 0;
    self->field_7C = 0;
    self->field_80 = 0;
    const s32 value_68 = self->field_68;
    if (value_68 != 0) exe::free(value_68);
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    const s32 value_58 = self->field_58;
    if (value_58 != 0) exe::free(value_58);
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    const s32 value_48 = self->field_48;
    if (value_48 != 0) exe::free(value_48);
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    const s32 value_38 = self->field_38;
    if (value_38 != 0) exe::free(value_38);
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    const s32 value_4 = self->field_24.field_4;
    if (value_4 != 0) exe::free(value_4);
    self->field_24.field_4 = 0;
    self->field_24.field_8 = 0;
    self->field_24.field_C = 0;
    const s32 value_42 = self->field_14.field_4;
    if (value_42 != 0) exe::free(value_42);
    self->field_14.field_4 = 0;
    self->field_14.field_8 = 0;
    self->field_14.field_C = 0;
    const s32 value_43 = self->field_4.field_4;
    if (value_43 != 0) exe::free(value_43);
    self->field_4.field_4 = 0;
    self->field_4.field_8 = 0;
    self->field_4.field_C = 0;
    g_F8A71C = 0;
    self->field_0 = kText_A;
}

// 4D6900
void* function_4D6900(Object_7* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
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
        } while (child_42->field_15 == 0);
    }
    struct { Object_8 part; u8 rest[4]; } local_{};
    Object_8& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0.0f;
        auto* result = exe::function_4D3CD0(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 4D6BA0
ParticipantRecord* ParticipantRecord_Construct(ParticipantRecord* self) {
    self->field_0 = kTable_GameParticipant;
    self->field_10 = 65533;
    self->field_1A = 0;
    self->field_2C = 3;
    self->field_14 = 2;
    self->field_28 = 2;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_4C = 0;
    self->field_48 = 1;
    self->field_38 = kTable_ObserverHandleDerived;
    auto* object = &self->field_98;
    self->field_50 = 0;
    self->field_88 = 0;
    self->field_89 = 1;
    self->field_8C = -1e+10f;
    self->field_90 = 0;
    self->field_94 = 3;
    object->field_8 = 0;
    Object_13 local{};
    local.field_0 = 0;
    local.field_4 = 0;
    object->field_4 = exe::STL_ParticipantPairList_AllocateSentinel();
    exe::STL_ParticipantPairList_InsertCopiesAtBegin(object, 0, &local);
    self->field_A4 = 0;
    self->field_A8 = -60;
    self->field_C8 = 0;
    exe::function_BF7CD1(&self->field_EC, 8, 3, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    self->field_110 = -1;
    self->field_E0 = 0;
    self->field_E4 = 0;
    self->field_E8 = 0;
    self->field_104 = 0;
    self->field_108 = 0;
    self->field_10C = 0;
    self->field_78 = 0;
    return self;
}

// 4D9D60
void GameRecord_00ce7aac_Destruct(GameRecord* self) {
    const s32 value_4 = self->field_24.field_4;
    auto* object = &self->field_24;
    if (value_4 != 0) {
        exe::TMPL_RefPtrRange_Release(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_42 = self->field_14.field_4;
    auto* object2 = &self->field_14;
    if (value_42 != 0) {
        exe::TMPL_RefPtrRange_Release_4CE5C0(value_42, object2->field_8, object2, self);
        exe::free(object2->field_4);
    }
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    const s32 value_43 = self->field_4.field_4;
    auto* object3 = &self->field_4;
    if (value_43 != 0) {
        exe::TMPL_RefPtrRange_Release_4CE580(value_43, object3->field_8, object3, self);
        exe::free(object3->field_4);
    }
    object3->field_4 = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    g_F8998C = 0;
    self->field_0 = kText_A;
}

// 4DB240
void PromptResult_SetPresence(PromptResult* self) {
    if (self == pointer<PromptResult>(0x1)) exe::Game_SetUserPresenceContextForMode(g_E188A8);
}

// 4DB260
void PromptResult_CloseHostedGame(PromptResult* self) {
    if (self == pointer<PromptResult>(0x1)) {
        auto* game2 = g_E188A8.get();
        if (game2->sessionMode == 1) {
            exe::Session_BroadcastGameClosed(&game2->session, 0);
            game2 = g_E188A8.get();
        }
        exe::Game_SetUserPresenceContextForMode(game2);
    }
}

// 4E5960
s32 function_4E5960() {
    return kText_CameraPath;
}

// 4E59C0
s32 function_4E59C0() {
    return kText_NavPoint;
}

// 4E5A20
s32 function_4E5A20() {
    return kText_MovieCamPos;
}

// 4E5A80
s32 function_4E5A80() {
    return kText_MovieCamLookat;
}

// 4E63F0
s32 function_4E63F0() {
    return 19;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_PooledStringList_CopyConstruct), "auto_mixed", "PooledStringList_CopyConstruct", GAME_MEMBER(PooledStringList_CopyConstruct)},
    {EXE_ROW(fn::mixed::GameRecord_00ce78fc_Destruct), "auto_mixed", "GameRecord_00ce78fc_Destruct", GAME_MEMBER(GameRecord_00ce78fc_Destruct)},
    {EXE_ROW(fn::shared::fn_4D6900), "auto_mixed", "function_4D6900", GAME_MEMBER(function_4D6900)},
    {EXE_ROW(fn::mixed::ParticipantRecord_Construct), "auto_mixed", "ParticipantRecord_Construct", GAME_MEMBER(ParticipantRecord_Construct)},
    {EXE_ROW(fn::mixed::GameRecord_00ce7aac_Destruct), "auto_mixed", "GameRecord_00ce7aac_Destruct", GAME_MEMBER(GameRecord_00ce7aac_Destruct)},
    {EXE_ROW(fn::other::BSP_PromptResult_SetPresence), "auto_mixed", "PromptResult_SetPresence", GAME_MEMBER(PromptResult_SetPresence)},
    {EXE_ROW(fn::other::BSP_PromptResult_CloseHostedGame), "auto_mixed", "PromptResult_CloseHostedGame", GAME_MEMBER(PromptResult_CloseHostedGame)},
    {EXE_ROW(fn::mixed::function_4E5960), "auto_mixed", "function_4E5960", GAME_STDCALL(function_4E5960)},
    {EXE_ROW(fn::mixed::function_4E59C0), "auto_mixed", "function_4E59C0", GAME_STDCALL(function_4E59C0)},
    {EXE_ROW(fn::mixed::function_4E5A20), "auto_mixed", "function_4E5A20", GAME_STDCALL(function_4E5A20)},
    {EXE_ROW(fn::mixed::function_4E5A80), "auto_mixed", "function_4E5A80", GAME_STDCALL(function_4E5A80)},
    {EXE_ROW(fn::mixed::function_4E63F0), "auto_mixed", "function_4E63F0", GAME_STDCALL(function_4E63F0)},
};
extern "C" const x32::Fn k3a_004D48A0 = GAME_MEMBER(PooledStringList_CopyConstruct); extern "C" void k3_004D48A0(x32::Cpu& c) { k3a_004D48A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D6900 = GAME_MEMBER(function_4D6900); extern "C" void k3_004D6900(x32::Cpu& c) { k3a_004D6900(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
