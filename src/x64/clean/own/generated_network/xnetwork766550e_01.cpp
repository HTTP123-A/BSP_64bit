// xnetwork766550e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork766550e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork766550e {
namespace {
// 766550
void SessionMessage_COUNTDOWN_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage;
    self->name.destroy();
    self->vtable = kTable_SessionMessageRoot;
}

// 7665D0
SessionMessage* SessionMessage_METRICSSESSION_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage_;
    self->kind = 233;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->field_4 = 1;
    self->vtable = kText_u;
    self->name.length = 0;
    self->name.characters.address = 0;
    return self;
}

// 766660
// to polish: 3 places without a name
SessionMessage* SessionMessage_COMMANDBUILDING_INFERIORLIST_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage_;
    self->kind = 214;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    part<u16>(self->name.length, 0) = 0;
    self->field_4 = 1;
    part<u8>(self->name.length, 2) = 0;
    self->vtable = kTable_SessionMessage__;
    self->name.characters.address = 0;
    at<s32>(self, 32) = 0;
    at<s32>(self, 36) = 0;
    return self;
}

// 7666C0
SessionMessage* SessionMessage_SESSION_MANAGER_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage_;
    self->kind = 228;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->field_4 = 1;
    auto* object = as<Object_4>(&self->name.characters);
    self->vtable = kText_bL;
    object->field_4 = exe::function_4C1F50();
    object->field_8 = 0;
    return self;
}

// 7668E0
void NetEntityCreateMessage_Destruct(NetEntityCreateMessage* self) {
    const s32 value_C0 = self->field_C0;
    self->field_0 = kTable_NetEntityCreateMessage;
    if (value_C0 != 0) exe::free(value_C0);
    const s32 value_4C = self->field_4C;
    if (value_4C != 0) exe::free_BF65AC(value_4C);
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_0 = kTable_SessionMessageRoot;
}

// 7669F0
NetEntityCreateMessage* function_7669F0(NetEntityCreateMessage* self, u32 arg1) {
    const s32 value_C0 = self->field_C0;
    self->field_0 = kTable_NetEntityCreateMessage;
    if (value_C0 != 0) exe::free(value_C0);
    const s32 value_4C = self->field_4C;
    if (value_4C != 0) exe::free_BF65AC(value_4C);
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 766D00
SessionMessage66* SessionMessage66_Construct(SessionMessage66* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage_;
    self->field_10 = 66;
    auto* object_3 = g_E188A8.get();
    const s32 value_18EC = object_3->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_3, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage66;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    return self;
}

// 766D90
bool SessionMessage66_MatchesType(s32 arg1) {
    return arg1 == 66;
}

// 766DA0
void SessionMessage66_Destroy(SessionMessage66* self) {
    self->field_0 = kTable_SessionMessage66;
    const s32 value_48 = self->field_48;
    if (value_48 != 0) exe::free_BF65AC(value_48);
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    const s32 value_38 = self->field_38;
    if (value_38 != 0) exe::free_BF65AC(value_38);
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    const s32 value_28 = self->field_28;
    if (value_28 != 0) exe::free_BF65AC(value_28);
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_0 = kTable_SessionMessageRoot;
}

// 766E30
void function_766E30(Object_7* self, u32 arg1, s32 arg2, s32 arg3) {
    Object_8& local = argumentObject<Object_8>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 3) : 0u;
    if (value < arg1) {
        const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
        const s32 value_8 = self->field_8;
        exe::STL_Vector_InsertN(self, self, value_8, s32(arg1) - value2, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        if (arg1 < u32(value_82 - value_4 >> 3)) {
            const s32 value_42 = self->field_4;
            local.field_4 = value_42;
            const s32 value3 = value_42 + s32(arg1 * 8);
            exe::function_766790(self, &local, self, value3, self, value_82);
        }
    }
}

// 766EF0
SessionMessage* SessionMessage_MOTHERSHIP_CREATE_ConstructForRead(SessionMessage* self) {
    exe::SessionMessage_SHIP_CREATE_ConstructForRead(self);
    self->vtable = kTable_SessionMessage___;
    self->field_12C = kTable_SessionMessage____;
    self->field_138 = 0;
    self->field_13C = 0;
    self->field_140 = 0;
    self->field_148 = 0;
    self->field_14C = 0;
    self->field_150 = 0;
    return self;
}

// 766F60
NetEntityCreateMessage* NetEntityCreateMessage_ConstructForRead(NetEntityCreateMessage* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_4 = 1;
    self->field_1A = 0;
    self->field_0 = kTable_NetEntityCreateMessage;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_C0 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessage_COUNTDOWN_Destruct), "auto_network", "SessionMessage_COUNTDOWN_Destruct", GAME_MEMBER(SessionMessage_COUNTDOWN_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_METRICSSESSION_Construct), "auto_network", "SessionMessage_METRICSSESSION_Construct", GAME_MEMBER(SessionMessage_METRICSSESSION_Construct)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_INFERIORLIST_Cons_766660), "auto_network", "SessionMessage_COMMANDBUILDING_INFERIORLIST_Construct", GAME_MEMBER(SessionMessage_COMMANDBUILDING_INFERIORLIST_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SESSION_MANAGER_Construct), "auto_network", "SessionMessage_SESSION_MANAGER_Construct", GAME_MEMBER(SessionMessage_SESSION_MANAGER_Construct)},
    {EXE_ROW(fn::other::BSP_NetEntityCreateMessage_Destruct), "auto_network", "NetEntityCreateMessage_Destruct", GAME_MEMBER(NetEntityCreateMessage_Destruct)},
    {EXE_ROW(fn::network::function_7669F0), "auto_network", "function_7669F0", GAME_MEMBER(function_7669F0)},
    {EXE_ROW(fn::network::SessionMessage66_Construct), "auto_network", "SessionMessage66_Construct", GAME_MEMBER(SessionMessage66_Construct)},
    {EXE_ROW(fn::network::SessionMessage66_MatchesType), "auto_network", "SessionMessage66_MatchesType", GAME_STDCALL(SessionMessage66_MatchesType)},
    {EXE_ROW(fn::network::BSP_SessionMessage66_Destroy), "auto_network", "SessionMessage66_Destroy", GAME_MEMBER(SessionMessage66_Destroy)},
    {EXE_ROW(fn::network::function_766E30), "auto_network", "function_766E30", GAME_MEMBER(function_766E30)},
    {EXE_ROW(fn::network::SessionMessage_MOTHERSHIP_CREATE_ConstructForRea), "auto_network", "SessionMessage_MOTHERSHIP_CREATE_ConstructForRead", GAME_MEMBER(SessionMessage_MOTHERSHIP_CREATE_ConstructForRead)},
    {EXE_ROW(fn::other::BSP_NetEntityCreateMessage_ConstructForRead), "auto_network", "NetEntityCreateMessage_ConstructForRead", GAME_MEMBER(NetEntityCreateMessage_ConstructForRead)},
};
extern "C" const x32::Fn k3a_00766550 = GAME_MEMBER(SessionMessage_COUNTDOWN_Destruct); extern "C" void k3_00766550(x32::Cpu& c) { k3a_00766550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007668E0 = GAME_MEMBER(NetEntityCreateMessage_Destruct); extern "C" void k3_007668E0(x32::Cpu& c) { k3a_007668E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00766DA0 = GAME_MEMBER(SessionMessage66_Destroy); extern "C" void k3_00766DA0(x32::Cpu& c) { k3a_00766DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00766F60 = GAME_MEMBER(NetEntityCreateMessage_ConstructForRead); extern "C" void k3_00766F60(x32::Cpu& c) { k3a_00766F60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
