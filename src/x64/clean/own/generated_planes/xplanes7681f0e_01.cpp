// xplanes7681f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7681f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xplanes7681f0e {
namespace {
// 7681F0
// to polish: 4 places without a name
void read_plane_create(SessionMessage* self, s32 arg1) {
    Object_2 local2{};
    local2.field_0 = arg1;
    const s32 value_0 = local2.field_0;
    exe::NetEntityCreateMessage_Read(self, value_0);
    BitCursor* bitCursor = pointer<BitCursor>(value_0 + 4);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_110, 12);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_114, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_118, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_11C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_120, 4);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_124, 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_128, 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, advance(&self->field_128, 1), 3);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->field_128, 2));
    exe::BitCursor_ReadBoolean(bitCursor, &local2);
    if (part<u8>(local2.field_0, 0) == 0) {
        at<s32>(self, 300) = -1;
        return;
    }
    s32 local{};
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 8);
    at<s32>(self, 300) = local;
}

// 77C6B0
s32* function_77C6B0(Object_4* self, s32 arg1) {
    auto* child_0 = self->field_2A4.field_4->field_0.get();
    auto* object = &self->field_2A4;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return nullptr;
        if (child_0->field_8 == arg1) return &child_0->field_8;
        child_0 = child_0->field_0.get();
    }
}

// 798C30
bool function_798C30(s32 value, s32 arg1) {
    return exe::MovieCameraTrack_HasActiveKeyForEntity(value + 1044, arg1);
}

// 7B58D0
bool PilotControl_AltLoadoutActive(PilotControl* self) {
    if (self->field_369 != 0 && g_E17BF2 != 0) return true;
    return false;
}

// 7BAA80
PlaneStateRecord* PlaneStateRecord_Copy(PlaneStateRecord* self, Object_9* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_25 = object->field_25;
    self->field_26 = object->field_26;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    return self;
}

// 7BB060
void PlaneClass_ActivateResources(PlaneClassBase* self, s32 arg1) {
    const s32 noseArt_18CC = g_E188A8->noseArt_18CC[8].address;
    bool yes{};
    if (noseArt_18CC >= 0 && noseArt_18CC <= 7) {
        yes = !exe::VehicleClass_IsEnemyOfLocalParty(self->vehicleClass_70);
    }
    else {
        yes = true;
    }
    struct { ScopedByteOverride part; u8 rest[1]; } scopedByteOverride_{};
    ScopedByteOverride& scopedByteOverride = scopedByteOverride_.part;
    const u32 construct = exe::ScopedByteOverride_F8D394_Construct(&scopedByteOverride, !yes);
    const s32 value = u8(arg1) == 0 && yes ? s32(construct & 0xFFFFFF00u) : 1;
    exe::VehicleClass_ActivateModelResourceAndEntries(self, value);
    const s32 value_21C = self->field_21C;
    if (value_21C != 0) exe::WreckClass_GetOrCreateActivated(value_21C + 4);
    exe::ScopedByteOverride_F8D394_Destruct(&scopedByteOverride);
}

// 7C2880
// to polish: block left with break
s32 Plane_SendControlStateMessage(Plane* self, Ref<Object_16>* to, s32 arg2) {
    s32 value{};
    do {
        const u32 value_900 = self->field_900;
        if (value_900 == 7u || value_900 == 6u || value_900 == 4u || value_900 == 5u) {
            auto* to2 = (*to).get();
            const s32 leadingParty = self->leadingParty;
            const s32 value2 = to2 ? to2->field_20 : 8;
            if (leadingParty == value2) {
                value = 1;
                break;
            }
        }
        value = 0;
    } while (false);
    auto* planeFlightController = &self->field_AB0;
    const s32 value3 = exe::function_7D7A80(planeFlightController);
    const u32 value_9002 = self->field_900;
    auto* orCreate = exe::PlaneStateRecord_GetOrCreate(to);
    if (arg2 == 0 && u8(value) != u8(arg2) && orCreate->field_30 == arg2 && orCreate->field_2C == arg2 && value_9002 == 7u && u8(value3) == u8(arg2)) {
        return exe::NetEntityHolder_StampSyncTick(to);
    }
    const s32 value4 = (value_9002 & 0xFFFFFF00u) | self->field_904;
    const s32 value_C8 = (*to)->field_C8;
    const s32 result = exe::function_7D7A80(planeFlightController);
    const u32 value_9003 = self->field_900;
    Object_17 local{};
    exe::PlaneFlightController_WriteStateRecord(planeFlightController, &local);
    void* p = &self->field_9E4;
    void* p2 = &self->field_674;
    auto* orCreate2 = exe::PlaneStateRecord_GetOrCreate(to);
    const s32 value_0 = local.field_0;
    const s32 value_4 = local.field_4;
    const s32 value_8 = local.field_8;
    const s32 value_C = local.field_C;
    const s32 value_10 = local.field_10;
    const s32 value_14 = local.field_14;
    const s32 value_18 = local.field_18;
    const s32 value_1C = local.field_1C;
    const s32 value_20 = local.field_20;
    const s32 value_24 = local.field_24;
    const s32 value_28 = local.field_28;
    const s32 value_2C = local.field_2C;
    const s32 value_30 = local.field_30;
    const s32 value_34 = local.field_34;
    const s32 value_38 = local.field_38;
    SessionMessage sessionMessage{};
    const s32 construct = exe::SessionMessage_PLANE_SYNC_Construct(&sessionMessage, self, orCreate2, arg2, value_C8, p2, p, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_9003, value, value4, result);
    exe::Entity_SendMessageToPeer(self, *to, construct);
    sessionMessage.vtable = kTable_SessionMessageRoot;
    return exe::NetEntityHolder_StampSyncTick(to);
}

// 7C3CB0
void Plane_StepCountdown964(Plane* self, s32 arg1) {
    PointEffect pointEffect{};
    pointEffect.field_0 = floatOf(arg1);
    struct { Object_20 part; u8 rest[60]; } local2_{};
    Object_20& local2 = local2_.part;
    at<double>(&local2, 0) = self->field_964;
    const double interpolateClamped = exe::Math_InterpolateClamped(5.0f, 0, 25.0f, 1.0f, exe::PlaneFlight_ForwardSpeed(&self->field_AB0));
    pointEffect.field_0 = float(at<double>(&local2, 0) - interpolateClamped * pointEffect.field_0);
    self->field_964 = pointEffect.field_0;
    if (!g_E188A8->noseArt_18CC[386] || !(0.0 > pointEffect.field_0)) return;
    if (self->field_900 != 6u) {
        if (!call<bool>(u32(self->wheels->field_38), &self->wheels) || (self->hasAuxiliary != 0 && self->base != 0)) return;
        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self);
        if (!(8.0 > worldPositionRefreshed->field_4)) return;
    }
    auto* result = callVirtual<Object_24*>(g_E188A8->noseArt_18CC[386].get(), 69, {&local2.field_18});
    const u32 value_900 = self->field_900;
    const double value_30 = result->field_30;
    local2.field_0 = float(value_30);
    local2.field_4 = result->field_34;
    const double value_38 = result->field_38;
    local2.field_C = float(value_30);
    local2.field_4 = float(0.0);
    local2.field_8 = float(value_38);
    local2.field_14 = float(value_38);
    local2.field_10 = float(20.0);
    if (value_900 != 6u && exe::World_SegmentBlockedByGround(g_E188A8->noseArt_18CC[64], &local2.field_C, &local2)) return;
    local2.field_4 = float(1.0);
    const double uniformFloatRange = exe::Random_UniformFloatRange(0, s32(floatBits(0.07f)), s32(floatBits(0.18f)));
    Object_19 local{};
    local.field_C = 0;
    self->field_964 = float(uniformFloatRange);
    auto* object_12 = g_E188A8.get();
    const s32 noseArt_18CC = object_12->noseArt_18CC[72].address;
    auto* child_538 = self->field_538.get();
    local.field_8 = 0;
    local.field_4.address = addressOf(&local2);
    local.field_0.address = addressOf(object_12);
    pointEffect.field_0 = floatOf(addressOf(&local));
    local.field_0.address = 0;
    auto* child_218 = child_538->field_218.get();
    if (child_218) {
        local.field_0.address = addressOf(child_218);
        hold(child_218);
    }
    auto* fromPosition = exe::PointEffect_CreateFromPosition(&pointEffect, noseArt_18CC, local.field_0, local.field_4, local.field_8, local.field_C);
    auto* fromPosition2 = (*fromPosition).get();
    exe::RefPtrSlot_Release(&pointEffect);
    fromPosition2->field_9 = 1;
}

// 7C93B0
s32 function_7C93B0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitCopy(arg1, arg2, arg3);
    return (arg2 - arg1 >> 4) * 16 + arg3;
}

// 7C95A0
// to polish: 5 places without a name, block left with break
void Plane_SEntityInitPassCHelper(Plane* self) {
    auto* child_360 = self->field_360.get();
    auto* object = !child_360 ? nullptr : child_360->field_160.get();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    do {
        auto* model_C = object->model_C.get();
        string.length = 0;
        string.characters.address = 0;
        auto* object_12 = g_E188A8.get();
        if (object_12->field_1FE4 == 0) {
            exe::NativeString_Resize(&string, 0, 0);
            auto* characters = string.characters.get();
            if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string.length));
        }
        else {
            const s32 party = self->party;
            if (party > 7) break;
            auto* noseArt_18CC = object_12->noseArt_18CC[party].get();
            auto* texturePathRet = exe::NoseArt_GetTexturePathRet(noseArt_18CC, advance(&string, 8), noseArt_18CC->field_28);
            string.assign(*texturePathRet);
            advance(&string, 8)->destroy();
        }
        if (string.length != 0) {
            auto* result = callVirtual<Object_32*>(g_F8D394.get(), 25, {&string, 0});
            exe::NativeString_Assign(advance(&string, 8), kText_pimpdecal_shfx);
            exe::Model_SetTextureSlotByEffect_Provisional(model_C, advance(&string, 8), result, 0);
            advance(&string, 8)->destroy();
            if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
        }
    } while (false);
    string.destroy();
}

// 7CCA50
void Plane_SendSyncAckBatch() {
    const u32 global_F87288 = g_F87288;
    if (global_F87288 == 0u || s32(g_F8728C - global_F87288) >> 2 == 0) return;
    struct { SessionMessage part; u8 rest[240]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::SessionMessage_ConstructBase(&sessionMessage, 194);
    sessionMessage.field_4 = 0;
    sessionMessage.vtable = kText_v;
    sessionMessage.name = 0;
    exe::Session_SendMessageToSecondaryFirstPeer(&g_E188A8->field_1EF0, &sessionMessage);
    const u32 global_F8728C = g_F8728C;
    u32 global_F872882 = g_F87288;
    if (global_F872882 > global_F8728C) global_F872882 = g_F87288;
    u32 local[2]{};
    exe::function_489370(game::exe::var::data::data_F87284, local, game::exe::var::data::data_F87284, global_F872882, game::exe::var::data::data_F87284, global_F8728C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::read_plane_create), "auto_planes", "read_plane_create", GAME_MEMBER(read_plane_create)},
    {EXE_ROW(fn::planes::fn_77C6B0), "auto_planes", "function_77C6B0", GAME_MEMBER(function_77C6B0)},
    {EXE_ROW(fn::planes::fn_798C30), "auto_planes", "function_798C30", GAME_MEMBER(function_798C30)},
    {EXE_ROW(fn::pilotControl::altLoadoutActive), "auto_planes", "PilotControl_AltLoadoutActive", GAME_MEMBER(PilotControl_AltLoadoutActive)},
    {EXE_ROW(fn::planes::BSP_PlaneStateRecord_Copy), "auto_planes", "PlaneStateRecord_Copy", GAME_MEMBER(PlaneStateRecord_Copy)},
    {EXE_ROW(fn::planes::PlaneClass_ActivateResources), "auto_planes", "PlaneClass_ActivateResources", GAME_MEMBER(PlaneClass_ActivateResources)},
    {EXE_ROW(fn::planes::Plane_SendControlStateMessage), "auto_planes", "Plane_SendControlStateMessage", GAME_MEMBER(Plane_SendControlStateMessage)},
    {EXE_ROW(fn::planes::BSP_Plane_StepCountdown964), "auto_planes", "Plane_StepCountdown964", GAME_MEMBER(Plane_StepCountdown964)},
    {EXE_ROW(fn::planes::fn_7C93B0), "auto_planes", "function_7C93B0", GAME_CDECL(function_7C93B0)},
    {EXE_ROW(fn::planes::paintNoseArt), "auto_planes", "Plane_SEntityInitPassCHelper", GAME_MEMBER(Plane_SEntityInitPassCHelper)},
    {EXE_ROW(fn::planes::BSP_Plane_SendSyncAckBatch), "auto_planes", "Plane_SendSyncAckBatch", GAME_STDCALL(Plane_SendSyncAckBatch)},
};
extern "C" const x32::Fn k3a_0077C6B0 = GAME_MEMBER(function_77C6B0); extern "C" void k3_0077C6B0(x32::Cpu& c) { k3a_0077C6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00798C30 = GAME_MEMBER(function_798C30); extern "C" void k3_00798C30(x32::Cpu& c) { k3a_00798C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C93B0 = GAME_CDECL(function_7C93B0); extern "C" void k3_007C93B0(x32::Cpu& c) { k3a_007C93B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CCA50 = GAME_STDCALL(Plane_SendSyncAckBatch); extern "C" void k3_007CCA50(x32::Cpu& c) { k3a_007CCA50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B58D0 = GAME_MEMBER(PilotControl_AltLoadoutActive); extern "C" void k3_007B58D0(x32::Cpu& c) { k3a_007B58D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BAA80 = GAME_MEMBER(PlaneStateRecord_Copy); extern "C" void k3_007BAA80(x32::Cpu& c) { k3a_007BAA80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
