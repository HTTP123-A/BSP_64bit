// xscript626c50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript626c50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript626c50e {
namespace {
// 626C50
// to polish: 6 places without a name, long
void LuaOptionTables_ApplyDefaultStrings() {
    auto* commitRecord = exe::MissionScoring_GetCommitRecord(g_E188A8);
    const s32 value_250 = commitRecord->field_250;
    s32 global_E196D4 = g_E196D4;
    auto* global_E1973C = g_E1973C.get();
    s32 global_E196D0 = g_E196D0;
    Object_1 local{};
    if (commitRecord->field_1E4 == 0) {
        for (u32 i = 0u; global_E196D0 != 0 && i < u32(global_E196D4 - global_E196D0 >> 3); ++i) {
            checked::checkIterator(global_E1973C && i < u32(s32(u32(g_E19740) - addressOf(global_E1973C)) >> 2));
            if (*advance(global_E1973C, s32(i * 4u)) == value_250) {
                s32 global_E1976C = g_E1976C;
                checked::checkIterator(global_E1976C != 0 && i < u32(s32(u32(g_E19770) - u32(global_E1976C)) >> 3));
                String* string = pointer<String>(global_E1976C + s32(i * 8));
                checked::checkIterator(global_E196D0 != 0 && i < u32(s32(u32(global_E196D4) - u32(global_E196D0)) >> 3));
                void* p = &commitRecord->field_228;
                auto* subscript = exe::STL_StringIntMap_Subscript(p, global_E196D0 + s32(i * 8));
                subscript->assign(*string);
                s32 global_E196D02 = g_E196D0;
                checked::checkIterator(global_E196D02 != 0 && i < u32(s32(u32(g_E196D4) - u32(global_E196D02)) >> 3));
                const bool result = exe::function_48F230(exe::function_48F930(game::exe::var::data::data_E196FC, &local, i));
                at<s32>(exe::STL_StringIntMap_Subscript(p, global_E196D02 + s32(i * 8)), 8) = result;
                global_E196D4 = g_E196D4;
                global_E196D0 = g_E196D0;
                global_E1973C = g_E1973C.get();
            }
        }
        s32 global_E196E4 = g_E196E4;
        s32 global_E196E0 = g_E196E0;
        auto* global_E1974C = g_E1974C.get();
        for (u32 j = 0u; global_E196E0 != 0 && j < u32(global_E196E4 - global_E196E0 >> 3); ++j) {
            checked::checkIterator(global_E1974C && j < u32(s32(u32(g_E19750) - addressOf(global_E1974C)) >> 2));
            if (*advance(global_E1974C, s32(j * 4u)) == value_250) {
                s32 global_E1977C = g_E1977C;
                checked::checkIterator(global_E1977C != 0 && j < u32(s32(u32(g_E19780) - u32(global_E1977C)) >> 3));
                String* string2 = pointer<String>(global_E1977C + s32(j * 8));
                checked::checkIterator(global_E196E0 != 0 && j < u32(s32(u32(global_E196E4) - u32(global_E196E0)) >> 3));
                auto* subscript2 = exe::STL_StringIntMap_Subscript(&commitRecord->field_234, global_E196E0 + s32(j * 8));
                subscript2->assign(*string2);
                auto* global_E19718 = g_E19718.get();
                checked::checkIteratorRange(addressOf(global_E19718), global<u32>(game::exe::var::data::data_E1971C));
                local.field_4.address = addressOf(global_E19718);
                local.field_8 = 0u;
                local.field_0 = game::exe::var::data::data_E19710;
                exe::STL_BitIterator_Advance(&local, j);
                auto* child_4 = local.field_4.get();
                if (!local.field_0) {
                    checked::checkIterator(false);
                    checked::checkIterator(false);
                }
                checked::checkIterator(local.field_0 && local.field_4.address);
                const auto* bitOwner = pointer<u8>(local.field_0);
                const u32 firstWord = at<u32>(bitOwner, 8);
                checked::checkIteratorRange(firstWord, at<u32>(bitOwner, 12));
                checked::checkIterator((u32(s32(local.field_4.address - firstWord) >> 2) << 5) + local.field_8 < at<u32>(bitOwner, 0));
                const u32 value_8 = local.field_8;
                const bool yes = (*child_4 & (1u << s32(value_8 & 0x1Fu))) != 0;
                s32 global_E196E02 = g_E196E0;
                checked::checkIterator(global_E196E02 != 0 && j < u32(s32(u32(g_E196E4) - u32(global_E196E02)) >> 3));
                at<s32>(exe::STL_StringIntMap_Subscript(&commitRecord->field_234, global_E196E02 + s32(j * 8)), 8) = yes;
                global_E196E4 = g_E196E4;
                global_E196E0 = g_E196E0;
                global_E1974C = g_E1974C.get();
            }
        }
        s32 global_E196F4 = g_E196F4;
        s32 global_E196F0 = g_E196F0;
        auto* global_E1975C = g_E1975C.get();
        for (u32 k = 0u; global_E196F0 != 0 && k < u32(global_E196F4 - global_E196F0 >> 3); ++k) {
            checked::checkIterator(global_E1975C && k < u32(s32(u32(g_E19760) - addressOf(global_E1975C)) >> 2));
            if (*advance(global_E1975C, s32(k * 4u)) == value_250) {
                s32 global_E1978C = g_E1978C;
                checked::checkIterator(global_E1978C != 0 && k < u32(s32(u32(g_E19790) - u32(global_E1978C)) >> 3));
                String* string3 = pointer<String>(global_E1978C + s32(k * 8));
                checked::checkIterator(global_E196F0 != 0 && k < u32(s32(u32(global_E196F4) - u32(global_E196F0)) >> 3));
                auto* subscript3 = exe::STL_StringIntMap_Subscript(&commitRecord->field_240, global_E196F0 + s32(k * 8));
                subscript3->assign(*string3);
                auto* global_E1972C = g_E1972C.get();
                checked::checkIteratorRange(addressOf(global_E1972C), global<u32>(game::exe::var::data::data_E19730));
                local.field_4.address = addressOf(global_E1972C);
                local.field_8 = 0u;
                local.field_0 = game::exe::var::data::data_E19724;
                exe::STL_BitIterator_Advance(&local, k);
                auto* child_42 = local.field_4.get();
                if (!local.field_0) {
                    checked::checkIterator(false);
                    checked::checkIterator(false);
                }
                checked::checkIterator(local.field_0 && local.field_4.address);
                const auto* bitOwner = pointer<u8>(local.field_0);
                const u32 firstWord = at<u32>(bitOwner, 8);
                checked::checkIteratorRange(firstWord, at<u32>(bitOwner, 12));
                checked::checkIterator((u32(s32(local.field_4.address - firstWord) >> 2) << 5) + local.field_8 < at<u32>(bitOwner, 0));
                const u32 value_82 = local.field_8;
                const bool yes2 = (*child_42 & (1u << s32(value_82 & 0x1Fu))) != 0;
                s32 global_E196F02 = g_E196F0;
                checked::checkIterator(global_E196F02 != 0 && k < u32(s32(u32(g_E196F4) - u32(global_E196F02)) >> 3));
                at<s32>(exe::STL_StringIntMap_Subscript(&commitRecord->field_240, global_E196F02 + s32(k * 8)), 8) = yes2;
                global_E196F4 = g_E196F4;
                global_E196F0 = g_E196F0;
                global_E1975C = g_E1975C.get();
            }
        }
    }
    else {
        for (u32 m = 0u; global_E196D0 != 0 && m < u32(global_E196D4 - global_E196D0 >> 3); ++m) {
            checked::checkIterator(global_E1973C && m < u32(s32(u32(g_E19740) - addressOf(global_E1973C)) >> 2));
            if (*advance(global_E1973C, s32(m * 4u)) == value_250) {
                s32 global_E1976C2 = g_E1976C;
                checked::checkIterator(global_E1976C2 != 0 && m < u32(s32(u32(g_E19770) - u32(global_E1976C2)) >> 3));
                String* string4 = pointer<String>(global_E1976C2 + s32(m * 8));
                checked::checkIterator(global_E196D0 != 0 && m < u32(s32(u32(global_E196D4) - u32(global_E196D0)) >> 3));
                void* p2 = &commitRecord->field_204;
                auto* subscript4 = exe::STL_StringIntMap_Subscript(p2, global_E196D0 + s32(m * 8));
                subscript4->assign(*string4);
                s32 global_E196D03 = g_E196D0;
                checked::checkIterator(global_E196D03 != 0 && m < u32(s32(u32(g_E196D4) - u32(global_E196D03)) >> 3));
                const bool result2 = exe::function_48F230(exe::function_48F930(game::exe::var::data::data_E196FC, &local, m));
                at<s32>(exe::STL_StringIntMap_Subscript(p2, global_E196D03 + s32(m * 8)), 8) = result2;
                global_E196D4 = g_E196D4;
                global_E196D0 = g_E196D0;
                global_E1973C = g_E1973C.get();
            }
        }
        s32 global_E196E42 = g_E196E4;
        s32 global_E196E03 = g_E196E0;
        auto* global_E1974C2 = g_E1974C.get();
        for (u32 n = 0u; global_E196E03 != 0 && n < u32(global_E196E42 - global_E196E03 >> 3); ++n) {
            checked::checkIterator(global_E1974C2 && n < u32(s32(u32(g_E19750) - addressOf(global_E1974C2)) >> 2));
            if (*advance(global_E1974C2, s32(n * 4u)) == value_250) {
                s32 global_E1977C2 = g_E1977C;
                checked::checkIterator(global_E1977C2 != 0 && n < u32(s32(u32(g_E19780) - u32(global_E1977C2)) >> 3));
                String* string5 = pointer<String>(global_E1977C2 + s32(n * 8));
                checked::checkIterator(global_E196E03 != 0 && n < u32(s32(u32(global_E196E42) - u32(global_E196E03)) >> 3));
                auto* subscript5 = exe::STL_StringIntMap_Subscript(&commitRecord->field_210, global_E196E03 + s32(n * 8));
                subscript5->assign(*string5);
                auto* global_E197182 = g_E19718.get();
                checked::checkIteratorRange(addressOf(global_E197182), global<u32>(game::exe::var::data::data_E1971C));
                local.field_4.address = addressOf(global_E197182);
                local.field_8 = 0u;
                local.field_0 = game::exe::var::data::data_E19710;
                exe::STL_BitIterator_Advance(&local, n);
                auto* child_43 = local.field_4.get();
                if (!local.field_0) {
                    checked::checkIterator(false);
                    checked::checkIterator(false);
                }
                checked::checkIterator(local.field_0 && local.field_4.address);
                const auto* bitOwner = pointer<u8>(local.field_0);
                const u32 firstWord = at<u32>(bitOwner, 8);
                checked::checkIteratorRange(firstWord, at<u32>(bitOwner, 12));
                checked::checkIterator((u32(s32(local.field_4.address - firstWord) >> 2) << 5) + local.field_8 < at<u32>(bitOwner, 0));
                const u32 value_83 = local.field_8;
                const bool yes3 = (*child_43 & (1u << s32(value_83 & 0x1Fu))) != 0;
                s32 global_E196E04 = g_E196E0;
                checked::checkIterator(global_E196E04 != 0 && n < u32(s32(u32(g_E196E4) - u32(global_E196E04)) >> 3));
                at<s32>(exe::STL_StringIntMap_Subscript(&commitRecord->field_210, global_E196E04 + s32(n * 8)), 8) = yes3;
                global_E196E42 = g_E196E4;
                global_E196E03 = g_E196E0;
                global_E1974C2 = g_E1974C.get();
            }
        }
        s32 global_E196F42 = g_E196F4;
        s32 global_E196F03 = g_E196F0;
        auto* global_E1975C2 = g_E1975C.get();
        for (u32 index = 0u; global_E196F03 != 0 && index < u32(global_E196F42 - global_E196F03 >> 3); ++index) {
            checked::checkIterator(global_E1975C2 && index < u32(s32(u32(g_E19760) - addressOf(global_E1975C2)) >> 2));
            if (*advance(global_E1975C2, s32(index * 4u)) == value_250) {
                s32 global_E1978C2 = g_E1978C;
                checked::checkIterator(global_E1978C2 != 0 && index < u32(s32(u32(g_E19790) - u32(global_E1978C2)) >> 3));
                String* string6 = pointer<String>(global_E1978C2 + s32(index * 8));
                checked::checkIterator(global_E196F03 != 0 && index < u32(s32(u32(global_E196F42) - u32(global_E196F03)) >> 3));
                auto* subscript6 = exe::STL_StringIntMap_Subscript(&commitRecord->field_21C, global_E196F03 + s32(index * 8));
                subscript6->assign(*string6);
                auto* global_E1972C2 = g_E1972C.get();
                checked::checkIteratorRange(addressOf(global_E1972C2), global<u32>(game::exe::var::data::data_E19730));
                local.field_4.address = addressOf(global_E1972C2);
                local.field_8 = 0u;
                local.field_0 = game::exe::var::data::data_E19724;
                exe::STL_BitIterator_Advance(&local, index);
                auto* child_44 = local.field_4.get();
                if (!local.field_0) {
                    checked::checkIterator(false);
                    checked::checkIterator(false);
                }
                checked::checkIterator(local.field_0 && local.field_4.address);
                const auto* bitOwner = pointer<u8>(local.field_0);
                const u32 firstWord = at<u32>(bitOwner, 8);
                checked::checkIteratorRange(firstWord, at<u32>(bitOwner, 12));
                checked::checkIterator((u32(s32(local.field_4.address - firstWord) >> 2) << 5) + local.field_8 < at<u32>(bitOwner, 0));
                const u32 value_84 = local.field_8;
                const bool yes4 = (*child_44 & (1u << s32(value_84 & 0x1Fu))) != 0;
                s32 global_E196F04 = g_E196F0;
                checked::checkIterator(global_E196F04 != 0 && index < u32(s32(u32(g_E196F4) - u32(global_E196F04)) >> 3));
                at<s32>(exe::STL_StringIntMap_Subscript(&commitRecord->field_21C, global_E196F04 + s32(index * 8)), 8) = yes4;
                global_E196F42 = g_E196F4;
                global_E196F03 = g_E196F0;
                global_E1975C2 = g_E1975C.get();
            }
        }
    }
}

// 647370
void function_647370() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 64A8E0
void HudShipScreen45_TriggerUnitPing(HudShipScreen45* self) {
    if (!self->field_184) return;
    self->field_119 = 1;
    self->field_30 = 1.0f;
    u32 local[3]{};
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_F8, local);
    const float x_8 = resolvedPosition->field_8;
    auto* guiWidget_F8 = self->guiWidget_F8.get();
    Vec3 place{};
    place.x = 0.5f;
    place.y = 0.5f;
    place.z = x_8;
    exe::GuiWidget_SetResolvedPosition(guiWidget_F8, &place);
    self->field_FC = self->field_184->field_174;
}

// 6529D0
void function_6529D0(Object_16* self, s32 value) {
    self->field_2B4 = value;
}

// 692FB0
void AwardTracker_TriggerForcedHint(AwardTracker* self, s32 arg1) {
    self->blocks = 1;
    exe::AwardTracker_TriggerHint(self, arg1, 1);
}

// 6AD600
void Game_ClearMissionLuaGlobals() {
    String string{};
    string.construct(pointer<char>(kText_scoring));
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetNil(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject), &string));
    string.destroy();
    string.construct(pointer<char>(kText_thisTable));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetNil(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject), &string));
    string.destroy();
    auto* object = pointer<Object_21>(game::exe::var::data::data_E08DF0);
    String string2{};
    struct { LuaObject part; u8 rest[13]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    for (;;) {
        const s32 value_0 = object->field_0;
        string2.construct(pointer<char>(value_0));
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_SetNil(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject2), &string2));
        string2.destroy();
        object = advance(object, 4);
        if (s32(addressOf(object)) >= s32(game::exe::var::data::data_E08DFC)) return;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::luaOptionTables::applyDefaultStrings), "auto_script", "LuaOptionTables_ApplyDefaultStrings", GAME_STDCALL(LuaOptionTables_ApplyDefaultStrings)},
    {EXE_ROW(fn::script::fn_647370), "auto_script", "function_647370", GAME_STDCALL(function_647370)},
    {EXE_ROW(fn::script::HudShipScreen45_TriggerUnitPing), "auto_script", "HudShipScreen45_TriggerUnitPing", GAME_MEMBER(HudShipScreen45_TriggerUnitPing)},
    {EXE_ROW(fn::script::function_6529D0), "auto_script", "function_6529D0", GAME_MEMBER(function_6529D0)},
    {EXE_ROW(fn::awardTracker::triggerForcedHint), "auto_script", "AwardTracker_TriggerForcedHint", GAME_MEMBER(AwardTracker_TriggerForcedHint)},
    {EXE_ROW(fn::script::BSP_Game_ClearMissionLuaGlobals), "auto_script", "Game_ClearMissionLuaGlobals", GAME_STDCALL(Game_ClearMissionLuaGlobals)},
};
extern "C" const x32::Fn k3a_00626C50 = GAME_STDCALL(LuaOptionTables_ApplyDefaultStrings); extern "C" void k3_00626C50(x32::Cpu& c) { k3a_00626C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AD600 = GAME_STDCALL(Game_ClearMissionLuaGlobals); extern "C" void k3_006AD600(x32::Cpu& c) { k3a_006AD600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00647370 = GAME_STDCALL(function_647370); extern "C" void k3_00647370(x32::Cpu& c) { k3a_00647370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
