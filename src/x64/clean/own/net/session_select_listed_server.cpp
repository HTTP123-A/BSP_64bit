// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_select_listed_server_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_session_select_listed_server {
namespace {
// 7701F0
void Session_SelectListedServer(Session* self, s32 arg1) {
    const s32 fallbackTransport = self->fallbackTransport;
    Object_2* object = pointer<Object_2>(fallbackTransport + 160);
    auto* child_20 = object->field_4.get()[arg1]->field_20.get();
    exe::function_783F20(self->fallbackTransport, arg1);
    const s32 value = s32(addressOf(&self->field_100) - addressOf(child_20));
    auto* object2 = child_20;
    s32 value_0{};
    do {
        value_0 = object2->items_0[0];
        at<u8>(object2, value) = u8(value_0);
        object2 = advance(object2, 1);
    } while (u8(value_0) != 0);
    self->field_125 = child_20->field_25;
    self->field_127 = child_20->field_27;
    self->field_129 = child_20->field_29;
    self->field_169 = child_20->field_69;
    self->field_170 = child_20->field_70;
    self->field_174 = child_20->field_74;
    auto* object_5 = g_E188A8.get();
    g_F1AF2C = 0;
    exe::SceneRecordList_DestroyAll(advance(object_5, 1520));
    object_5->field_5FC = 0;
    auto* string = &object_5->field_600;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_SelectListedServer), "net_session_select_listed_server", "Session_SelectListedServer", GAME_MEMBER(Session_SelectListedServer)},
};
extern "C" const x32::Fn k3a_007701F0 = GAME_MEMBER(Session_SelectListedServer); extern "C" void k3_007701F0(x32::Cpu& c) { k3a_007701F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
