// xnetwork7bd240e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7bd240e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork7bd240e {
namespace {
// 7BDD30
// to polish: 10 places without a name, block left with break
SessionMessage* SessionMessage_PLANE_SYNC_Construct(SessionMessage* self, Plane* plane, Object_10* object, s32 arg3, s32 arg4, Matrix* matrix, Object_8* object2, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25) {
    Object_11& local = argumentObject<Object_11>(7);
    exe::SessionMessage_ConstructBase(self, 193);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 0;
    self->vtable = kText__1v;
    self->direction.address = addressOf(object);
    at<s32>(&self->entries, 24) = 0;
    at<s32>(&self->entries, 28) = 0;
    at<s32>(&self->entries, 32) = 0;
    self->entries.field_28 = 0.0f;
    self->entries.field_2C = 0.0f;
    at<float>(&self->entries, 36) = 1.0f;
    auto* planeStateRecord = &self->field_50;
    planeStateRecord->field_26 = 0;
    planeStateRecord->field_25 = 0;
    planeStateRecord->field_24 = 0;
    planeStateRecord->field_2C = 0.0f;
    planeStateRecord->field_28 = 0.0f;
    self->field_9C = u8(arg4);
    self->field_90 = arg3;
    self->field_98 = plane->networkId;
    s32 value{};
    if (arg3 >= 1) {
        if (plane->wingman == 0) {
            const s32 result = callVirtual<s32>(plane, 87);
            value = (u8(u8(result) - g_F87151) != 0 ? 40 : 0) + 40;
        }
        else {
            value = 100;
        }
    }
    else {
        value = g_E188A8->field_1FE4 != 2 ? 5 : 0;
    }
    Object_10* direction{};
    bool leave{};
    do {
        leave = false;
        if (self->field_90 < 1) {
            direction = self->direction.get();
            if (direction->field_34 > 0) break;
        }
        direction = self->direction.get();
        if (g_F876B0 - direction->field_38 <= value) leave = true;
    } while (false);
    if (!leave) {
        self->field_4 = 1;
        direction->field_38 = g_F876B0;
    }
    object->field_34 = arg3;
    self->field_9D.field_0 = 0;
    if (self->field_90 == 0 && local.field_40 != 0) {
        const s32 value_30 = object->field_30;
        if (value_30 <= 0) {
            self->field_9D.field_0 = 1;
        }
        else {
            object->field_30 = value_30 - 1;
        }
    }
    else {
        object->field_30 = 3;
    }
    auto* planeStateRecord2 = &self->entries;
    exe::Matrix_ExtractNormalizedBasisAngles(matrix, planeStateRecord2, &planeStateRecord2->field_4, &planeStateRecord2->field_8);
    self->entries.field_C = matrix->place;
    self->entries.field_10 = matrix->field_34;
    at<float>(&self->entries, 20) = matrix->field_38;
    at<s32>(&self->entries, 24) = object2->field_0;
    at<s32>(&self->entries, 28) = object2->field_4;
    at<s32>(&self->entries, 32) = object2->field_8;
    at<s32>(&self->entries, 36) = object2->field_C;
    self->entries.field_28 = floatOf(object2->field_10);
    self->entries.field_2C = floatOf(object2->field_14);
    exe::PlaneStateRecord_Copy(planeStateRecord, &local);
    const s32 value_3C = local.field_3C;
    const s32 value_44 = local.field_44;
    at<u8>(&self->field_9D, 2) = local.field_48;
    const s32 value_90 = self->field_90;
    self->field_8C = u8(value_3C);
    self->field_9D.field_1 = u8(value_44);
    if (value_90 < 2) {
        self->field_94 = 0;
        return self;
    }
    if (value_90 >= 4) {
        self->field_94 = (value_90 >= 6) + 2;
        return self;
    }
    self->field_94 = 1;
    return self;
}

// 7C8A80
// to polish: 34 places without a name, block left with break, long
void SessionMessage_PLANE_SYNC_Read(SessionMessage* self, s32 arg1) {
    struct { Object_3 part; u8 rest[2]; } local2_{};
    Object_3& local2 = local2_.part;
    at<s32>(&local2, 0) = arg1;
    const s32 value = at<s32>(&local2, 0);
    exe::SessionMessage_ReadExtendedHeader(self, value);
    auto* object = advance(&self->field_9D, 3);
    BitCursor* bitCursor = pointer<BitCursor>(value + 4);
    auto* object2 = &self->field_9D;
    object2->field_0 = 0;
    exe::BitCursor_ReadBoolean(bitCursor, object);
    if (object->field_0 == 0) {
        self->field_94 = 0;
    }
    else {
        auto* p = &self->field_94;
        exe::BitCursor_ReadUnsignedDword(bitCursor, p, 2);
        if (*p == 0) exe::BitCursor_ReadBoolean(bitCursor, object2);
    }
    if (object2->field_0 == 0) {
        const s32 value2 = self->field_94 * 3;
        const s32 value3 = 22 - value2;
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries.field_C, 0, 1, s32(floatBits(2.4e+04f)), value3);
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries.field_10, 0, 0, 2048.0f, 20 - value2);
        self->entries.field_10 -= 1.5e+02f;
        exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->entries, 20), 0, 1, s32(floatBits(2.4e+04f)), value3);
        auto* object3 = as<Object_3>(&self->field_A5.field_1);
        const s32 value4 = (7 - self->field_94) * 2;
        exe::BitCursor_ReadBoolean(bitCursor, object3);
        if (object3->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries, 0, 1, 0x40490fdb, value4);
        auto* object4 = advance(&self->field_A5, 2);
        exe::BitCursor_ReadBoolean(bitCursor, object4);
        if (object4->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries.field_4, 0, 1, 0x40490fdb, value4);
        auto* object5 = advance(&self->field_A5, 3);
        exe::BitCursor_ReadBoolean(bitCursor, object5);
        if (object5->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries.field_8, 0, 1, 0x40490fdb, value4);
    }
    Object_14 local{};
    do {
        PlaneStateRecord* planeStateRecord{};
        s32 value5{};
        s32 value6{};
        if (at<u8>(&self->field_9D, 3) == 0) {
            self->field_50.field_26 = 0;
            exe::BitCursor_ReadBoolean(bitCursor, &local2);
            s32 value7{};
            PlaneStateRecord* planeStateRecord2{};
            s32 value8{};
            if (local2.field_0 == 0) {
                planeStateRecord2 = &self->field_50;
                value7 = floatBits(1024.0f);
                value8 = 16;
            }
            else {
                planeStateRecord2 = &self->field_50;
                value7 = floatBits(6e+01f);
                value8 = 10;
            }
            exe::BitCursor_ReadNumericFloat(bitCursor, planeStateRecord2, 0, 1, value7, value8);
            exe::BitCursor_ReadBoolean(bitCursor, &local2);
            s32 value9{};
            s32 value10{};
            PlaneStateRecord* planeStateRecord3{};
            if (local2.field_0 == 0) {
                planeStateRecord3 = as<PlaneStateRecord>(&self->field_50.field_4);
                value10 = floatBits(1024.0f);
                value9 = 16;
            }
            else {
                planeStateRecord3 = as<PlaneStateRecord>(&self->field_50.field_4);
                value10 = floatBits(6e+01f);
                value9 = 10;
            }
            exe::BitCursor_ReadNumericFloat(bitCursor, planeStateRecord3, 0, 1, value10, value9);
            exe::BitCursor_ReadBoolean(bitCursor, &local2);
            s32 value11{};
            PlaneStateRecord* planeStateRecord4{};
            s32 value12{};
            if (local2.field_0 == 0) {
                planeStateRecord4 = as<PlaneStateRecord>(&self->field_50.field_8);
                value11 = floatBits(1024.0f);
                value12 = 16;
            }
            else {
                planeStateRecord4 = as<PlaneStateRecord>(&self->field_50.field_8);
                value11 = floatBits(6e+01f);
                value12 = 10;
            }
            exe::BitCursor_ReadNumericFloat(bitCursor, planeStateRecord4, 0, 1, value11, value12);
            exe::BitCursor_ReadBoolean(bitCursor, &local2);
            s32 value13{};
            s32 value14{};
            PlaneStateRecord* planeStateRecord5{};
            if (local2.field_0 == 0) {
                planeStateRecord5 = advance(&self->field_50, 24);
                value14 = floatBits(6.0f);
                value13 = 18;
            }
            else {
                planeStateRecord5 = advance(&self->field_50, 24);
                value14 = 0x3f000000;
                value13 = 14;
            }
            exe::BitCursor_ReadNumericFloat(bitCursor, planeStateRecord5, 0, 1, value14, value13);
            exe::BitCursor_ReadBoolean(bitCursor, &local2);
            s32 value15{};
            PlaneStateRecord* planeStateRecord6{};
            s32 value16{};
            if (local2.field_0 == 0) {
                planeStateRecord6 = advance(&self->field_50, 28);
                value15 = floatBits(6.0f);
                value16 = 18;
            }
            else {
                planeStateRecord6 = advance(&self->field_50, 28);
                value15 = 0x3f000000;
                value16 = 14;
            }
            exe::BitCursor_ReadNumericFloat(bitCursor, planeStateRecord6, 0, 1, value15, value16);
            exe::BitCursor_ReadBoolean(bitCursor, &local2);
            if (local2.field_0 == 0) {
                planeStateRecord = advance(&self->field_50, 32);
                value5 = floatBits(6.0f);
                value6 = 18;
            }
            else {
                planeStateRecord = advance(&self->field_50, 32);
                value5 = 0x3f000000;
                value6 = 14;
            }
        }
        else {
            if (self->field_9D.field_0 != 0) break;
            const s32 value_94 = self->field_94;
            const s32 value17 = (8 - value_94) * 2;
            const s32 value18 = (9 - value_94) * 2;
            self->field_50.field_26 = 1;
            exe::BitCursor_ReadBoolean(bitCursor, &local.field_3);
            if (local.field_3.field_0 == 0) {
                exe::BitCursor_ReadBoolean(bitCursor, &self->field_A9);
                if (self->field_A9.field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_50.field_C, 0, 1, 1e+02f, value17);
                exe::BitCursor_ReadBoolean(bitCursor, &self->field_A9.field_1);
                if (self->field_A9.field_1 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_50.field_10, 0, 1, 1e+02f, value17);
            }
            else {
                self->field_A9.field_1 = 1;
                self->field_A9.field_0 = 1;
                self->field_50.field_10 = 0.0f;
                self->field_50.field_C = 0.0f;
            }
            auto* object6 = advance(&self->field_A9, 2);
            exe::BitCursor_ReadBoolean(bitCursor, object6);
            if (object6->field_0 != 0) {
                auto* planeStateRecord7 = advance(&self->field_50, 20);
                exe::BitCursor_ReadNumericFloat(bitCursor, planeStateRecord7, 0, 0, 1024.0f, value18);
                planeStateRecord7->field_0 -= 8e+01f;
            }
            auto* object7 = advance(&self->field_A9, 3);
            value6 = 15 - self->field_94 * 2;
            exe::BitCursor_ReadBoolean(bitCursor, object7);
            if (object7->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->field_50, 24), 0, 1, 8.0f, value6);
            auto* object8 = &self->field_AD;
            exe::BitCursor_ReadBoolean(bitCursor, object8);
            if (object8->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->field_50, 28), 0, 1, 8.0f, value6);
            auto* object9 = as<Object_3>(&self->field_AD.field_1);
            exe::BitCursor_ReadBoolean(bitCursor, object9);
            if (object9->field_0 == 0) break;
            planeStateRecord = advance(&self->field_50, 32);
            value5 = floatBits(8.0f);
        }
        exe::BitCursor_ReadNumericFloat(bitCursor, planeStateRecord, 0, 1, value5, value6);
    } while (false);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_9D, 2));
    if (self->field_9D.field_0 == 0) {
        auto* object10 = &self->field_A1;
        exe::BitCursor_ReadBoolean(bitCursor, object10);
        if (object10->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries.field_24, 1, 0, 1.0f, 7);
        auto* object11 = advance(&self->field_A1, 2);
        exe::BitCursor_ReadBoolean(bitCursor, object11);
        if (object11->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->entries, 24), 1, 1, 1.0f, 8);
        auto* object12 = &self->field_A5;
        exe::BitCursor_ReadBoolean(bitCursor, object12);
        if (object12->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->entries, 32), 1, 1, 1.0f, 8);
        auto* object13 = advance(&self->field_A1, 3);
        exe::BitCursor_ReadBoolean(bitCursor, object13);
        if (object13->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->entries, 28), 1, 1, 1.0f, 8);
        auto* object14 = as<Object_3>(&self->field_A1.field_1);
        exe::BitCursor_ReadBoolean(bitCursor, object14);
        if (object14->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries.field_28, 1, 0, 1.0f, 7);
        exe::BitCursor_ReadBoolean(bitCursor, advance(&self->entries, 46));
        exe::BitCursor_ReadBoolean(bitCursor, &self->field_50.field_25);
        exe::BitCursor_ReadBoolean(bitCursor, &self->field_50.field_24);
    }
    if (at<u8>(&self->field_9D, 3) == 0) {
        auto* p2 = &self->field_8C;
        exe::BitCursor_ReadUnsignedByte(bitCursor, p2, 3);
        exe::BitCursor_ReadBoolean(bitCursor, &self->field_9D.field_1);
        if (*p2 == 4) {
            auto* singleton = exe::GameTuning_GetSingleton(0);
            exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_50.field_28, 0, 0, singleton->field_51C, 10);
            self->field_50.field_2C = 0.0f;
            at<float>(self, 128) = g_F87574;
            at<float>(self, 132) = g_F87578;
            at<float>(self, 136) = g_F8757C;
            return;
        }
    }
    else {
        self->field_8C = 7;
        self->field_9D.field_1 = 0;
    }
    self->field_50.field_28 = 0.0f;
    self->field_50.field_2C = 0.0f;
    at<float>(self, 128) = g_F87574;
    at<float>(self, 132) = g_F87578;
    at<float>(self, 136) = g_F8757C;
}

// 7EDB80
SessionMessage* SessionMessage_PLANESQUADRON_CREATE_ConstructForRead(SessionMessage* self) {
    exe::NetEntityCreateMessage_ConstructForRead(self);
    self->vtable = kTable_SessionMessage;
    s32 allocate2 = addressOf(allocate(64u));
    if (allocate2 == 0) {
        allocate2 = 0;
    }
    else {
        pointer<Object_17>(allocate2)->field_0 = kTable_SessionMessage_;
        exe::CommandTargetDescriptor_Init(allocate2 + 16);
        exe::CommandTargetDescriptor_Init(allocate2 + 40);
        pointer<Object_17>(allocate2)->field_0 = kTable_SessionMessage__;
    }
    self->field_118 = allocate2;
    part<u8>(self->field_124, 0) = 1;
    return self;
}

// 7EDC10
void SessionMessage_PLANESQUADRON_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage;
    exe::free(self->field_118);
    exe::NetEntityCreateMessage_Destruct(self);
}

// 7EDEB0
SessionMessage* SessionMessage_ENTITY_RELOCATE_ConstructHeading(SessionMessage* self, float x1, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 151);
    self->name = 0;
    self->field_1A = 0;
    part<u8>(self->direction, 0) = 0;
    part<u8>(self->entries.field_0, 1) = 0;
    self->entries.field_8 = floatOf(arg2);
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage___;
    part<u8>(self->entries.field_0, 0) = 1;
    self->entries.field_4 = x1;
    return self;
}

// 7EDF00
SessionMessage* SessionMessage_ENTITY_RELOCATE_ConstructPosition(SessionMessage* self, Vec3* to, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 151);
    self->name = 0;
    self->field_1A = 0;
    part<u8>(self->direction, 0) = 0;
    part<u8>(self->entries.field_0, 0) = 0;
    self->entries.field_8 = floatOf(arg2);
    self->vtable = kTable_SessionMessage___;
    self->field_4 = 1;
    part<u8>(self->entries.field_0, 1) = 1;
    self->entries.field_C = to->x;
    self->entries.field_10 = to->y;
    at<float>(&self->entries, 20) = to->z;
    return self;
}

// 7EDF50
SessionMessage* SessionMessage_UNITEXITED_Construct(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 80);
    self->name = 0;
    self->field_1A = 0;
    part<u8>(self->direction, 0) = 0;
    self->entries.field_0 = floatOf(arg1);
    self->field_4 = 1;
    self->vtable = kTable_PlaneSquadron;
    return self;
}

// 7EE080
s32 SessionMessage_PLANESQUADRON_CREATE_IsType(s32 arg1) {
    if (arg1 != 187 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_SessionMessage_PLANE_SYNC_Construct), "auto_network", "SessionMessage_PLANE_SYNC_Construct", GAME_MEMBER(SessionMessage_PLANE_SYNC_Construct)},
    {EXE_ROW(fn::network::SessionMessage_PLANE_SYNC_Read), "auto_network", "SessionMessage_PLANE_SYNC_Read", GAME_MEMBER(SessionMessage_PLANE_SYNC_Read)},
    {EXE_ROW(fn::network::SessionMessage_PLANESQUADRON_CREATE_ConstructFor), "auto_network", "SessionMessage_PLANESQUADRON_CREATE_ConstructForRead", GAME_MEMBER(SessionMessage_PLANESQUADRON_CREATE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_PLANESQUADRON_CREATE_Destruct), "auto_network", "SessionMessage_PLANESQUADRON_CREATE_Destruct", GAME_MEMBER(SessionMessage_PLANESQUADRON_CREATE_Destruct)},
    {EXE_ROW(fn::place::sendHeading), "auto_network", "SessionMessage_ENTITY_RELOCATE_ConstructHeading", GAME_MEMBER(SessionMessage_ENTITY_RELOCATE_ConstructHeading)},
    {EXE_ROW(fn::message::constructPlace), "auto_network", "SessionMessage_ENTITY_RELOCATE_ConstructPosition", GAME_MEMBER(SessionMessage_ENTITY_RELOCATE_ConstructPosition)},
    {EXE_ROW(fn::planes::exitMessage), "auto_network", "SessionMessage_UNITEXITED_Construct", GAME_MEMBER(SessionMessage_UNITEXITED_Construct)},
    {EXE_ROW(fn::network::SessionMessage_PLANESQUADRON_CREATE_IsType), "auto_network", "SessionMessage_PLANESQUADRON_CREATE_IsType", GAME_STDCALL(SessionMessage_PLANESQUADRON_CREATE_IsType)},
};
extern "C" const x32::Fn k3a_007BDD30 = GAME_MEMBER(SessionMessage_PLANE_SYNC_Construct); extern "C" void k3_007BDD30(x32::Cpu& c) { k3a_007BDD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EDEB0 = GAME_MEMBER(SessionMessage_ENTITY_RELOCATE_ConstructHeading); extern "C" void k3_007EDEB0(x32::Cpu& c) { k3a_007EDEB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
