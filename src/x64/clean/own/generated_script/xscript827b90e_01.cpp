// xscript827b90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript827b90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript827b90e {
namespace {
// 827B90
bool ShipUnit_TriggerFailureByName(SubmarineUnit* self, String* string, Object_3* object) {
    auto* characters = string->characters.get();
    struct { SessionMessage part; u8 rest[36]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    SessionMessage* construct{};
    if (characters && exe::stricmp(characters, kText_Explosion) == 0) {
        const float x_36C = self->field_36C;
        auto* singleton = exe::GameSettings_GetSingleton(0);
        const float x = singleton->field_3C4 * x_36C;
        if (object) {
            const s32 value_34 = object->field_34;
            const s32 value_30 = object->field_30;
            exe::SessionMessage_ConstructBase(&sessionMessage, 106);
            sessionMessage.entries = 256.0f;
            sessionMessage.position = 1e+01f;
            sessionMessage.name = 0;
            sessionMessage.field_1A = 0;
            sessionMessage.field_4 = 1;
            sessionMessage.direction = 0;
            sessionMessage.vtable = kTable_ShipUnit;
            sessionMessage.field_24 = value_30;
            sessionMessage.field_28 = value_34;
            sessionMessage.field_30 = x;
            sessionMessage.field_34 = -1;
            exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
            return true;
        }
        exe::SessionMessage_ConstructBase(&sessionMessage, 106);
        sessionMessage.entries = 256.0f;
        sessionMessage.position = 1e+01f;
        sessionMessage.name = 0;
        sessionMessage.field_1A = 0;
        sessionMessage.field_4 = 1;
        sessionMessage.direction = 0;
        sessionMessage.vtable = kTable_ShipUnit;
        sessionMessage.field_24 = 0;
        sessionMessage.field_28 = 0;
        sessionMessage.field_30 = x;
        sessionMessage.field_34 = -1;
        construct = &sessionMessage;
    }
    else if (!exe::NativeString_EqualsCStringInsensitive(string, kText_SteeringJam)) {
        if (!exe::NativeString_EqualsCStringInsensitive(string, kText_EngineJam)) {
            if (!exe::NativeString_EqualsCStringInsensitive(string, kText_Fire)) return true;
            auto* singleton2 = exe::GameSettings_GetSingleton(0);
            construct = exe::UnitMessage_SetFireOrWaterDamage_Construct(&sessionMessage.field_38, 0, singleton2->field_3C0, 1);
        }
        else {
            construct = exe::ShipMessage_SetEngineJamFailure_Construct(&sessionMessage);
        }
    }
    else {
        exe::SessionMessage_ConstructBase(&sessionMessage, 107);
        sessionMessage.name = 0;
        sessionMessage.field_1A = 0;
        sessionMessage.field_4 = 1;
        sessionMessage.direction = 0;
        sessionMessage.entries = 256.0f;
        sessionMessage.vtable = kTable_ShipUnit_;
        construct = &sessionMessage;
    }
    exe::Session_RouteMessage(self, construct, 7, 0);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ship::startFailureAtOnce), "auto_script", "ShipUnit_TriggerFailureByName", GAME_MEMBER(ShipUnit_TriggerFailureByName)},
};
const bool installed = install(rows);
}  // namespace
}
