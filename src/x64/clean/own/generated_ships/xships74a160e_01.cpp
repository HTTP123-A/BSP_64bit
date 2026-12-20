// xships74a160e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships74a160e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships74a160e {
namespace {
// 74A160
Object_1* function_74A160(s32 value, s32 extra, Object_1* object, u32, u32, u32) {
    for (; value != extra; value += 76) {
        if (object) std::memcpy(object, pointer<void>(value), 76u);
        object = advance(object, 76);
    }
    return object;
}

// 74A5A0
void LandingShip_ReplicateLandingState(LandingShip* self, s32 arg1) {
    struct { SessionMessage part; u8 rest[304]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::Entity_SendMessageToPeer(self, arg1, exe::SessionMessage_LANDINGSHIP_CREATE_Construct(&sessionMessage, self, self->field_1200, self->field_1204, self->field_1208));
    exe::SessionMessage_SHIP_CREATE_Destruct(&sessionMessage);
}

// 74A800
void function_74A800(Object_4* self, s32 i, s32 arg1, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) std::memcpy(self, pointer<void>(arg1), 76u);
        self = advance(self, 76);
    }
}

// 74ACF0
void* function_74ACF0(u32 value, Object_4* object, s32 arg2, s32 arg3) {
    exe::function_74A800(object, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return as<void>(advance(object, arg2 * 76));
}

// 74AED0
Object_6* function_74AED0(Object_5* self, Object_6* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::STL_UninitCopy4C(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 74B570
// to polish: 8 places without a name
u8 LandingShip_HandleMessage(LandingShip* self, Object_7* object) {
    const s32 value_10 = object->field_10;
    const s32 value = value_10 - 165;
    if (value_10 != 165) {
        if (value != 1) return exe::UnitInstance_HandleMessage(self, object);
        exe::LandingShip_LowerRamp(self);
        return 1;
    }
    callVirtual(self, 82, {511, 8});
    const s32 global_F89A10 = g_F89A10;
    auto* object_8 = g_F89AA8.get();
    const s32 global_F89A60 = g_F89A60;
    const s32 value_1E = object->field_1E;
    s32 value2{};
    if (value_1E >= global_F89A10) {
        value2 = at<s32>(object_8, (value_1E - global_F89A60) * 16 + 12);
    }
    else {
        value2 = at<s32>(g_F89A54, (value_1E - g_F89A0C) * 16 + 12);
    }
    const s32 value_1C = object->field_1C;
    s32 value3{};
    if (value_1C >= global_F89A10) {
        value3 = at<s32>(object_8, (value_1C - global_F89A60) * 16 + 12);
    }
    else {
        value3 = at<s32>(g_F89A54, (value_1C - g_F89A0C) * 16 + 12);
    }
    exe::LandingShip_BeginLandingAtPad(self, value3, value2);
    if (exe::InGameHudRootScreen_GetSelectedListUnit(g_E198C4->screens) == self) {
        exe::LimboScreen_ShowConfigMessage(g_E198C4->limboScreen_E8);
        auto* frontEndManager = g_E198C4.get();
        if (frontEndManager->currentInterface == frontEndManager->requestedInterface && frontEndManager->currentArgument == frontEndManager->requestedArgument) {
            exe::FrontEndManager_PushInterfaceRequest(frontEndManager, 52, 0);
            frontEndManager = g_E198C4.get();
        }
        const s32 requestedInterface = frontEndManager->requestedInterface;
        if (frontEndManager->currentInterface != requestedInterface || frontEndManager->currentArgument != frontEndManager->requestedArgument) {
            callVirtual(frontEndManager, 4, {requestedInterface, frontEndManager->requestedArgument});
        }
    }
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_74A160), "auto_ships", "function_74A160", GAME_REGISTERS(function_74A160)},
    {EXE_ROW(fn::ships::LandingShip_ReplicateLandingState), "auto_ships", "LandingShip_ReplicateLandingState", GAME_MEMBER(LandingShip_ReplicateLandingState)},
    {EXE_ROW(fn::ships::fn_74A800), "auto_ships", "function_74A800", GAME_REGISTERS(function_74A800)},
    {EXE_ROW(fn::ships::fn_74ACF0), "auto_ships", "function_74ACF0", GAME_MEMBER(function_74ACF0)},
    {EXE_ROW(fn::ships::fn_74AED0), "auto_ships", "function_74AED0", GAME_MEMBER(function_74AED0)},
    {EXE_ROW(fn::ships::LandingShip_HandleMessage), "auto_ships", "LandingShip_HandleMessage", GAME_MEMBER(LandingShip_HandleMessage)},
};
extern "C" const x32::Fn k3a_0074ACF0 = GAME_MEMBER(function_74ACF0); extern "C" void k3_0074ACF0(x32::Cpu& c) { k3a_0074ACF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074AED0 = GAME_MEMBER(function_74AED0); extern "C" void k3_0074AED0(x32::Cpu& c) { k3a_0074AED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074A160 = GAME_REGISTERS(function_74A160); extern "C" void k3_0074A160(x32::Cpu& c) { k3a_0074A160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0074A800 = GAME_REGISTERS(function_74A800); extern "C" void k3_0074A800(x32::Cpu& c) { k3a_0074A800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
