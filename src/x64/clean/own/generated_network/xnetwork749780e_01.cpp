// xnetwork749780e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork749780e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork749780e {
namespace {
// 749780
void thunk_BSP_SessionMessage_SHIP_CREATE_Destruct(SessionMessage* self) {
    exe::SessionMessage_SHIP_CREATE_Destruct(self);
}

// 749AA0
SessionMessage* SessionMessage_LANDINGSHIP_OPEN_Construct(SessionMessage* self) {
    exe::SessionMessage_ConstructBase(self, 166);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage;
    return self;
}

// 749AD0
s32 SessionMessage_LANDINGSHIP_OPEN_IsType(s32 type) {
    if (type != 166 && type != 70) return 0;
    return 1;
}

// 749BF0
SessionMessage* SessionMessage_LANDINGSHIP_CREATE_Construct(SessionMessage* self, Object_2* object, Object_3* object2, Object_4* object3, s32 arg4) {
    exe::SessionMessage_SHIP_CREATE_Construct(self, object->field_538->field_70, object, 164);
    self->vtable = kTable_SessionMessage_;
    const s32 value = !object2 ? 0 : object2->field_174;
    self->field_12C = u16(value);
    const s32 value2 = !object3 ? 0 : object3->field_174;
    self->field_12E = u16(value2);
    self->field_130 = arg4;
    return self;
}

// 749C60
void* function_749C60(SessionMessage* self) {
    return &self->field_114;
}

// 749C70
s32 SessionMessage_SHIP_CREATE_IsType(s32 type) {
    if (type != 138 && type != 71 && type != 70) return 0;
    return 1;
}

// 749CA0
s32 SessionMessage_LANDINGSHIP_CREATE_IsType(s32 arg1) {
    if (arg1 != 164 && arg1 != 138 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 749CD0
void SessionMessage_LANDINGSHIP_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_SHIP_CREATE_Write(self, bitCursor);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_12C, 13);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_12E, 12);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_130, 4);
}

// 749D90
SessionMessage* SessionMessage_LandAtPad_Construct(SessionMessage* self, Object_7* object, Object_8* object2) {
    exe::SessionMessage_ConstructBase(self, 165);
    self->name = 0;
    self->field_4 = 1;
    self->field_1A = 0;
    self->vtable = kTable_SessionMessage__;
    const s32 value = !object ? 0 : object->field_174;
    self->direction = u16(value);
    if (!object2) {
        self->field_1E = 0;
        return self;
    }
    self->field_1E = object2->field_174;
    return self;
}

// 749DF0
s32 SessionMessage_LANDINGSHIP_STARTLANDING_IsType(s32 arg1) {
    if (arg1 != 165 && arg1 != 70) return 0;
    return 1;
}

// 74CC90
void SessionMessage_LANDVEHICLE_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage___;
    exe::NetEntityCreateMessage_Destruct(self);
}

// 74CCA0
void NetEntityCreateMessage_WriteThunk(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Write(self, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::thunk_BSP_SessionMessage_SHIP_CREATE_Destruct), "auto_network", "thunk_BSP_SessionMessage_SHIP_CREATE_Destruct", GAME_MEMBER(thunk_BSP_SessionMessage_SHIP_CREATE_Destruct)},
    {EXE_ROW(fn::sessionMessage::landingshipopenConstruct), "auto_network", "SessionMessage_LANDINGSHIP_OPEN_Construct", GAME_MEMBER(SessionMessage_LANDINGSHIP_OPEN_Construct)},
    {EXE_ROW(fn::network::SessionMessage_LANDINGSHIP_OPEN_IsType), "auto_network", "SessionMessage_LANDINGSHIP_OPEN_IsType", GAME_STDCALL(SessionMessage_LANDINGSHIP_OPEN_IsType)},
    {EXE_ROW(fn::planes::BSP_SessionMessage_LANDINGSHIP_CREATE_Construct), "auto_network", "SessionMessage_LANDINGSHIP_CREATE_Construct", GAME_MEMBER(SessionMessage_LANDINGSHIP_CREATE_Construct)},
    {EXE_ROW(fn::network::function_749C60), "auto_network", "function_749C60", GAME_MEMBER(function_749C60)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_CREATE_IsType), "auto_network", "SessionMessage_SHIP_CREATE_IsType", GAME_STDCALL(SessionMessage_SHIP_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_LANDINGSHIP_CREATE_IsType), "auto_network", "SessionMessage_LANDINGSHIP_CREATE_IsType", GAME_STDCALL(SessionMessage_LANDINGSHIP_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_LANDINGSHIP_CREATE_Write), "auto_network", "SessionMessage_LANDINGSHIP_CREATE_Write", GAME_MEMBER(SessionMessage_LANDINGSHIP_CREATE_Write)},
    {EXE_ROW(fn::sessionMessage::landAtPadConstruct), "auto_network", "SessionMessage_LandAtPad_Construct", GAME_MEMBER(SessionMessage_LandAtPad_Construct)},
    {EXE_ROW(fn::network::SessionMessage_LANDINGSHIP_STARTLANDING_IsType), "auto_network", "SessionMessage_LANDINGSHIP_STARTLANDING_IsType", GAME_STDCALL(SessionMessage_LANDINGSHIP_STARTLANDING_IsType)},
    {EXE_ROW(fn::network::SessionMessage_LANDVEHICLE_CREATE_Destruct), "auto_network", "SessionMessage_LANDVEHICLE_CREATE_Destruct", GAME_MEMBER(SessionMessage_LANDVEHICLE_CREATE_Destruct)},
    {EXE_ROW(fn::network::NetEntityCreateMessage_WriteThunk), "auto_network", "NetEntityCreateMessage_WriteThunk", GAME_MEMBER(NetEntityCreateMessage_WriteThunk)},
};
extern "C" const x32::Fn k3a_00749BF0 = GAME_MEMBER(SessionMessage_LANDINGSHIP_CREATE_Construct); extern "C" void k3_00749BF0(x32::Cpu& c) { k3a_00749BF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
