// xplanes7681f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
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
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return nullptr;
        checked::checkIterator(addressOf(child_0) != object->field_4.address);
        if (child_0->field_8 == arg1) {
            checked::checkIterator(addressOf(child_0) != object->field_4.address);
            return &child_0->field_8;
        }
        checked::checkIterator(addressOf(child_0) != object->field_4.address);
        child_0 = child_0->field_0.get();
    }
}

// 798C30
bool function_798C30(s32 value, s32 arg1) {
    return exe::MovieCameraTrack_HasActiveKeyForEntity(u32(value) + 1044u, arg1);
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
    checked::checkIteratorRange(global_F872882, global_F8728C);
    checked::checkIteratorRange(global_F872882, g_F8728C);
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
