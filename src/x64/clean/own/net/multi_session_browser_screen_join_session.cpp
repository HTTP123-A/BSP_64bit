// by hand: fix_rest, 15.12.2026; the judge: proven
#include "multi_session_browser_screen_join_session_calls.h"

namespace game::net_multi_session_browser_screen_join_session {
namespace {
// 57A9C0
void MultiSessionBrowserScreen_JoinSession(MultiSessionBrowserScreen* self, s32 extra, Object_2* object, u32) {
    exe::LobbySettings_CopyStoredOptions(advance(object, 76));
    auto* object2 = object->field_20 < 8u ? &object->field_C : object->field_C.field_0.get();
    String string{};
    const s32 result = exe::NativeString_ConstructFromWideLowBytes(&string, object2);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};   // 16: LuaStateOwner_GetGlobals writes the whole object, 20 bytes (tools/checks/row_import_blocks.py)
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_SetString(exe::LuaStateOwner_GetGlobals(advance(g_E188A8.get(), 6668), &luaObject), game::exe::var::text::sessionname, result);
    exe::LuaObject_Destruct(&luaObject);
    string.destroy();
    u32 result2 = callVirtual<u32>(g_F8A2FC.get(), 35);
    auto* object_7 = g_E188A8.get();   // N1 5c (22.12): no client session (role 2) to join with; the browser is not built since N1 step 4 (574240)
    const s32 value = (result2 & 0xFFFFFF00u) | object->field_4;
    if (u8(value) != 255) {
        exe::Session_SelectListedServer(&object_7->field_1EF0, s8(value));
        auto* object_72 = g_E188A8.get();
        const s32 value_9C = object_72->field_207C->field_9C;
        if (value_9C == 7 || value_9C == 6 || g_E08700 != 0) {
            exe::MultiSessionBrowserScreen_SetPage(self, extra, 2);
            return;
        }
        exe::Session_SetMode(&object_72->field_1EF0, 0);
        exe::MultiMenu_PopRequestInterface(g_E198B4);
        exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 27);
        exe::MultiErrorScreen_SetErrorCode(g_E198B4->multiErrorScreen_50, 4);
        self->field_28C = 0;
        return;
    }
    SessionSearchResult sessionSearchResult{};
    exe::SessionSearchResult_CopyConstruct(&sessionSearchResult, object->field_0);
    auto* child_207C = object_7->field_207C.get();
    child_207C->field_998 = sessionSearchResult.field_C;
    const s32 value_14 = sessionSearchResult.field_14;
    std::memcpy(&child_207C->field_974, sessionSearchResult.options, 36u);
    child_207C->field_99C = sessionSearchResult.field_10;
    const s32 hostAddress1c = sessionSearchResult.hostAddress1c;
    child_207C->field_9A0 = value_14;
    const s32 value_4 = sessionSearchResult.field_4;
    child_207C->field_9A4 = hostAddress1c;
    child_207C->field_970 = sessionSearchResult.key0c;
    child_207C->field_96C = value_4;
    exe::NetworkClient_Connect(&child_207C->field_C8);
    auto* child_207C2 = g_E188A8->field_207C.get();
    if (child_207C2->field_9C != 6) child_207C2->field_9C = 6;
    exe::MultiSessionBrowserScreen_SetPage(self, extra, 2);
    self->field_284 = 0.0f;
    self->sessionPanel = object->field_0;
}

// ---- functions whose arguments come in registers
void enter_57A9C0(Cpu& c) { enterPrivate(c, 2, [&] { return MultiSessionBrowserScreen_JoinSession(incoming<MultiSessionBrowserScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<Object_2*>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_MultiSessionBrowserScreen_JoinSession), "net_multi_session_browser_screen_join_session", "MultiSessionBrowserScreen_JoinSession", enter_57A9C0},
};
const bool installed = install(rows);
}  // namespace
}
