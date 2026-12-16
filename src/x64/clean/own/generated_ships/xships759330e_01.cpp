// xships759330e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships759330e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships759330e {
namespace {
// 759330
void MotherShip_SendCreateMessage(MotherShip* self, s32 arg1) {
    struct { SessionMessage part; u8 rest[36]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::Entity_SendMessageToPeer(self, arg1, exe::SessionMessage_MOTHERSHIP_CREATE_Construct(&sessionMessage, self->field_538->field_70, self));
    exe::SessionMessage_MOTHERSHIP_CREATE_Destruct(&sessionMessage);
}

// 7593B0
void read_mothership_create(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_SHIP_CREATE_Read(self, arg1);
    exe::AirOpsStockSnapshot_Read(&self->field_12C, arg1);
}

// 762220
UnitMessage* UnitMessage_AddHullTorque_ConstructFromStream(UnitMessage* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->table = kTable_SessionMessage;
    self->field_10 = 147;
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_6, value_18EC * 4 + 6348);
    }
    else {
        self->field_14 = 0;
    }
    self->unitId = 0;
    self->isFromGuest = 0;
    self->field_4 = 1;
    self->table = kTable_UnitMessage;
    return self;
}

// 779BB0
void Unit_GetPropertyReconLevel(UnitTickableEntity* self, LuaObject* lua, Object_10* key) {
    exe::Entity_GetPropertyUnitCommand(self, lua, key);
    const s32 value_4 = key->field_4;
    if (value_4 != 0 && exe::stricmp(value_4, kText_reconlevel) == 0) {
        struct { LuaObject part; u8 rest[13]; } luaObject_{};
        LuaObject& luaObject = luaObject_.part;
        exe::LuaObject_NewTable(lua, &luaObject);
        auto* object = &self->field_1F0;
        s32 value = 0;
        for (;;) {
            const s32 value2 = object->field_8 == 0 ? at<s32>(object, -4) : object->field_0;
            const s32 setIntegerAtIndex = exe::LuaObject_SetIntegerAtIndex(&luaObject, value, value2);
            ++value;
            object = advance(object, 52);
            if (value >= 3) {
                exe::LuaObject_Destruct(&luaObject, setIntegerAtIndex);
                return;
            }
        }
    }
}

// 77CC80
AttributionRef* AttributionRef_Assign(AttributionRef* self, Object_12* object) {
    auto* observer_14 = self->observer_14.get();
    auto* observer_142 = object->observer_14.get();
    if (observer_14 != observer_142) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(observer_142);
        if (observer_142) exe::Observer_RegisterPair(observer_142, self);
    }
    self->field_18 = object->field_18;
    return self;
}

// 77D930
void List_Clear(List* self) {
    auto* end = self->end.get();
    auto* child_0 = end->field_0.get();
    end->field_0.address = addressOf(end);
    auto* end2 = self->end.get();
    end2->field_4.address = addressOf(end2);
    self->count = 0;
    if (child_0 != self->end.get()) {
        for (;;) {
            const s32 value_14 = child_0->field_14;
            auto* child_02 = child_0->field_0.get();
            if (value_14 != 0) {
                exe::free(value_14);
                child_0->field_14 = 0;
            }
            exe::free(child_0);
            if (child_02 == self->end.get()) break;
            child_0 = child_02;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::MotherShip_SendCreateMessage), "auto_ships", "MotherShip_SendCreateMessage", GAME_MEMBER(MotherShip_SendCreateMessage)},
    {EXE_ROW(fn::ships::read_mothership_create), "auto_ships", "read_mothership_create", GAME_MEMBER(read_mothership_create)},
    {EXE_ROW(fn::ships::UnitMessage_AddHullTorque_ConstructFromStream), "auto_ships", "UnitMessage_AddHullTorque_ConstructFromStream", GAME_MEMBER(UnitMessage_AddHullTorque_ConstructFromStream)},
    {EXE_ROW(fn::entity::property), "auto_ships", "Unit_GetPropertyReconLevel", GAME_MEMBER(Unit_GetPropertyReconLevel)},
    {EXE_ROW(fn::ships::AttributionRef_Assign), "auto_ships", "AttributionRef_Assign", GAME_MEMBER(AttributionRef_Assign)},
    {EXE_ROW(fn::other::BSP_List_Clear_0077d930), "auto_ships", "List_Clear", GAME_MEMBER(List_Clear)},
};
extern "C" const x32::Fn k3a_00779BB0 = GAME_MEMBER(Unit_GetPropertyReconLevel); extern "C" void k3_00779BB0(x32::Cpu& c) { k3a_00779BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077D930 = GAME_MEMBER(List_Clear); extern "C" void k3_0077D930(x32::Cpu& c) { k3a_0077D930(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
