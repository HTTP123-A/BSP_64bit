// xscene9041a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene9041a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene9041a0e {
namespace {
// 9041A0
// to be polished: plain form, because: plain form asked for
void enter_9041A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    word8 = edi;
    esi = ecx;
    edi = 0;
    if (memory<u32>(esi + 8) == edi) goto at904201;
    goto at9041B0;
at9041B0:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + 0x34);
    if (eax != edi) goto at9041C8;
    if (memory<u32>(ecx + 0x38) != edi) goto at9041C4;
    if (s32(memory<u32>(esi + 8)) > 1) goto at9041F4;
at9041C4:
    if (eax == edi) goto at9041D0;
at9041C8:
    edx = memory<u32>(ecx + 0x38);
    memory<u32>(eax + 0x38) = edx;
    goto at9041D5;
at9041D0:
    eax = memory<u32>(ecx + 0x38);
    memory<u32>(esi) = eax;
at9041D5:
    eax = memory<u32>(ecx + 0x38);
    if (eax == edi) goto at9041E4;
    edx = memory<u32>(ecx + 0x34);
    memory<u32>(eax + 0x34) = edx;
    goto at9041EA;
at9041E4:
    eax = memory<u32>(ecx + 0x34);
    memory<u32>(esi + 4) = eax;
at9041EA:
    memory<u32>(ecx + 0x38) = edi;
    memory<u32>(ecx + 0x34) = edi;
    memory<u32>(esi + 8) += 0xFFFFFFFFu;
at9041F4:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    wordC = 1;
    enter(c, entry - 0xC, eax, game::exe::fn::other::BSP_EntityChain_DestroyAll + 0x5C);
    if (memory<u32>(esi + 8) != edi) goto at9041B0;
at904201:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// 904390
s32 World_DestroyAllEntities(World* self) {
    return exe::EntityChain_DestroyAll(self->gravity);
}

// 9064D0
s32 ScoreTable_MapUsagePoints(ScoreTable* self, float seconds) {
    return s32(std::rint(self->field_1468 * seconds));
}

// 920A20
// to polish: 18 places without a name, block left with break
void debrief_bringup(MissionResult* self, s32 arg1) {
    Object_8 local{};
    local.field_0 = arg1;
    if (self->field_14A5 == 0) {
        self->field_14A5 = 1;
        auto* game2 = g_E188A8.get();
        const s32 sessionMode = game2->sessionMode;
        if (sessionMode == 2) {
            MissionScoreRecord* missionScoreRecord = pointer<MissionScoreRecord>(self->field_1424 * 644 + game2->scoring + 4);
            exe::MissionScoreRecord_EvaluateCampaignAwards(missionScoreRecord);
            exe::LuaOptionTables_ApplyDefaultStrings();
        }
        else {
            String string{};
            LuaVariantVector luaVariantVector{};
            struct { MissionLua part; u8 rest[16]; } missionLua_{};
            MissionLua& missionLua = missionLua_.part;
            do {
                const s32 value = part<u8>(local.field_0, 0);
                if (u8(value) != 0 || part<u8>(game2->players, 1561) != u8(value)) {
                    if (sessionMode == 1) {
                        luaVariantVector.data = 0;
                        luaVariantVector.size = 0;
                        luaVariantVector.capacity = 0;
                        const s32 value_28 = game2->players[s32(game2->players[8].address)]->field_28;
                        exe::LuaVariantVector_PushBack(&luaVariantVector, exe::variant_construct_int(&missionLua, value_28));
                        exe::variant_destruct(&missionLua);
                        exe::LuaVariantVector_PushBack(&luaVariantVector, exe::variant_construct_bool(&missionLua, u8(value) != 0));
                        exe::variant_destruct(&missionLua);
                        auto* game3 = g_E188A8.get();
                        s32 value2{};
                        if (part<u8>(game3->players, 1561) != 0 && s8(game3->field_2018) > 0) {
                            value2 = (addressOf(game3) & 0xFFFFFF00u) | 1;
                        }
                        else {
                            value2 = addressOf(game3) & 0xFFFFFF00u;
                        }
                        exe::LuaVariantVector_PushBack(&luaVariantVector, exe::variant_construct_bool(&missionLua, value2));
                        exe::variant_destruct(&missionLua);
                        exe::NativeString_Assign(&string, kText_luaMultiQuit);
                        exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->players[79], 0, &string, &luaVariantVector, 0, -1);
                        string.destroy();
                        exe::LuaVariantVector_Resize(&luaVariantVector, 0);
                        exe::free(luaVariantVector.data);
                        break;
                    }
                    if (u8(value) != 0) break;
                }
                exe::MissionResult_CallNamedScript(self);
            } while (false);
            self->field_14A4 = 0;
            auto* object = as<Object_12>(advance(&self->score, 384));
            s32 value3 = 6348;
            s32 value4 = 0;
            do {
                float x_14A0 = self->field_14A0;
                if (!(x_14A0 > 1.0f)) x_14A0 = g_F876A4;
                at<float>(object, -372) = x_14A0;
                const s32 value5 = at<s32>(pointer<u8>(at<s32>(g_E188A8, value3)), 40);
                object->field_64 = value5 == 0;
                object->field_68 = value5 == 1;
                auto* game4 = g_E188A8.get();
                if (game4->sessionMode == 1 && addressOf(game4->players[8].get()) == u32(value4)) ++object->field_0;
                if (g_E188A8->sessionMode != 0) {
                    if (at<s32>(object, -384) != 0) {
                        ++object->field_4;
                        if (exe::Game_GetEffectiveGameMode(g_E188A8) <= 7) object->field_14 = 1u << s32(exe::Game_GetEffectiveGameMode(g_E188A8) & 0x1Fu);
                    }
                    if (object->field_64 != 0) ++at<s32>(object, -8);
                    if (object->field_68 != 0) ++at<s32>(object, -4);
                }
                value3 += 4;
                ++value4;
                object = advance(object, 644);
            } while (value3 < 6380);
            Object_13* child_4 = pointer<Object_13>(at<s32>(g_E188A8->players[64], 88));
            while (child_4) {
                auto* child_8 = child_4->field_8.get();
                const u32 value_180 = child_8->field_180;
                if (value_180 <= 7u && self->items_14B0[s32(value_180)] == 0 && g_E188A8->players[s32(value_180)]->field_8 != 0) {
                    local.field_0 = callVirtual<s32>(&child_8->field_170, 0);
                    string.length = 0;
                    auto* result = exe::function_625900(exe::function_911890(advance(self, s32(value_180) * 644 + 208), &string), &local);
                    ++*result;
                }
                child_4 = child_4->field_4.get();
            }
            exe::MissionObjectives_RebuildLists();
            exe::LuaOptionTables_ApplyDefaultStrings();
            auto* missionScoreRecord2 = &self->score;
            s32 value6 = 0;
            do {
                exe::MissionScoreRecord_RecomputeCategoryTotals(missionScoreRecord2);
                exe::MissionScoreRecord_EvaluateAchievementCounters(missionScoreRecord2);
                if (addressOf(g_E188A8->players[8].get()) == u32(value6)) exe::MissionScoreRecord_EvaluateCampaignAwards(missionScoreRecord2);
                ++value6;
                missionScoreRecord2 = advance(missionScoreRecord2, 644);
            } while (value6 < 8);
            auto* game5 = g_E188A8.get();
            if (game5->sessionMode == 1) {
                exe::MMultiPlayer_ServerSendSceneScoring(&game5->session);
                g_F8A2FC->field_74 = 0;
            }
        }
    }
}

// 9229F0
bool Entity_KindOrFakedKind(Entity* self, s32 extra) {
    if (self) {
        if (callVirtual<bool>(self, 23 /* IsKindOf */, {extra})) return true;
        if (callVirtual<bool>(self, 23 /* IsKindOf */, {27})) return exe::Target_FakedTypeFamily(self->unitClass->target_178, extra);
    }
    return false;
}

// 922DC0
bool Entity_IsSurfaceTargetThunk(Entity* self) {
    return exe::Entity_IsSurfaceTarget(self, 1);
}

// 922DD0
bool Entity_IsSurfaceTarget_922DD0(Entity* self) {
    return exe::Entity_IsSurfaceTarget(self, 0);
}

// 922E20
ScenePropertyBagRef* ScenePropertyBagRef_Construct(ScenePropertyBagRef* self, ScenePropertyBag* scenePropertyBag) {
    self->field_0 = kTable_BSP;
    self->field_8 = exe::ScenePropertyBag_Clone(scenePropertyBag);
    self->field_4 = 1;
    return self;
}

// 922E90
Object_26* Entity_FindAncestorOfKind(Entity* self, s32 arg1) {
    auto* parent = self->parent.get();
    if (parent) {
        while (!callVirtual<bool>(parent, 23, {arg1})) {
            parent = parent->field_3C.get();
            if (!parent) break;
        }
    }
    return parent;
}

// 922F30
void SceneNode_Enable(SceneNode* self, s32 arg1) {
    if (self->field_5E == 0 && self->field_5C == 0) {
        self->field_5C = 1;
        callVirtual(self, 26, {arg1});
        auto* mask = self->mask.get();
        while (mask) {
            exe::SceneNode_Enable(mask, 1);
            mask = mask->sceneNode_44.get();
        }
    }
}

// 922F80
void SceneNode_Disable(SceneNode* self, s32 arg1) {
    if (self->field_5E == 0 && self->field_5C != 0) {
        self->field_5C = 0;
        callVirtual(self, 27, {arg1});
        auto* mask = self->mask.get();
        while (mask) {
            exe::SceneNode_Disable(mask, 1);
            mask = mask->sceneNode_44.get();
        }
    }
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_EntityChain_DestroyAll), "auto_scene", "EntityChain_DestroyAll", enter_9041A0},
    {EXE_ROW(fn::scene::World_DestroyAllEntities), "auto_scene", "World_DestroyAllEntities", GAME_MEMBER(World_DestroyAllEntities)},
    {EXE_ROW(fn::other::BSP_ScoreTable_MapUsagePoints), "auto_scene", "ScoreTable_MapUsagePoints", GAME_MEMBER(ScoreTable_MapUsagePoints)},
    {EXE_ROW(fn::other::debrief_bringup_00920a20), "auto_scene", "debrief_bringup", GAME_MEMBER(debrief_bringup)},
    {EXE_ROW(fn::entity::kindOrFakedKind), "auto_scene", "Entity_KindOrFakedKind", GAME_REGISTERS(Entity_KindOrFakedKind)},
    {EXE_ROW(fn::entity::isSurfaceTargetThunk), "auto_scene", "Entity_IsSurfaceTargetThunk", GAME_MEMBER(Entity_IsSurfaceTargetThunk)},
    {EXE_ROW(fn::planes::isSurfaceTarget), "auto_scene", "Entity_IsSurfaceTarget_922DD0", GAME_MEMBER(Entity_IsSurfaceTarget_922DD0)},
    {EXE_ROW(fn::bag::keep), "auto_scene", "ScenePropertyBagRef_Construct", GAME_MEMBER(ScenePropertyBagRef_Construct)},
    {EXE_ROW(fn::other::BSP_Entity_FindAncestorOfKind), "auto_scene", "Entity_FindAncestorOfKind", GAME_MEMBER(Entity_FindAncestorOfKind)},
    {EXE_ROW(fn::planes::enableNode), "auto_scene", "SceneNode_Enable", GAME_MEMBER(SceneNode_Enable)},
    {EXE_ROW(fn::planes::disableNode), "auto_scene", "SceneNode_Disable", GAME_MEMBER(SceneNode_Disable)},
};
extern "C" const x32::Fn k3a_00920A20 = GAME_MEMBER(debrief_bringup); extern "C" void k3_00920A20(x32::Cpu& c) { k3a_00920A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009229F0 = GAME_REGISTERS(Entity_KindOrFakedKind); extern "C" void k3_009229F0(x32::Cpu& c) { k3a_009229F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00922DC0 = GAME_MEMBER(Entity_IsSurfaceTargetThunk); extern "C" void k3_00922DC0(x32::Cpu& c) { k3a_00922DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00922E20 = GAME_MEMBER(ScenePropertyBagRef_Construct); extern "C" void k3_00922E20(x32::Cpu& c) { k3a_00922E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00922E90 = GAME_MEMBER(Entity_FindAncestorOfKind); extern "C" void k3_00922E90(x32::Cpu& c) { k3a_00922E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00922F30 = GAME_MEMBER(SceneNode_Enable); extern "C" void k3_00922F30(x32::Cpu& c) { k3a_00922F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00922F80 = GAME_MEMBER(SceneNode_Disable); extern "C" void k3_00922F80(x32::Cpu& c) { k3a_00922F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009064D0 = GAME_MEMBER(ScoreTable_MapUsagePoints); extern "C" void k3_009064D0(x32::Cpu& c) { k3a_009064D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009041A0 = &::game::xscene9041a0e::enter_9041A0; extern "C" void k3_009041A0(x32::Cpu& c) { k3a_009041A0(c); }   // K3 direct target (batch 6: adapter of this module)
