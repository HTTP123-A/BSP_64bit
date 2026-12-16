// xweapons71c490_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons71c490_calls.h"

namespace game::xweapons71c490 {
namespace {
// 71C490
void function_71C490(u32) {

}

// 71CBB0
void SessionMessage96_Write(SessionMessage96* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 8);
}

// 71CBE0
void SessionMessage96_Read(SessionMessage96* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 8);
}

// 71CF30
// to polish: block left with break
Object_4* OrientedRect_ClampPoint(OrientedRect* self, Object_4* object, float x2, float x3, float x4, float x5) {
    const float x = x3 - self->field_14;
    const float x6 = x2 - self->centre;
    const float x_4 = self->field_4;
    const float axisA = self->axisA;
    const float x7 = x6 * axisA + x * x_4;
    const float halfA20 = self->halfA20;
    const float x8 = self->axisB * x6 + self->field_C * x;
    if (!(x8 >= halfA20)) {
        const float x9 = -halfA20;
        if (!(x9 >= x8)) {
            const float x_20 = self->field_20;
            if (!(x7 >= x_20)) {
                const float x10 = -x_20;
                if (!(x10 >= x8)) {
                    float x11{};
                    float x12{};
                    do {
                        const float x13 = self->field_C * x5 + x4 * self->axisB;
                        const float x14 = x5 * x_4 + x4 * axisA;
                        float x15{};
                        float x16{};
                        float x17{};
                        float x18{};
                        if (x14 > 0.1f) {
                            x15 = x_20 - x7;
                            x17 = x14;
                        }
                        else {
                            if (!(-0.1f > x14)) {
                                bool leave{};
                                float x19{};
                                float x20{};
                                do {
                                    leave = false;
                                    if (x13 > 0.0f) {
                                        const float x21 = (halfA20 - x8) / x13;
                                        x11 = x8 + x21 * x13;
                                        x12 = x7 + x21 * x14;
                                        if (!(x12 > x_20)) break;
                                    }
                                    else {
                                        const float x22 = (halfA20 + x8) / -x13;
                                        x11 = x8 + x22 * x13;
                                        x12 = x7 + x22 * x14;
                                        if (!(x12 > x_20)) break;
                                    }
                                    x20 = x12 - x_20;
                                    x19 = x20 / x14;
                                    x18 = x13 * x19;
                                    x16 = x14 * x19;
                                    x11 -= x18;
                                    x12 -= x16;
                                    leave = true;
                                } while (false);
                                if (leave) break;
                                if (!(x10 > x12)) break;
                                x20 = x_20 + x12;
                                x19 = x20 / x14;
                                x18 = x13 * x19;
                                x16 = x14 * x19;
                                x11 -= x18;
                                x12 -= x16;
                                break;
                            }
                            x15 = x_20 + x7;
                            x17 = -x14;
                        }
                        const float x23 = x15 / x17;
                        x11 = x8 + x23 * x13;
                        x12 = x7 + x23 * x14;
                        float x24{};
                        if (x11 > halfA20) {
                            x24 = x11 - halfA20;
                        }
                        else {
                            if (!(x9 > x11)) break;
                            x24 = halfA20 + x11;
                        }
                        const float x25 = x24 / x13;
                        x18 = x13 * x25;
                        x16 = x14 * x25;
                        x11 -= x18;
                        x12 -= x16;
                    } while (false);
                    const float x26 = self->centre + axisA * x12 + self->axisB * x11;
                    const float x27 = self->field_14 + x12 * x_4 + x11 * self->field_C;
                    object->field_0 = x26 + x4;
                    object->field_4 = x27 + x5;
                    return object;
                }
            }
        }
    }
    object->field_0 = x2;
    object->field_4 = x3;
    return object;
}

// 71D540
bool function_71D540(u32, u32) {
    return false;
}

// 71D5A0
bool WeaponDirector_StanceIsZero(s32 stance) {
    return stance == 0;
}

// 71D5B0
s32 function_71D5B0() {
    return 1;
}

// 71D5C0
void function_71D5C0(u32) {

}

// 71D5D0
u8 WeaponDirector_StoreFlag3C(CommandControllerBase* self, s32 v) {
    const s32 value = u8(v);
    self->field_3C = u8(value);
    return u8(value);
}

// 71DFD0
void WeaponEnable_SendArtilleryMessage(WeaponEnable* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 90);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_WeaponDirector;
    sessionMessage.entries = 3;
    sessionMessage.field_24 = u8(arg1);
    exe::Session_RouteMessage(self->session_34, &sessionMessage, 7, 0);
}

// 71E350
CommandControllerBase* function_71E350(CommandControllerBase* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 71E370
WeaponDirector* SessionMessage90_ScalarDelete(WeaponDirector* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 71E390
WeaponDirector* SessionMessage93_ScalarDelete(WeaponDirector* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 71E3B0
GameUnitSetCommandMessage* SessionMessage92_ScalarDelete(GameUnitSetCommandMessage* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 71E3D0
SessionMessage96* SessionMessage96_ScalarDelete(SessionMessage96* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 71E3F0
SessionMessage95* SessionMessage95_ScalarDelete(SessionMessage95* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 71EDA0
s32 WeaponDirector_ActiveTargetObject(CommandControllerBase* self) {
    if (self->field_30 == 0) return 0;
    auto* recon_54 = self->field_34->recon_54.get();
    return exe::Recon_FilterUndetectedUnit(recon_54, exe::CommandTarget_ResolveObject(exe::EntityCommand_ActiveTargetDescriptor(self)));
}

// 71F150
s32 WeaponDirector_FireTarget(CommandControllerBase* self) {
    return exe::CommandTarget_ResolveObject(exe::WeaponDirector_NewestCommandTarget(self));
}

// 71F970
DirectorPathObject* function_71F970(DirectorPathObject* self, u32 arg1) {
    self->owner04 = kTable_RefHolderDB04;
    auto* followMode08 = self->followMode08.get();
    if (followMode08) {
        letGo(followMode08);
        self->followMode08.address = 0;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 71FC30
bool function_71FC30() {
    return true;
}

// 720E50
u8 WeaponDirector_SetAvoidanceBytes(WeaponDirector* self, s32 torpedo, s32 ship, s32 land) {
    self->field_240 = u8(torpedo);
    const s32 value = u8(land);
    self->field_241 = u8(ship);
    self->field_242 = u8(value);
    return u8(value);
}

// 720F40
void CommandController_VSlot_NoOp(u32) {

}

// 720F50
void function_720F50(u32) {

}

// 720F60
void function_720F60(u32) {

}

// 721CB0
s32 GeomMeshResourceItem_GetRuntimeTypeToken() {
    return g_E19BE4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::function_71C490), "lanec_weapons", "function_71C490", GAME_STDCALL(function_71C490)},
    {EXE_ROW(fn::weapons::SessionMessage96_Write), "lanec_weapons", "SessionMessage96_Write", GAME_MEMBER(SessionMessage96_Write)},
    {EXE_ROW(fn::weapons::SessionMessage96_Read), "lanec_weapons", "SessionMessage96_Read", GAME_MEMBER(SessionMessage96_Read)},
    {EXE_ROW(fn::weapons::OrientedRect_ClampPoint), "lanec_weapons", "OrientedRect_ClampPoint", GAME_MEMBER(OrientedRect_ClampPoint)},
    {EXE_ROW(fn::weapons::function_71D540), "lanec_weapons", "function_71D540", GAME_STDCALL(function_71D540)},
    {EXE_ROW(fn::weapons::WeaponDirector_StanceIsZero), "lanec_weapons", "WeaponDirector_StanceIsZero", GAME_STDCALL(WeaponDirector_StanceIsZero)},
    {EXE_ROW(fn::weapons::function_71D5B0), "lanec_weapons", "function_71D5B0", GAME_STDCALL(function_71D5B0)},
    {EXE_ROW(fn::weapons::function_71D5C0), "lanec_weapons", "function_71D5C0", GAME_STDCALL(function_71D5C0)},
    {EXE_ROW(fn::weapons::WeaponDirector_StoreFlag3C), "lanec_weapons", "WeaponDirector_StoreFlag3C", GAME_MEMBER(WeaponDirector_StoreFlag3C)},
    {EXE_ROW(fn::weaponEnable::sendArtilleryMessage), "lanec_weapons", "WeaponEnable_SendArtilleryMessage", GAME_MEMBER(WeaponEnable_SendArtilleryMessage)},
    {EXE_ROW(fn::weapons::function_71E350), "lanec_weapons", "function_71E350", GAME_MEMBER(function_71E350)},
    {EXE_ROW(fn::weapons::SessionMessage90_ScalarDelete), "lanec_weapons", "SessionMessage90_ScalarDelete", GAME_MEMBER(SessionMessage90_ScalarDelete)},
    {EXE_ROW(fn::weapons::SessionMessage93_ScalarDelete), "lanec_weapons", "SessionMessage93_ScalarDelete", GAME_MEMBER(SessionMessage93_ScalarDelete)},
    {EXE_ROW(fn::weapons::SessionMessage92_ScalarDelete), "lanec_weapons", "SessionMessage92_ScalarDelete", GAME_MEMBER(SessionMessage92_ScalarDelete)},
    {EXE_ROW(fn::weapons::SessionMessage96_ScalarDelete), "lanec_weapons", "SessionMessage96_ScalarDelete", GAME_MEMBER(SessionMessage96_ScalarDelete)},
    {EXE_ROW(fn::weapons::SessionMessage95_ScalarDelete), "lanec_weapons", "SessionMessage95_ScalarDelete", GAME_MEMBER(SessionMessage95_ScalarDelete)},
    {EXE_ROW(fn::weapons::WeaponDirector_ActiveTargetObject), "lanec_weapons", "WeaponDirector_ActiveTargetObject", GAME_MEMBER(WeaponDirector_ActiveTargetObject)},
    {EXE_ROW(fn::weapons::WeaponDirector_FireTarget), "lanec_weapons", "WeaponDirector_FireTarget", GAME_MEMBER(WeaponDirector_FireTarget)},
    {EXE_ROW(fn::weapons::function_71F970), "lanec_weapons", "function_71F970", GAME_MEMBER(function_71F970)},
    {EXE_ROW(fn::weapons::function_71FC30), "lanec_weapons", "function_71FC30", GAME_STDCALL(function_71FC30)},
    {EXE_ROW(fn::weapons::WeaponDirector_SetAvoidanceBytes), "lanec_weapons", "WeaponDirector_SetAvoidanceBytes", GAME_MEMBER(WeaponDirector_SetAvoidanceBytes)},
    {EXE_ROW(fn::weapons::CommandController_VSlot_NoOp), "lanec_weapons", "CommandController_VSlot_NoOp", GAME_STDCALL(CommandController_VSlot_NoOp)},
    {EXE_ROW(fn::weapons::function_720F50), "lanec_weapons", "function_720F50", GAME_STDCALL(function_720F50)},
    {EXE_ROW(fn::weapons::function_720F60), "lanec_weapons", "function_720F60", GAME_STDCALL(function_720F60)},
    {EXE_ROW(fn::weapons::GeomMeshResourceItem_GetRuntimeTypeToken), "lanec_weapons", "GeomMeshResourceItem_GetRuntimeTypeToken", GAME_STDCALL(GeomMeshResourceItem_GetRuntimeTypeToken)},
};
const bool installed = install(rows);
}  // namespace
}
