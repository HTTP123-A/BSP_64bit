// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_message_04_build_add_player_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_session_message_04_build_add_player {
namespace {
// 76B760
SessionMessage04* SessionMessage04_BuildAddPlayer(SessionMessage04* self, s32 arg1, s32 arg2, s32 arg3, Object_2* object, Object_3* object2, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, Object_4* object3, s32 arg29, s32 arg30, s32 arg31, s32 arg32) {
    Object_5& local = argumentObject<Object_5>(12);
    exe::SessionMessage_ConstructBase(self, 4);
    self->field_20 = arg2;
    self->field_18 = arg1;
    self->field_24 = arg3;
    self->field_54 = u8(arg8);
    self->field_50 = arg6;
    self->field_58 = u8(arg7);
    self->field_60 = u8(arg10);
    self->field_5C = arg9;
    self->field_86 = local.field_24;
    const s32 value_30 = local.field_30;
    self->field_61 = u8(arg11);
    const s32 value_2C = local.field_2C;
    std::memcpy(&self->field_62, &local, 36u);
    self->field_8A = local.field_28;
    const s32 value_34 = local.field_34;
    self->field_8E = value_2C;
    const s32 value_38 = local.field_38;
    self->field_92 = value_30;
    const s32 value_3C = local.field_3C;
    self->field_9A = value_38;
    self->field_9E = u8(value_3C);
    self->field_4 = 1;
    self->field_0 = game::exe::var::rdata::rdata_D03048;
    self->field_96 = value_34;
    const s32 value = s32(addressOf(&self->field_28) - addressOf(object));
    s32 value_0{};
    do {
        value_0 = object->items_0[0];
        at<u8>(object, value) = u8(value_0);
        object = advance(object, 1);
    } while (u8(value_0) != 0);
    const s32 value2 = s32(addressOf(&self->field_48) - addressOf(object2));
    s32 value_02{};
    do {
        value_02 = object2->items_0[0];
        at<u8>(object2, value2) = u8(value_02);
        object2 = advance(object2, 1);
    } while (u8(value_02) != 0);
    auto* child_40 = local.field_40.get();
    self->field_A0 = child_40->field_0;
    const s32 value_44 = local.field_44;
    self->field_A4 = child_40->field_4;
    const s32 value_48 = local.field_48;
    self->field_A8 = child_40->field_8;
    const s32 value_4C = local.field_4C;
    self->field_B0 = value_44;
    const s32 value_50 = local.field_50;
    self->field_B8 = value_4C;
    self->field_B4 = value_48;
    self->field_BC = value_50;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessage04_BuildAddPlayer), "net_session_message_04_build_add_player", "SessionMessage04_BuildAddPlayer", GAME_MEMBER(SessionMessage04_BuildAddPlayer)},
};
extern "C" const x32::Fn k3a_0076B760 = GAME_MEMBER(SessionMessage04_BuildAddPlayer); extern "C" void k3_0076B760(x32::Cpu& c) { k3a_0076B760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
