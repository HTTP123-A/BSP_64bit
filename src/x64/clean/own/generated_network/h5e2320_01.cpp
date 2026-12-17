// by hand: fix_network, 15.12.2026; the judge: weak
#include "h5e2320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5e2320 {
namespace {
// 5E2320
// to polish: block left with break
LobbySettings* LobbySettings_FormatOptionLabel(LobbySettings* self, LobbySettings* lobbySettings) {
    String string{};
    string.length = 0;
    String string2{};
    if (lobbySettings == pointer<LobbySettings>(0x1)) {
        u32 value{};
        String* assign{};
        do {
            const s32 global_E19594 = g_E19594;
            auto* linkedList = &g_E188A8->field_5F0;
            if (linkedList->field_0 > global_E19594 && exe::LinkedList_NthNode(linkedList, global_E19594)) {
                auto* nthNode = exe::LinkedList_NthNode(linkedList, global_E19594);
                if (nthNode->field_914 != 0) {
                    assign = &exe::LinkedList_NthNode(linkedList, global_E19594)->field_920;
                    value = 0u;
                    break;
                }
            }
            assign = exe::NativeString_Assign(&string2, kText_FE_unknown_mapname);
            string.length = 1;
            value = 1u;
        } while (false);
        self->field_0 = 0;
        self->field_4 = 0;
        as<String>(self)->assign(*assign);
        if ((value | 2) & 1) string2.destroy();
    }
    else if (!lobbySettings) {
        auto* game2 = g_E188A8.get();
        if (game2->paused == 0) {
            auto* object = as<Object_6>(game2->onlineName);
            exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE7898));
            String string3{};
            auto* concat = exe::NativeString_Concat(exe::NativeString_FromInt(&string3, s8(object->field_28)), &string, &string2);
            exe::NativeString_ConcatInt(concat, self, s8(object->field_27));
            string.destroy();
            string3.destroy();
            string2.destroy();
        }
        else {
            if (exe::Game_GetEffectiveGameMode(game2) > 3u) {
                auto* object2 = &g_E188A8->field_18D0;
                s32 value2 = 0;
                s32 value3 = 2;
                for (;;) {
                    Object_8* object3 = pointer<Object_8>(at<s32>(object2, -4));
                    if ((object3->field_8 != 0 && object3->field_9 == 0) || object3->field_A != 0) ++value2;
                    auto* child_0 = object2->field_0.get();
                    if ((child_0->field_8 != 0 && child_0->field_9 == 0) || child_0->field_A != 0) ++value2;
                    auto* child_4 = object2->field_4.get();
                    if ((child_4->field_8 != 0 && child_4->field_9 == 0) || child_4->field_A != 0) ++value2;
                    auto* child_8 = object2->field_8.get();
                    if ((child_8->field_8 != 0 && child_8->field_9 == 0) || child_8->field_A != 0) ++value2;
                    object2 = advance(object2, 16);
                    const s32 value4 = value3 - 1;
                    if (value3 == 1) {
                        exe::NativeString_FromInt(self, value2);
                        return self;
                    }
                    value3 = value4;
                }
            }
            exe::NativeString_FromInt(self, 2);
        }
    }
    else if (lobbySettings == pointer<LobbySettings>(0xD)) {
        exe::NativeString_CopyConstruct(self, game::exe::var::data::data_E195BC);
    }
    else {
        const s32 global_E195942 = g_E19594;
        auto* linkedList2 = &g_E188A8->field_5F0;
        if (linkedList2->field_0 > global_E195942 && exe::LinkedList_NthNode(linkedList2, global_E195942)) {
            auto* nthNode2 = exe::LinkedList_NthNode(linkedList2, global_E195942);
            if (nthNode2->field_914 != 0) {
                string.length = table_E1955C[s32(addressOf(lobbySettings))].address;
                string2.length = addressOf(lobbySettings);
                auto* result = exe::function_5C49C0(exe::function_5C6850(exe::LobbySettings_GetOptionTable(), &string2), &string);
                if (*result == 0) exe::LobbySettings_StepOption(lobbySettings);
                string2.length = 0;
                string.length = addressOf(lobbySettings);
                auto* result2 = exe::function_5732C0(exe::function_575E80(exe::MultiLobbyOptionRegistry_GetSingleton(0) + 16, &string), &string2);
                const s32 result22 = *result2;
                string.length = addressOf(lobbySettings);
                if (result22 != 0) {
                    string2.length = table_E1955C[s32(addressOf(lobbySettings))].address;
                    auto* result3 = exe::function_5732C0(exe::function_575E80(exe::MultiLobbyOptionRegistry_GetSingleton(0) + 16, &string), &string2);
                    exe::NativeString_Assign(self, *result3);
                    return self;
                }
                auto* entry_E1955C = table_E1955C[s32(addressOf(lobbySettings))].get();
                string2.length = addressOf(entry_E1955C);
                auto* result4 = exe::function_573410(exe::function_575FD0(exe::MultiLobbyOptionRegistry_GetSingleton(entry_E1955C) + 28, &string), &string2);
                exe::NativeString_FromInt(self, *result4);
                return self;
            }
        }
        exe::NativeString_Assign(self, s32(game::exe::var::rdata::rdata_CEED40));
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_LobbySettings_FormatOptionLabel), "auto_network", "LobbySettings_FormatOptionLabel", GAME_REGISTERS(LobbySettings_FormatOptionLabel)},
};
extern "C" const x32::Fn k3a_005E2320 = GAME_REGISTERS(LobbySettings_FormatOptionLabel); extern "C" void k3_005E2320(x32::Cpu& c) { k3a_005E2320(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
