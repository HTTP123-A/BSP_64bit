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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_7C3CB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    word5C = esi;
    esi = ecx;
    fpu.push(memory<float>(esi + 0x964));
    word60 = edi;
    ecx = esi + 0xAB0;
    memory<double>(entry - 0x58) = fpu.pop();
    enter(c, entry - 0x60, game::exe::fn::planes::forwardSpeed, game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0x1C);  // PlaneFlight_ForwardSpeed
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE89CC));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    part<float>(word74, 0) = float(fpu.pop());
    enter(c, entry - 0x74, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0x47);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    fpu[0] = fpu.sub(memory<double>(entry - 0x58), fpu[0]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    memory<float>(esi + 0x964) = float(fpu.pop());
    eax = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + 0x1ED4);
    if (eax == 0) goto at7C3E96;
    x0 = {};
    if (!(x0.f[0] > part<float>(arg1, 0))) goto at7C3E96;
    edi = 6;
    if (memory<u32>(esi + 0x900) == edi) goto at7C3D83;
    edx = memory<u32>(esi + 0x72C);
    eax = memory<u32>(edx + 0x38);
    ecx = esi + 0x72C;
    enter(c, entry - 0x60, eax, game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0x9C);
    if (u8(eax) == 0) goto at7C3E96;
    if (memory<u8>(esi + 0xBF8) == 0) goto at7C3D6A;
    if (memory<u32>(esi + 0xBF4) != 0) goto at7C3E96;
at7C3D6A:
    ecx = esi;
    enter(c, entry - 0x60, game::exe::fn::entity::worldPosition, game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0xC1);  // EntityPose_GetWorldPositionRefreshed
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3918); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(eax + 4))) goto at7C3E96;
at7C3D83:
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x1ED4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x114);
    eax = entry - 0x40;
    word64 = eax;
    enter(c, entry - 0x64, edx, game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0xEE);
    { const u32 left = memory<u32>(esi + 0x900), right = edi, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(eax + 0x30); x0 = {}; x0.u[0] = bits; }
    word58 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0x34); x1 = {}; x1.u[0] = bits; }
    word54 = x1.u[0];
    { const u32 bits = memory<u32>(eax + 0x38); x1 = {}; x1.u[0] = bits; }
    word4C = x0.u[0];
    x0 = {};
    word54 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3930); x0 = {}; x0.u[0] = bits; }
    word50 = x1.u[0];
    word44 = x1.u[0];
    word48 = x0.u[0];
    if (zero) goto at7C3E0D;
    edx = memory<u32>(game::exe::var::theGame);
    eax = entry - 0x58;
    word64 = eax;
    ecx = entry - 0x4C;
    word68 = ecx;
    ecx = memory<u32>(edx + 0x19CC);
    enter(c, entry - 0x68, game::exe::fn::planes::groundBetween, game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0x155);  // World_SegmentBlockedByGround
    if (u8(eax) != 0) goto at7C3E96;
at7C3E0D:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE8198));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    part<float>(word64, 0) = float(fpu.pop());
    ecx = 0;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CED070));
    word54 = x0.u[0];
    part<float>(word68, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::random::between, game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0x188);  // Random_UniformFloatRange
    word64 = 0;
    memory<float>(esi + 0x964) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(ecx + 0x19EC);
    esi = memory<u32>(esi + 0x538);
    word68 = 0;
    eax = entry - 0x58;
    word6C = eax;
    word70 = ecx;
    arg1 = (entry - 0x70);
    ecx = (entry - 0x70);
    memory<u32>(ecx) = 0;
    eax = memory<u32>(esi + 0x218);
    if (eax == 0) goto at7C3E7C;
    memory<u32>(ecx) = eax;
    eax += 4;
    word74 = eax;
    enter(c, entry - 0x74, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0x1CC);
at7C3E7C:
    edx = edi;
    ecx = entry + 4;
    enter(c, entry - 0x70, game::exe::fn::effect::startAtPlace, game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0x1D7);  // PointEffect_CreateFromPosition
    esi = memory<u32>(eax);
    ecx = entry + 4;
    enter(c, entry - 0x60, game::exe::fn::planes::releaseEffect, game::exe::fn::planes::BSP_Plane_StepCountdown964 + 0x1E2);  // RefPtrSlot_Release
    memory<u8>(esi + 9) = u8(1);
at7C3E96:
    edi = word60;
    esi = word5C;
    c.esp = entry + 8; return;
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
    {EXE_ROW(fn::planes::Plane_SendControlStateMessage), "auto_planes", "Plane_SendControlStateMessage", GAME_MEMBER(Plane_SendControlStateMessage)},
    {EXE_ROW(fn::planes::BSP_Plane_StepCountdown964), "auto_planes", "Plane_StepCountdown964", enter_7C3CB0},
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
