// by hand: fix_menu, 15.12.2026; the judge: proven
#include "score_map_sum_campaign_best_scores_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_score_map_sum_campaign_best_scores {
namespace {
// 920690
bool ScoreMap_SumCampaignBestScores(ScoreMap* self, u32, s32* to, s32* to2) {
    *to2 = 0;
    *to = 0;
    String* string6 = pointer<String>(g_E188A8 + 8600);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    string.assign(*string6);
    String string4{};
    exe::NativeString_Substring(&string, &string4, 0, 3);
    const s32 value = exe::NativeString_HasPrefixAt(&string4, game::exe::var::text::IJN, 0);
    if (u8(value) == 0 && exe::NativeString_HasPrefixAt(&string4, game::exe::var::text::USN, 0) == 0) {
        string4.destroy();
        string.destroy();
        return false;
    }
    Object_4* object = pointer<Object_4>((u8(value) == 0) * 16 + game::exe::var::data::data_E19434);
    s32 value2 = 1;
    u32 value3 = 0u;
    String string2{};
    String string3{};
    String string5{};
    Object_3 local{};
    for (;;) {
        const s32 value_4 = object->field_4;
        const s32 value4 = value_4 != 0 ? object->field_8 - value_4 >> 2 : 0;
        if (u32(value2) >= u32(value4 + 1)) break;
        char* characters{};
        s32 fromInt{};
        if (value2 >= 10) {
            fromInt = exe::NativeString_FromInt(&string5, value2);
            characters = string2.characters.get();
            value3 = u8(value3 | 4);
        }
        else {
            string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE43BC));
            characters = string2.characters.get();
            fromInt = exe::NativeString_ConcatInt(&string2, &local, value2);
            value3 = u8(value3 | 1) | 2;
        }
        exe::NativeString_Concat(&string4, &string3, fromInt);
        if (value3 & 4) {
            auto* characters2 = string5.characters.get();
            value3 &= 0xFBu;
            if (characters2) {
                const s32 value5 = string5.length + 1;
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters2), characters2, value5, 1);
            }
        }
        if (value3 & 2) {
            auto* sizedStoragePool_4 = local.sizedStoragePool_4.get();
            value3 &= 0xFDu;
            if (sizedStoragePool_4) {
                const s32 value6 = local.field_0 + 1;
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_4), sizedStoragePool_4, value6, 1);
            }
        }
        if (value3 & 1) {
            value3 &= 0xFEu;
            if (characters) {
                const s32 value7 = string2.length + 1;
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value7, 1);
            }
        }
        auto* index = exe::STL_MissionScoreMap_Index(self, &string3);
        if (index->field_C != 0.0f) {
            auto* index2 = as<s32>(exe::STL_MissionScoreMap_Index(self, &string3));
            if (*index2 != 0) {
                auto* index3 = as<Object_6>(exe::STL_MissionScoreMap_Index(self, &string3));
                auto* index4 = as<Object_7>(exe::STL_MissionScoreMap_Index(self, &string3));
                const s32 value_27C = index3->field_27C;
                s32 value_278 = index4->field_278;
                if (value_278 <= value_27C) value_278 = value_27C;
                auto* index5 = as<Object_8>(exe::STL_MissionScoreMap_Index(self, &string3));
                const s32 value_280 = index5->field_280;
                if (value_278 <= value_280) value_278 = value_280;
                *to2 += value_278;
            }
        }
        string3.destroy();
        ++value2;
    }
    string4.destroy();
    string.destroy();
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ScoreMap_SumCampaignBestScores), "scene_score_map_sum_campaign_best_scores", "ScoreMap_SumCampaignBestScores", GAME_MEMBER(ScoreMap_SumCampaignBestScores)},
};
extern "C" const x32::Fn k3a_00920690 = GAME_MEMBER(ScoreMap_SumCampaignBestScores); extern "C" void k3_00920690(x32::Cpu& c) { k3a_00920690(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
