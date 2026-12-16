// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h90fa40_calls.h"

namespace game::h90fa40 {
namespace {
// 90FA40
void MissionScoring_SyncProfileCounters() {
    auto* object_3 = g_E188A8.get();
    const s32 value_1FE4 = object_3->field_1FE4;
    String string{};
    if (value_1FE4 != 2) {
        if (value_1FE4 == 1) {
            const s32 value_18EC = object_3->field_18EC;
            String string2{};
            exe::NativeString_Assign(&string2, kText_Counter_RUA_DU);
            exe::NativeString_Assign(&string, kText_Counter_RUA_DU);
            const s32 namedCounter = exe::Profile_GetNamedCounter(&g_E188A8->field_650, &string2);
            exe::MissionScoring_GrantAward(g_E188A8->missionScoring_21A0, value_18EC, &string, namedCounter, 0);
            string.destroy();
            string2.destroy();
            exe::NativeString_Assign(&string, kText_Counter_RUA_MU);
            exe::NativeString_Assign(&string2, kText_Counter_RUA_MU);
            const s32 namedCounter2 = exe::Profile_GetNamedCounter(&g_E188A8->field_650, &string);
            exe::MissionScoring_GrantAward(g_E188A8->missionScoring_21A0, value_18EC, &string2, namedCounter2, 0);
            string2.destroy();
            string.destroy();
            exe::NativeString_Assign(&string2, kText_Counter_RUA_DBU);
            String string3{};
            exe::NativeString_Assign(&string3, kText_Counter_RUA_DBU);
            const s32 namedCounter3 = exe::Profile_GetNamedCounter(&g_E188A8->field_650, &string2);
            exe::MissionScoring_GrantAward(g_E188A8->missionScoring_21A0, value_18EC, &string3, namedCounter3, 0);
            string3.destroy();
            string2.destroy();
        }
        return;
    }
    struct { SessionMessage part; u8 rest[8]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::SessionMessage_ConstructBase(&sessionMessage, 21);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_LuaBinding;
    sessionMessage.direction = -1;
    sessionMessage.direction = g_E188A8->field_18EC;
    sessionMessage.field_7C = 0x6e756f43;
    sessionMessage.field_80 = 0x5f726574;
    sessionMessage.field_84 = 0x5f415552;
    sessionMessage.name = 19;
    sessionMessage.field_88 = 21828;
    sessionMessage.field_8A = 0;
    exe::NativeString_Assign(&string, kText_Counter_RUA_DU);
    sessionMessage.field_188 = exe::Profile_GetNamedCounter(&g_E188A8->field_650, &string);
    string.destroy();
    exe::Session_SendMessageToSecondaryFirstPeer(&g_E188A8->field_1EF0, &sessionMessage);
    sessionMessage.field_7C = 0x6e756f43;
    sessionMessage.field_80 = 0x5f726574;
    sessionMessage.field_88 = 21837;
    sessionMessage.field_84 = 0x5f415552;
    sessionMessage.field_8A = 0;
    exe::NativeString_Assign(&string, kText_Counter_RUA_MU);
    sessionMessage.field_188 = exe::Profile_GetNamedCounter(&g_E188A8->field_650, &string);
    string.destroy();
    exe::Session_SendMessageToSecondaryFirstPeer(&g_E188A8->field_1EF0, &sessionMessage);
    sessionMessage.field_7C = 0x6e756f43;
    sessionMessage.field_84 = 0x5f415552;
    sessionMessage.field_80 = 0x5f726574;
    at<s32>(&sessionMessage, 136) = game::exe::fn::other::fn_554244;
    exe::NativeString_Assign(&string, kText_Counter_RUA_DBU);
    sessionMessage.field_188 = exe::Profile_GetNamedCounter(&g_E188A8->field_650, &string);
    string.destroy();
    exe::Session_SendMessageToSecondaryFirstPeer(&g_E188A8->field_1EF0, &sessionMessage);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::syncProfileCounters), "auto_mission", "MissionScoring_SyncProfileCounters", GAME_STDCALL(MissionScoring_SyncProfileCounters)},
};
const bool installed = install(rows);
}  // namespace
}
