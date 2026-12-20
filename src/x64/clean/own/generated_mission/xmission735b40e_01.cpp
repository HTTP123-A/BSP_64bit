// xmission735b40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission735b40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission735b40e {
namespace {
// 735B40
s32 Game_GetMember1A0C() {
    return g_E188A8 + 6668;
}

// 73CE20
// to polish: 8 places without a name, block left with break, long
void Application_ParseCommandLine(Application* self) {
    const s32 global_E1AE78 = g_E1AE78;
    Object_2 local{};
    local.application_8.address = addressOf(self);
    struct { Object_3 part; u8 rest[8]; } local2_{};
    Object_3& local2 = local2_.part;
    local2.field_4C = 15u;
    local2.field_48 = 0;
    local2.field_38 = 0;
    exe::CharacterString_AssignCounted(&local2.field_34, global_E1AE78, s32(std::strlen(as<char>(pointer<void>(global_E1AE78)))));
    exe::split_command_line(&local2, &local2.field_34, kText_x);
    if (local2.field_4C >= 16u) exe::free(at<s32>(&local2, 56));
    auto* legacySboString_4 = local2.legacySboString_4.get();
    local2.field_4C = 15u;
    local2.field_48 = 0;
    local2.field_38 = 0;
    checked::checkIteratorRange(addressOf(legacySboString_4), local2.legacySboString_8.address);
    local.field_0.address = addressOf(&local2);
    bool matchesToken{};
    u32 compare{};
    Object_8* object{};
    Object_5* object2{};
    s32 value{};
    Object_6* object3{};
    bool matchesToken2{};
    Object_5* object4{};
    s32 value_0{};
    bool matchesToken3{};
    Object_5* object5{};
    u32 compare2{};
    bool matchesToken4{};
    Object_5* object6{};
    s32 value2{};
    Object_9* result{};
    u32 value3{};
    for (;;) {
        auto* legacySboString_8 = local2.legacySboString_8.get();
        local.legacySboString_4.address = addressOf(legacySboString_4);
        checked::checkIteratorRange(local2.legacySboString_4.address, addressOf(legacySboString_8));
        checked::checkIteratorOwner(local.field_0.address, addressOf(&local2));
        if (legacySboString_4 == legacySboString_8) break;
        checked::checkIterator(local.field_0.address != 0);
        checked::checkIterator(addressOf(legacySboString_4) < at<u32>(local.field_0.address, 8));
        const u32 value_14 = legacySboString_4->field_14;
        const u32 value4 = value_14 < 10u ? value_14 : 10u;
        const u32 value_18 = legacySboString_4->field_18;
        auto* object7 = value_18 < 16u ? &legacySboString_4->field_4 : pointer<Object_5>(at<s32>(&legacySboString_4->field_4, 0));
        do {
            compare = exe::STL_UnsignedByteSequence_Compare(object7, kText_cachedload, value4);
            if (compare == 0u && value_14 >= 10u && ((compare & 0xFFFFFF00u) | (value_14 != 10u)) == 0u) {
                g_E1AE76 = 1;
            }
            else {
                value3 = value_14 < 5u ? value_14 : 5u;
                object5 = value_18 < 16u ? &legacySboString_4->field_4 : pointer<Object_5>(at<s32>(&legacySboString_4->field_4, 0));
                compare2 = exe::STL_UnsignedByteSequence_Compare(object5, kText_nozip, value3);
                if (compare2 == 0u && value_14 >= 5u) {
                    value2 = (compare2 & 0xFFFFFF00u) | (value_14 != 5u);
                    if (value2 == 0) {
                        g_E0A538 = u8(value2);
                        break;
                    }
                }
                if (exe::STL_LegacySboString_CompareSubstring(legacySboString_4, 0, value_14, kText_fixfps, 6) == 0) {
                    g_E1AE81 = 1;
                }
                else if (exe::STL_LegacySboString_CompareSubstring(legacySboString_4, 0, legacySboString_4->field_14, kText__1frame, 6) == 0) {
                    g_E1AE75 = 1;
                }
                else if (exe::STL_LegacySboString_CompareSubstring(legacySboString_4, 0, legacySboString_4->field_14, kText_filelog, 7) == 0) {
                    g_E1AE77 = 1;
                }
                else if (!exe::CommandLine_MatchesToken(legacySboString_4, kText_freecam)) {
                    matchesToken3 = exe::CommandLine_MatchesToken(exe::STL_LegacySboString_ConstructSubstring(legacySboString_4, &local2.field_10, 0, 3), kText_ip);
                    exe::LegacySboString_Destroy(&local2.field_10);
                    if (!matchesToken3) {
                        matchesToken = exe::CommandLine_MatchesToken(exe::STL_LegacySboString_ConstructSubstring(legacySboString_4, &local2.field_10, 0, 10), kText_localport);
                        exe::LegacySboString_Destroy(&local2.field_10);
                        if (!matchesToken) {
                            matchesToken2 = exe::CommandLine_MatchesToken(exe::STL_LegacySboString_ConstructSubstring(legacySboString_4, &local2.field_10, 0, 12), kText_connectport);
                            exe::LegacySboString_Destroy(&local2.field_10);
                            if (!matchesToken2) {
                                matchesToken4 = exe::CommandLine_MatchesToken(exe::STL_LegacySboString_ConstructSubstring(legacySboString_4, &local2.field_10, 0, 6), kText_debug);
                                exe::LegacySboString_Destroy(&local2.field_10);
                                if (!matchesToken4) {
                                    if (!exe::CommandLine_MatchesToken(legacySboString_4, kText_auto)) {
                                        if (!exe::CommandLine_MatchesToken(legacySboString_4, kText_memlimit)) {
                                            if (exe::CommandLine_MatchesToken(legacySboString_4, kText_nomemlimit)) local.application_8->field_1A = 0;
                                        }
                                        else {
                                            local.application_8->field_1A = 1;
                                        }
                                    }
                                    else {
                                        exe::function_4BCE50(&local);
                                        if (!exe::function_4B5970(&local, exe::function_4C44D0(&local2, &local2.field_74))) {
                                            exe::LegacySboString_CopyConstruct(&local2.field_10, exe::function_4BCDF0(&local));
                                            if (!exe::CommandLine_MatchesToken(&local2.field_10, kText_mpak)) {
                                                if (exe::CommandLine_MatchesToken(&local2.field_10, kText_test)) {
                                                    exe::function_4BCE50(&local);
                                                    if (!exe::function_4B5970(&local, exe::function_4C44D0(&local2, &local2.field_7C))) {
                                                        result = exe::function_4BCE20(&local);
                                                        object = result->field_18 < 16u ? &result->field_4 : result->field_4.field_0.get();
                                                        exe::NativeString_Assign(&local2.field_10.field_1C, object);
                                                        exe::AutoTest_ParseTestName(exe::ProfileHintsOwner_GetSingleton(0), &local2.field_10.field_1C);
                                                        exe::NativeString_DestroyStorage(&local2.field_10.field_1C);
                                                    }
                                                }
                                            }
                                            else {
                                                exe::function_4BCE50(&local);
                                                g_E1AE77 = 1;
                                                if (!exe::function_4B5970(&local, exe::function_4C44D0(&local2, &local2.field_50.field_1C))) {
                                                    exe::LegacySboString_CopyConstruct(&local2.field_50, exe::function_4BCDF0(&local));
                                                    if (!exe::CommandLine_MatchesToken(&local2.field_50, kText_classes)) {
                                                        if (exe::CommandLine_MatchesToken(&local2.field_50, kText_scenes)) {
                                                            exe::AutoTest_SelectMpakScenes(exe::ProfileHintsOwner_GetSingleton(0));
                                                        }
                                                        exe::LegacySboString_Destroy(&local2.field_50);
                                                    }
                                                    else {
                                                        exe::AutoTest_SelectMpakClasses(exe::ProfileHintsOwner_GetSingleton(0));
                                                        exe::LegacySboString_Destroy(&local2.field_50);
                                                    }
                                                }
                                            }
                                            exe::LegacySboString_Destroy(&local2.field_10);
                                        }
                                        legacySboString_4 = local.legacySboString_4.get();
                                    }
                                }
                            }
                            else {
                                object4 = legacySboString_4->field_18 < 16u ? &legacySboString_4->field_4 : pointer<Object_5>(at<s32>(&legacySboString_4->field_4, 0));
                                g_F1AF34 = exe::function_BF8417(advance(&object4->field_A, 2));
                            }
                        }
                        else {
                            object6 = legacySboString_4->field_18 < 16u ? &legacySboString_4->field_4 : pointer<Object_5>(at<s32>(&legacySboString_4->field_4, 0));
                            g_F1AF30 = exe::function_BF8417(&object6->field_A);
                        }
                    }
                    else {
                        object2 = legacySboString_4->field_18 < 16u ? &legacySboString_4->field_4 : pointer<Object_5>(at<s32>(&legacySboString_4->field_4, 0));
                        object3 = as<Object_6>(object2->items_3);
                        value = s32(game::exe::var::data::data_F1AF38) - s32(addressOf(object3));
                        do {
                            value_0 = object3->items_0[0];
                            at<u8>(object3, value) = u8(value_0);
                            object3 = advance(object3, 1);
                        } while (u8(value_0) != 0);
                    }
                }
                else {
                    g_E1AE80 = 1;
                }
            }
        } while (false);
        checked::checkIterator(local.field_0.address != 0);
        checked::checkIterator(addressOf(legacySboString_4) < at<u32>(local.field_0.address, 8));
        legacySboString_4 = advance(legacySboString_4, 28);
    }
    auto* legacySboString_42 = local2.legacySboString_4.get();
    if (legacySboString_42) {
        exe::STL_StringRange_Destroy_1C(legacySboString_42, local2.legacySboString_8, &local2, local.application_8);
        exe::free(local2.legacySboString_4);
    }
}

// 7510B0
MetricsStaticPool* MetricsStaticPool_ScalarDelete(MetricsStaticPool* self, u32 arg1) {
    self->field_0 = kTable_MetricsStaticPool;
    exe::function_A54040(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7512B0
ZMemoryPooledObject_iostdnet* function_7512B0(ZMemoryPooledObject_iostdnet* self, u32 arg1) {
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
    if (arg1 & 1) exe::function_A51E70(self);
    return self;
}

// 764D00
s32 CommandMessage_IsKind(s32 category) {
    if (category != 88 && category != 73 && category != 70) return 0;
    return 1;
}

// 76A760
void GameEmbedded_DisableOwners(GameEmbedded* self) {
    g_E0AF14 = 0;
    auto* gamePeer_188 = self->gamePeer_188.get();
    if (gamePeer_188) gamePeer_188->field_94 = 0;
    auto* gamePeer_18C = self->gamePeer_18C.get();
    if (gamePeer_18C) gamePeer_18C->field_94 = 0;
}

// 76DB20
void GameEmbedded_ClearEntries(GameEmbedded* self) {
    auto* gamePeer_188 = self->gamePeer_188.get();
    auto* gamePeer = gamePeer_188 ? gamePeer_188 : self->gamePeer_18C.get();
    if (gamePeer) {
        if (!gamePeer_188) gamePeer_188 = self->gamePeer_18C.get();
        exe::GamePeer_FlushMatchingRecords(gamePeer_188);
    }
    for (auto* child_24C = self->field_24C.get(); child_24C != self->field_24C.get() + self->field_250; ++child_24C) {
        auto* child_24C2 = (*child_24C).get();
        if (child_24C2) callVirtual(child_24C2, 0, {1});
    }
    self->field_250 = 0;
}

// 76EDE0
GameEmbeddedState* GameEmbeddedState_Construct(GameEmbeddedState* self) {
    self->field_0 = kTable_GameEmbeddedState;
    exe::GamePeerRows_Construct(&self->field_8);
    exe::GamePeerPairs_Construct(&self->field_190);
    self->field_238 = 15;
    self->field_234 = 0;
    self->field_224 = 0;
    self->field_24C.address = 0;
    self->field_250 = 0u;
    self->field_254 = 0u;
    self->field_25C = 0;
    self->field_260 = 0;
    self->field_264 = 0;
    self->field_278 = -1.0f;
    self->field_294 = -1.0f;
    self->field_F4 = 0;
    self->field_F8 = 0;
    self->field_188 = 0;
    self->field_18C = 0;
    self->field_23C = -1;
    self->field_290 = 0;
    self->field_274 = 0;
    self->field_244 = 0;
    self->field_248 = 2;
    self->field_100 = 0;
    self->field_125 = 255;
    self->field_168 = 0;
    self->field_16A = 1;
    self->field_127 = 8;
    self->field_129 = 0;
    self->field_12D = 1;
    self->field_12C = 20;
    self->field_128 = 0;
    self->field_12A = 0;
    self->field_12B = 0;
    self->field_170 = 0;
    self->field_174 = 0;
    self->field_240 = -0.0f - 0.05f;
    self->field_27C = 0;
    self->field_284 = 0;
    self->field_280 = 0;
    self->field_28C = 0;
    self->field_288 = 0;
    self->field_258 = 0;
    self->field_298 = exe::CriticalSection_Create();
    if (self->field_254 < 512u) {
        self->field_254 = 512u;
        auto* new_ = exe::operator_new((highProductUnsigned(512u, 4u) != 0u ? -1 : 0) | 0x800u);
        if (self->field_24C) {
            for (u32 i = 0u; i < self->field_250; ++i) new_[i] = self->field_24C.get()[i];
            exe::free_BF6989(self->field_24C);
        }
        self->field_24C.address = addressOf(new_);
    }
    self->field_27D = 0;
    self->field_29C = 0;
    self->field_4 = 0;
    return self;
}

// 76F000
void GameEmbedded_DestroyActualStorage(GameEmbedded* self) {
    self->field_0 = kTable_GameEmbeddedState;
    exe::GameEmbedded_ClearEntries(self);
    auto* gamePeer_18C = self->gamePeer_18C.get();
    if (gamePeer_18C) {
        callVirtual(gamePeer_18C, 0, {1});
        self->gamePeer_18C.address = 0;
    }
    auto* gamePeer_188 = self->gamePeer_188.get();
    if (gamePeer_188) {
        callVirtual(gamePeer_188, 0, {1});
        self->gamePeer_188.address = 0;
    }
    exe::CriticalSection_DestroyOwned(&self->field_298);
    const s32 value_25C = self->field_25C;
    if (value_25C != 0) {
        exe::free_BF6989(value_25C);
        self->field_25C = 0;
    }
    auto* child_24C = self->field_24C.get();
    if (child_24C) {
        exe::free_BF6989(child_24C);
        self->field_24C.address = 0;
    }
    if (self->field_238 >= 16u) exe::free(self->field_224);
    self->field_234 = 0;
    self->field_238 = 15u;
    part<u8>(self->field_224, 0) = 0;
}

// 779A00
s32 OrdnanceKind_ToCategory(OrdnanceKind* self) {
    const s32 value = self->field_8 - 2;
    switch (value) {
    case 0: case 1: {
        return 2;
    }
    case 3: case 4: case 5: {
        return 4;
    }
    case 7: {
        return 6;
    }
    case 8: {
        return 5;
    }
    case 9: {
        return 7;
    }
    case 14: {
        return 3;
    }
    default: {
        return 0;
    }
    }
}

// 77A020
void CommandRegistry_FindByIdByte(CommandRegistry* self) {
    auto* object_22 = g_E19A70.get();
    Object_23* child_8{};
    if (object_22) {
        const s32 value_20 = self->field_20;
        do {
            child_8 = object_22->field_8.get();
            if (value_20 == child_8->field_4) {
                callVirtual(child_8, 1);
                return;
            }
            object_22 = object_22->field_4.get();
        } while (object_22);
    }
    child_8 = nullptr;
    callVirtual(child_8, 1);
}

// 7EF8B0
CommandRecord* CommandRecord_InitWithTarget(CommandRecord* self, s32 commandClass, Object_25* target) {
    self->field_0 = commandClass;
    self->field_4 = target->field_0;
    self->field_6 = target->field_2;
    self->field_8 = target->field_4;
    self->field_C = target->field_8;
    self->field_10 = target->field_C;
    self->field_14 = target->field_10;
    self->field_18 = target->field_14;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::Game_GetMember1A0C), "auto_mission", "Game_GetMember1A0C", GAME_STDCALL(Game_GetMember1A0C)},
    {EXE_ROW(fn::app::BSP_Application_ParseCommandLine), "auto_mission", "Application_ParseCommandLine", GAME_MEMBER(Application_ParseCommandLine)},
    {EXE_ROW(fn::mission::MetricsStaticPool_ScalarDelete), "auto_mission", "MetricsStaticPool_ScalarDelete", GAME_MEMBER(MetricsStaticPool_ScalarDelete)},
    {EXE_ROW(fn::mission::function_7512B0), "auto_mission", "function_7512B0", GAME_MEMBER(function_7512B0)},
    {EXE_ROW(fn::mission::CommandMessage_IsKind), "auto_mission", "CommandMessage_IsKind", GAME_STDCALL(CommandMessage_IsKind)},
    {EXE_ROW(fn::mission::GameEmbedded_DisableOwners), "auto_mission", "GameEmbedded_DisableOwners", GAME_MEMBER(GameEmbedded_DisableOwners)},
    {EXE_ROW(fn::other::BSP_GameEmbedded_ClearEntries), "auto_mission", "GameEmbedded_ClearEntries", GAME_MEMBER(GameEmbedded_ClearEntries)},
    {EXE_ROW(fn::mission::GameEmbeddedState_Construct), "auto_mission", "GameEmbeddedState_Construct", GAME_MEMBER(GameEmbeddedState_Construct)},
    {EXE_ROW(fn::mission::GameEmbedded_DestroyActualStorage), "auto_mission", "GameEmbedded_DestroyActualStorage", GAME_MEMBER(GameEmbedded_DestroyActualStorage)},
    {EXE_ROW(fn::mission::weaponSlot), "auto_mission", "OrdnanceKind_ToCategory", GAME_MEMBER(OrdnanceKind_ToCategory)},
    {EXE_ROW(fn::other::BSP_CommandRegistry_FindByIdByte), "auto_mission", "CommandRegistry_FindByIdByte", GAME_MEMBER(CommandRegistry_FindByIdByte)},
    {EXE_ROW(fn::planes::makeOrder), "auto_mission", "CommandRecord_InitWithTarget", GAME_MEMBER(CommandRecord_InitWithTarget)},
};
extern "C" const x32::Fn k3a_0076DB20 = GAME_MEMBER(GameEmbedded_ClearEntries); extern "C" void k3_0076DB20(x32::Cpu& c) { k3a_0076DB20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077A020 = GAME_MEMBER(CommandRegistry_FindByIdByte); extern "C" void k3_0077A020(x32::Cpu& c) { k3a_0077A020(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
