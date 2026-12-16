// xmission7211b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission7211b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission7211b0e {
namespace {
// 7211B0
void CommandTargetDescriptor_Read(CommandTargetDescriptor* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedDword(bitCursor, self, 5);
    auto* object = &self->field_4;
    exe::BitCursor_ReadBoolean(bitCursor, object);
    if (object->field_0 != 0) exe::BitCursor_ReadWordBits(bitCursor, advance(&self->field_4, 2), 13);
    auto* object2 = &self->field_8;
    exe::BitCursor_ReadBoolean(bitCursor, object2);
    if (object2->field_0 != 0) {
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_C, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_C.y, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_C.z, 0, 1, 0x7f7fffff, 32);
    }
}

// 721280
// to polish: 2 places without a name
CommandControllerStateMessage* CommandControllerStateMessage_Build(CommandControllerStateMessage* self, Object_5* controller) {
    self->field_0 = kTable_SessionMessage;
    self->field_4.field_0 = controller->field_3C;
    at<u8>(&self->field_4, 1) = controller->field_3D;
    self->field_8.classOrdinal00 = controller->field_1CC;
    at<s32>(&self->field_8.field_4, 0) = controller->field_30;
    exe::CommandTargetDescriptor_Build(&self->field_8.field_8, controller->field_54, &controller->field_58);
    exe::CommandTargetDescriptor_Build(&self->field_28, controller->field_188, &controller->field_18C);
    return self;
}

// 7212E0
// to polish: 4 places without a name
void CommandControllerStateMessage_WriteBody(CommandControllerStateMessage* self, BitCursor* out) {
    exe::BitCursor_WriteBoolean(out, self->field_4.field_0);
    exe::BitCursor_WriteBoolean(out, at<u8>(&self->field_4, 1));
    exe::BitCursor_WriteUnsignedDwordBits(out, self->field_8.classOrdinal00, 9);
    exe::BitCursor_WriteUnsignedDwordBits(out, at<s32>(&self->field_8.field_4, 0), 2);
    if (at<s32>(&self->field_8.field_4, 0) != 0) {
        exe::CommandTargetDescriptor_Write(&self->field_8.field_8, out);
        if (at<s32>(&self->field_8.field_4, 0) != 1) exe::CommandTargetDescriptor_Write(&self->field_28, out);
    }
}

// 721340
// to polish: 3 places without a name
void CommandControllerStateMessage_ReadBody(CommandControllerStateMessage* self, s32 arg1) {
    CommandTargetDescriptor commandTargetDescriptor{};
    commandTargetDescriptor.classOrdinal00 = arg1;
    const s32 classOrdinal00 = commandTargetDescriptor.classOrdinal00;
    BitCursor* bitCursor = pointer<BitCursor>(classOrdinal00 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_4);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_4, 1));
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_8, 9);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &commandTargetDescriptor, 2);
    const s32 classOrdinal002 = commandTargetDescriptor.classOrdinal00;
    at<s32>(&self->field_8.field_4, 0) = classOrdinal002;
    if (classOrdinal002 != 0) {
        exe::CommandTargetDescriptor_Read(&self->field_8.field_8, classOrdinal00);
        if (at<s32>(&self->field_8.field_4, 0) != 1) exe::CommandTargetDescriptor_Read(&self->field_28, classOrdinal00);
    }
}

// 7216D0
Object_8* GameUnitMessage_CommandFromOrdinal(GameUnitMessage* self) {
    const s32 value_21 = self->field_21;
    if (u8(value_21) != 255) {
        auto* object_7 = g_E19A70.get();
        const s32 value = u8(value_21);
        while (object_7) {
            auto* child_8 = object_7->field_8.get();
            if (value == child_8->field_4) return child_8;
            object_7 = object_7->field_4.get();
        }
    }
    return nullptr;
}

// 721760
CommandRecord* CommandRecord_Build(CommandRecord* self, Object_10* object, Vec3* to, float x3) {
    at<u16>(self, 0) = 0;
    self->field_1 = 1;
    self->field_8 = to->x;
    self->field_C = to->y;
    self->field_10 = to->z;
    self->field_4.address = addressOf(object);
    if (object) {
        self->field_0 = 1;
        self->field_2 = object->field_174;
        self->field_14 = x3;
        return self;
    }
    self->field_0 = addressOf(object);
    self->field_2 = addressOf(object);
    self->field_14 = x3;
    return self;
}

// 7217C0
// to polish: 4 places without a name
CommandTarget* CommandTargetDescriptor_ToTarget(CommandTargetDescriptor* self, CommandTarget* commandTarget) {
    if (self->field_4.field_0 != 0) {
        const s32 value = at<u16>(&self->field_4, 2);
        Object_12* object_12{};
        s32 value2{};
        if (value >= g_F89A10) {
            value2 = value - g_F89A60;
            object_12 = g_F89AA8.get();
        }
        else {
            value2 = value - g_F89A0C;
            object_12 = g_F89A54.get();
        }
        Object_10* object = pointer<Object_10>(at<s32>(object_12, value2 * 16 + 12));
        if (self->field_8.field_0 == 0) {
            exe::CommandTarget_FromEntity(commandTarget, object, 0);
            return commandTarget;
        }
        exe::CommandRecord_Build(commandTarget, object, &self->field_C, 0);
        return commandTarget;
    }
    if (self->field_8.field_0 == 0) {
        commandTarget->place = g_F87574;
        commandTarget->field_C = g_F87578;
        commandTarget->field_10 = g_F8757C;
        commandTarget->isUnit = 0;
    }
    else {
        commandTarget->isUnit = 0;
        part<u8>(commandTarget->isUnit, 1) = 1;
        commandTarget->place = self->field_C.x;
        commandTarget->field_C = self->field_C.y;
        commandTarget->field_10 = self->field_C.z;
    }
    commandTarget->unit = 0;
    part<u8>(commandTarget->isUnit, 0) = 0;
    commandTarget->unitId = 0;
    commandTarget->radius = 0.0f;
    return commandTarget;
}

// 721890
// to polish: 5 places without a name, block left with break
void CommandControllerStateMessage_Apply_721890(CommandControllerStateMessage* self, WeaponDirector* weaponDirector) {
    CommandTarget commandTarget{};
    do {
        if (at<s32>(&self->field_8.field_4, 0) == 0) {
            exe::WeaponDirector_ClearAllCommandSlots(weaponDirector);
        }
        else {
            exe::WeaponDirector_ClearAllCommandSlots(weaponDirector);
            auto* object_7 = g_E19A70.get();
            bool leave = false;
            Object_8* child_8{};
            if (object_7) {
                const s32 value = at<s32>(&self->field_8.field_8, 0);
                do {
                    child_8 = object_7->field_8.get();
                    if (value == child_8->field_4) {
                        leave = true;
                        break;
                    }
                    object_7 = object_7->field_4.get();
                } while (object_7);
            }
            if (!leave) child_8 = nullptr;
            s32* p = pointer<s32>(weaponDirector->table + 96);
            auto* toTarget = exe::CommandTargetDescriptor_ToTarget(&self->field_8.field_8, &commandTarget);
            call(u32(*p), weaponDirector, {child_8, toTarget});
            if (at<s32>(&self->field_8.field_4, 0) == 2) {
                auto* object_72 = g_E19A70.get();
                Object_8* child_82{};
                if (!object_72) {
                    child_82 = nullptr;
                }
                else {
                    const s32 classOrdinal00 = self->field_28.classOrdinal00;
                    bool leave2 = false;
                    do {
                        child_82 = object_72->field_8.get();
                        if (classOrdinal00 == child_82->field_4) {
                            leave2 = true;
                            break;
                        }
                        object_72 = object_72->field_4.get();
                    } while (object_72);
                    if (leave2) {
                        exe::WeaponDirector_SetOverrideCommand(weaponDirector, child_82, exe::CommandTargetDescriptor_ToTarget(&self->field_28, &commandTarget));
                        break;
                    }
                    child_82 = nullptr;
                }
                exe::WeaponDirector_SetOverrideCommand(weaponDirector, child_82, exe::CommandTargetDescriptor_ToTarget(&self->field_28, &commandTarget));
            }
        }
    } while (false);
    callVirtual(weaponDirector, 25 /* StoreFirePermission */, {self->field_4.field_0});
    callVirtual(weaponDirector, 26 /* StoreMovePermission */, {at<u8>(&self->field_4, 1)});
    exe::WeaponDirector_SetFlags1CC(weaponDirector, self->field_8.classOrdinal00);
}

// 721970
void CommandControllerStateMessage_Apply_721970(SessionMessage* self, WeaponDirector* weaponDirector) {
    exe::CommandControllerStateMessage_Apply(self, weaponDirector);
}

// 7219C0
s32 CommandControllerSnapshotMessage_Apply(WeaponDirectorStateMessage* self, WeaponDirector* d) {
    exe::CommandControllerStateMessage_Apply(self, d);
    const s32 value_43 = self->field_43;
    const s32 value_42 = self->field_42;
    const s32 value_41 = self->field_41;
    d->field_220 = self->field_40;
    d->field_221 = u8(value_41);
    d->field_222 = u8(value_42);
    d->field_223 = u8(value_43);
    const s32 value_46 = self->field_46;
    const s32 value_45 = self->field_45;
    d->field_240 = self->field_44;
    d->field_241 = u8(value_45);
    d->field_242 = u8(value_46);
    const s32 value_47 = self->field_47;
    const float x_48 = self->field_48;
    const float x_4C = self->field_4C;
    d->field_243 = u8(value_47);
    d->field_244 = x_48;
    d->field_248 = x_4C;
    return value_47;
}

// 730B50
void ShotCommandBase_StoreVtable(ShotCommandBase* self) {
    self->field_0 = kTable_ShotCommandBase;
}

// 7340A0
void MissionCountdown_Stop(MissionCountdown* self, float* to) {
    if (to) {
        float x = self->field_44 - (g_F876A4 - self->field_48);
        if (0.0f > x) x = 0.0f;
        *to = x;
    }
    exe::function_5BCAB0(g_E198C4->field_58);
    auto* string = &self->field_4C;
    self->field_3C = 0;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    auto* luaVariantVector_54 = self->luaVariantVector_54.get();
    if (luaVariantVector_54) {
        exe::LuaVariantVector_Resize(luaVariantVector_54, 0);
        exe::free(luaVariantVector_54->data);
        exe::free_BF65AC(luaVariantVector_54);
        self->luaVariantVector_54.address = 0;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_CommandTargetDescriptor_Read), "auto_mission", "CommandTargetDescriptor_Read", GAME_MEMBER(CommandTargetDescriptor_Read)},
    {EXE_ROW(fn::director::buildBase), "auto_mission", "CommandControllerStateMessage_Build", GAME_MEMBER(CommandControllerStateMessage_Build)},
    {EXE_ROW(fn::other::BSP_CommandControllerStateMessage_WriteBody), "auto_mission", "CommandControllerStateMessage_WriteBody", GAME_MEMBER(CommandControllerStateMessage_WriteBody)},
    {EXE_ROW(fn::other::BSP_CommandControllerStateMessage_ReadBody), "auto_mission", "CommandControllerStateMessage_ReadBody", GAME_MEMBER(CommandControllerStateMessage_ReadBody)},
    {EXE_ROW(fn::other::BSP_GameUnitMessage_CommandFromOrdinal), "auto_mission", "GameUnitMessage_CommandFromOrdinal", GAME_MEMBER(GameUnitMessage_CommandFromOrdinal)},
    {EXE_ROW(fn::other::BSP_CommandRecord_Build), "auto_mission", "CommandRecord_Build", GAME_MEMBER(CommandRecord_Build)},
    {EXE_ROW(fn::ai::BSP_CommandTargetDescriptor_ToTarget), "auto_mission", "CommandTargetDescriptor_ToTarget", GAME_MEMBER(CommandTargetDescriptor_ToTarget)},
    {EXE_ROW(fn::director::applyBase), "auto_mission", "CommandControllerStateMessage_Apply_721890", GAME_MEMBER(CommandControllerStateMessage_Apply_721890)},
    {EXE_ROW(fn::mission::CommandControllerStateMessage_Apply_721970), "auto_mission", "CommandControllerStateMessage_Apply_721970", GAME_MEMBER(CommandControllerStateMessage_Apply_721970)},
    {EXE_ROW(fn::mission::CommandControllerSnapshotMessage_Apply), "auto_mission", "CommandControllerSnapshotMessage_Apply", GAME_MEMBER(CommandControllerSnapshotMessage_Apply)},
    {EXE_ROW(fn::mission::ShotCommandBase_StoreVtable), "auto_mission", "ShotCommandBase_StoreVtable", GAME_MEMBER(ShotCommandBase_StoreVtable)},
    {EXE_ROW(fn::missionCountdown::stop), "auto_mission", "MissionCountdown_Stop", GAME_MEMBER(MissionCountdown_Stop)},
};
extern "C" const x32::Fn k3a_007211B0 = GAME_MEMBER(CommandTargetDescriptor_Read); extern "C" void k3_007211B0(x32::Cpu& c) { k3a_007211B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721280 = GAME_MEMBER(CommandControllerStateMessage_Build); extern "C" void k3_00721280(x32::Cpu& c) { k3a_00721280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007212E0 = GAME_MEMBER(CommandControllerStateMessage_WriteBody); extern "C" void k3_007212E0(x32::Cpu& c) { k3a_007212E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721340 = GAME_MEMBER(CommandControllerStateMessage_ReadBody); extern "C" void k3_00721340(x32::Cpu& c) { k3a_00721340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007217C0 = GAME_MEMBER(CommandTargetDescriptor_ToTarget); extern "C" void k3_007217C0(x32::Cpu& c) { k3a_007217C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721890 = GAME_MEMBER(CommandControllerStateMessage_Apply_721890); extern "C" void k3_00721890(x32::Cpu& c) { k3a_00721890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007340A0 = GAME_MEMBER(MissionCountdown_Stop); extern "C" void k3_007340A0(x32::Cpu& c) { k3a_007340A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007216D0 = GAME_MEMBER(GameUnitMessage_CommandFromOrdinal); extern "C" void k3_007216D0(x32::Cpu& c) { k3a_007216D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721760 = GAME_MEMBER(CommandRecord_Build); extern "C" void k3_00721760(x32::Cpu& c) { k3a_00721760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
