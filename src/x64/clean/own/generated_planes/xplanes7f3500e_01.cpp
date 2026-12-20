// xplanes7f3500e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes7f3500e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xplanes7f3500e {
namespace {
// 7F3500
Object_3* PlaneSquadron_CloneFrom(SessionMessage* self) {
    auto* new_ = exe::operator_new(1044);
    std::memset(new_, 0, 1044u);
    Object_3* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::PlaneSquadronTickableEntity_Construct(new_, self->direction);
    }
    const s32 value_C0 = self->field_C0;
    auto* string = as<String>(advance(construct, 340));
    s32 value{};
    if (value_C0 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(value_C0))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(value_C0), u32(string->length));
    construct->field_369 = self->field_124;
    return construct;
}

// 7F3A60
void PlaneSquadron_ReleaseControlledUnit(PlaneSquadron* self) {
    if (self == g_E188D8.get()) {
        if (g_E188A8->entityRegistry_19CC->field_4AC != 0) {
            auto* frontEndManager = g_E198C4.get();
            const s32 requestedInterface = frontEndManager->requestedInterface;
            if (requestedInterface != 43 && requestedInterface != 44 && requestedInterface != 45 && requestedInterface != 41) {
                exe::HudLimboScreen_SetState(frontEndManager->hudLimboScreen_E8, self->cause);
                auto* frontEndManager2 = g_E198C4.get();
                if (frontEndManager2->currentInterface == frontEndManager2->requestedInterface && frontEndManager2->currentArgument == frontEndManager2->requestedArgument) {
                    exe::FrontEndManager_PushInterfaceRequest(frontEndManager2, 52, 0);
                    frontEndManager2 = g_E198C4.get();
                }
                const s32 requestedInterface2 = frontEndManager2->requestedInterface;
                if (frontEndManager2->currentInterface != requestedInterface2 || frontEndManager2->currentArgument != frontEndManager2->requestedArgument) {
                    callVirtual(frontEndManager2, 4, {requestedInterface2, frontEndManager2->requestedArgument});
                }
            }
        }
        exe::Game_SetControlledUnit(0);
    }
    exe::UnitInstance_OnKilledLua(self);
}

// 7F4BA0
// to be polished: plain form, because: BUG AttributeError("'Node' object has no attribute 'length'")
void enter_7F4BA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word38 = memory<u32>(entry - 0x38);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    u32 &word78 = memory<u32>(entry - 0x78), &word80 = memory<u32>(entry - 0x80);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_PlaneSquadron_SEntityInitSlotA4;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word60 = ebp;
    word64 = esi;
    word68 = edi;
    esi = ecx;
    enter(c, entry - 0x68, game::exe::fn::entity::readState, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x22);  // NetEntity_ReadReplicationState
    eax = memory<u32>(esi + 0x3CC);
    memory<u32>(esi + 0x3C8) = eax;
    eax = memory<u32>(esi + 0x3D0);
    if (eax == 0) goto at7F4BEE;
    edx = memory<u32>(eax + 0x170);
    ecx = eax + 0x170;
    eax = memory<u32>(edx);
    enter(c, entry - 0x68, eax, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x48);
    memory<u32>(esi + 0x354) = eax;
at7F4BEE:
    ecx = esi;
    memory<u32>(esi + 0x3E4) = 1;
    enter(c, entry - 0x68, game::exe::fn::planes::numberPlanes, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x5F);  // PlaneSquadron_AssignFormationIndices
    eax = memory<u32>(esi + 0xC0);
    if (memory<u32>(eax + 4) != 1) goto at7F4EEC;
    eax = memory<u32>(eax + 8);
    word6C = game::exe::var::planes::nameState;  // "State"
    ecx = eax;
    enter(c, entry - 0x6C, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x7E);  // ScenePropertyBag_Find
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = 7;
    if (zero) goto at7F4C30;
    if (memory<u32>(eax + 4) != 0) goto at7F4C30;
    ecx = memory<u32>(eax + 0xC);
at7F4C30:
    edx = memory<u32>(esi + 0xC0);
    setLow(ecx, (s32(ecx) <= 1) ? 1 : 0);
    part<u8>(word5C, 0) = u8(u8(ecx));
    ecx = memory<u32>(edx + 8);
    word6C = game::exe::var::planes::nameHomeBase;  // "HomeBase"
    ebp = 0;
    enter(c, entry - 0x6C, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0xAF);  // ScenePropertyBag_Find
    edi = eax;
    if (edi == 0) goto at7F4C8C;
    if (memory<u32>(edi + 4) != 5) goto at7F4C8C;
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::hud::BSP_SceneProperty_GetValueText, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0xC2);  // SceneProperty_GetValueText
    edx = eax + 1;
at7F4C65:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at7F4C65;
    eax -= edx;
    if (eax == 0) goto at7F4C8C;
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::hud::BSP_SceneProperty_GetValueText, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0xD9);  // SceneProperty_GetValueText
    word6C = eax;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x19CC);
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0xEA);  // EntityRegistry_FindEntityByName
    ebp = eax;
at7F4C8C:
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    word6C = game::exe::var::scene::textSpawnPoint;  // "SpawnPoint"
    enter(c, entry - 0x6C, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0xFF);  // ScenePropertyBag_Find
    edi = eax;
    if (edi == 0) goto at7F4CF2;
    if (memory<u32>(edi + 4) != 5) goto at7F4CF2;
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::hud::BSP_SceneProperty_GetValueText, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x112);  // SceneProperty_GetValueText
    edx = eax + 1;
at7F4CB5:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at7F4CB5;
    eax -= edx;
    if (eax == 0) goto at7F4CF2;
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::hud::BSP_SceneProperty_GetValueText, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x129);  // SceneProperty_GetValueText
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x19CC);
    word6C = eax;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x13B);  // EntityRegistry_FindEntityByName
    edi = memory<u32>(eax + 0x3C);
    setLow(edx, 0);
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::planes::airBaseOf, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x147);  // AirOps_GetBlock
    if (eax == 0) goto at7F4CF2;
    part<u8>(word5C, 0) = u8(1);
    ebp = edi;
at7F4CF2:
    eax = word5C;
    word6C = eax;
    word70 = ebp;
    ecx = esi;
    enter(c, entry - 0x70, game::exe::fn::planeSquadron::setHomeAirBase, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x15F);  // PlaneSquadron_SetHomeAirBase
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    word6C = game::exe::var::text::Vel3D;  // "Vel3D"
    enter(c, entry - 0x6C, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x172);  // ScenePropertyBag_Find
    if (eax == 0) goto at7F4D49;
    if (memory<u32>(eax + 4) != 7) goto at7F4D49;
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x10); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x14); x2 = {}; x2.u[0] = bits; }
    edx = entry - 0x50;
    word6C = edx;
    ecx = esi;
    word50 = x0.u[0];
    word4C = x1.u[0];
    word48 = x2.u[0];
    enter(c, entry - 0x6C, game::exe::fn::planes::BSP_PlaneSquadron_BroadcastSlot40, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x1A9);  // PlaneSquadron_BroadcastSlot40
at7F4D49:
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    word6C = game::exe::var::text::DummyObjectID;  // "DummyObjectID"
    enter(c, entry - 0x6C, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x1BC);  // ScenePropertyBag_Find
    if (eax == 0) goto at7F4D7A;
    if (memory<u32>(eax + 4) != 0) goto at7F4D7A;
    ecx = memory<u32>(esi + 0x3D0);
    eax = memory<u32>(eax + 0xC);
    edx = memory<u32>(ecx);
    word6C = eax;
    eax = memory<u32>(edx + 0x1BC);
    enter(c, entry - 0x6C, eax, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x1DA);
at7F4D7A:
    ecx = esi + 0x74;
    enter(c, entry - 0x68, game::exe::fn::math::makeSquare, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x1E2);  // Matrix_OrthonormalizeBasisRows
    edi = memory<u32>(esi + 0x48);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esi + 0xC8) = u8(0);
    memory<u8>(esi + 0x10C) = u8(0);
    if (zero) goto at7F4DA5;
at7F4D97:
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::entity::forgetWorld, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x1FE);  // SceneNode_InvalidateSubtreePose
    edi = memory<u32>(edi + 0x44);
    if (edi != 0) goto at7F4D97;
at7F4DA5:
    if (memory<u8>(esi + 0x408) != 0) goto at7F4DB5;
    ecx = esi;
    enter(c, entry - 0x68, game::exe::fn::planes::placePlanes, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x215);  // PlaneSquadron_PlaceMembersOnStations
at7F4DB5:
    ecx = memory<u32>(game::exe::var::theGame);
    edi = 2;
    if (memory<u32>(ecx + 0x1FE4) == edi) goto at7F4E06;
    edx = memory<u32>(esi + 0x348);
    eax = memory<u32>(edx + 0x38);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x344) = eax;
    if (zero) goto at7F4E06;
    ecx = esi;
    enter(c, entry - 0x68, game::exe::fn::planeSquadron::leaderIsUncommittedKamikaze, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x242);  // PlaneSquadron_LeaderIsUncommittedKamikaze
    if (u8(eax) == 0) goto at7F4E06;
    ecx = memory<u32>(esi + 0x348);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x50);
    enter(c, entry - 0x68, edx, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x253);
    if (eax == 0) goto at7F4E06;
    ecx = memory<u32>(esi + 0x348);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x54);
    word6C = 0;
    enter(c, entry - 0x6C, edx, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x266);
at7F4E06:
    ecx = memory<u32>(esi + 0x348);
    enter(c, entry - 0x68, game::exe::fn::director::currentOrder, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x271);  // WeaponDirector_CurrentCommand
    if (eax != 0) goto at7F4EA3;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) == edi) goto at7F4EA3;
    eax = memory<u32>(esi + 0x3D0);
    if (eax == 0) goto at7F4E39;
    if (memory<u32>(eax + 0x900) == 6) goto at7F4E5D;
at7F4E39:
    eax = memory<u32>(esi + 0x404);
    if (eax == 0) goto at7F4EA3;
    fpu.push(0.0);
    word6C = 1;
    word70 = ecx;
    part<float>(word70, 0) = float(fpu.pop());
    word74 = eax;
    ecx = entry - 0x50;
    enter(c, entry - 0x74, game::exe::fn::planes::targetOfUnit, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x2B5);  // CommandTarget_FromEntity
    word70 = eax;
    word74 = game::exe::var::ai::moveOrder;
    goto at7F4E9C;
at7F4E5D:
    if (memory<u8>(esi + 0xC8) != 0) goto at7F4E6D;
    ecx = esi;
    enter(c, entry - 0x68, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x2CD);  // EntityPose_RefreshWorld
at7F4E6D:
    fpu.push(0.0);
    word6C = 1;
    word70 = ecx;
    part<float>(word70, 0) = float(fpu.pop());
    ecx = esi + 0xFC;
    word74 = ecx;
    ecx = memory<u32>(game::exe::var::theGame);
    edx = entry - 0x50;
    word78 = edx;
    enter(c, entry - 0x78, game::exe::fn::other::BSP_World_ClampPointToMapBounds, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x2EC);  // World_ClampPointToMapBounds
    word74 = eax;
    ecx = entry - 0x24;
    enter(c, entry - 0x74, game::exe::fn::planes::targetOfPlace, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x2F6);  // CommandTarget_InitPosition
    word70 = eax;
    word74 = game::exe::var::ai::patrol;
at7F4E9C:
    ecx = esi;
    enter(c, entry - 0x74, game::exe::fn::unit::orderGiven, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x303);  // Entity_IssueCommand
at7F4EA3:
    eax = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + 0x1FE4);
    if (eax == 0) goto at7F4EB7;
    if (eax != 1) goto at7F4EFA;
at7F4EB7:
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    word6C = game::exe::var::planes::nameAutoAttack;  // "AutoAttackTarget"
    enter(c, entry - 0x6C, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x32A);  // ScenePropertyBag_Find
    if (eax == 0) goto at7F4EFA;
    if (memory<u32>(eax + 4) != 0) goto at7F4EFA;
    eax = memory<u32>(eax + 0xC);
    if (s32(eax) < 0) goto at7F4EFA;
    ecx = eax;
    enter(c, entry - 0x68, game::exe::fn::entity::ofHandle, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x342);  // EntityHandleTable_Resolve
    word6C = eax;
    ecx = esi;
    enter(c, entry - 0x6C, game::exe::fn::planes::BSP_PlaneSquadron_IssueInitialAttackCommand, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x34A);  // PlaneSquadron_IssueInitialAttackCommand
    goto at7F4EFA;
at7F4EEC:
    if (memory<u8>(esi + 0x408) == 0) goto at7F4EFA;
    enter(c, entry - 0x68, game::exe::fn::planes::stowAll, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x35A);  // PlaneSquadron_StowMembersInside
at7F4EFA:
    eax = memory<u32>(esi + 0xC0);
    if (eax == 0) goto at7F538F;
    if (memory<u32>(eax + 4) != 3) goto at7F538F;
    edx = (entry - 0x7C);
    word58 = (entry - 0x7C);
    word80 = edx;
    ecx = esi;
    enter(c, entry - 0x80, game::exe::fn::saved::data, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x383);  // SEntity_GetSavedEntityLuaData
    ecx = entry - 0x38;
    enter(c, entry - 0x7C, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x38C);  // LuaReader_Construct
    eax = (entry - 0x70);
    ecx = entry - 0x38;
    word4 = 0;
    word5C = (entry - 0x70);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::planeSquadron;  // "_planeSquadron"
    enter(c, entry - 0x70, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x3B3);  // LuaReader_EnterKey
    eax = (entry - 0x70);
    ecx = entry - 0x38;
    word5C = (entry - 0x70);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::planes;  // "planes"
    enter(c, entry - 0x70, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x3D2);  // LuaReader_EnterKey
    edi = 0;
at7F4F74:
    eax = (entry - 0x70);
    ecx = entry - 0x38;
    word54 = (entry - 0x70);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    enter(c, entry - 0x70, game::exe::fn::script::BSP_LuaReader_HasKey, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x3EF);  // LuaReader_HasKey
    if (u8(eax) == 0) goto at7F4FDA;
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    edx = entry - 0x5C;
    memory<u32>(eax + 4) = edx;
    ecx = 1;
    memory<u32>(eax) = 4;
    eax = word38;
    edx = memory<u32>(eax + 0x10);
    word74 = edi;
    word78 = ecx;
    ecx = entry - 0x38;
    enter(c, entry - 0x78, edx, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x41D);
    eax = memory<u32>(esi + 0x3CC);
    ecx = word5C;
    memory<u32>(esi + eax * 4 + 0x3D0) = ecx;
    memory<u32>(esi + 0x3CC) += 1;
    edi += 1;
    goto at7F4F74;
at7F4FDA:
    ecx = entry - 0x38;
    enter(c, entry - 0x68, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x443);  // LuaReader_LeaveKeyThunk
    word6C = 0x22Cu;
    enter(c, entry - 0x6C, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x44D);  // operator_new_00bf681b
    word54 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at7F5007;
    word6C = esi;
    ecx = eax;
    enter(c, entry - 0x6C, game::exe::fn::planes::BSP_PlaneSquadronCommandBlock_Construct, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x465);  // PlaneSquadronCommandBlock_Construct
    goto at7F5009;
at7F5007:
    eax = 0;
at7F5009:
    memory<u32>(esi + 0x348) = eax;
    eax = memory<u32>(eax + 0x38);
    memory<u32>(esi + 0x344) = eax;
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 1;
    edx = entry - 0x5C;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    part<u8>(word4, 0) = u8(0);
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::attackRun;  // "attackRun"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x4B2);  // LuaReader_ReadField
    eax = word5C;
    memory<u32>(esi + 0x370) = eax;
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 1;
    ecx = esi + 0x3BC;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::numFollowers;  // "numFollowers"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x4F3);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 1;
    ecx = esi + 0x3C8;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::initialSize;  // "initialSize"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x52A);  // LuaReader_ReadField
    eax = (entry - 0x70);
    edx = game::exe::var::text::psFormation;  // "psFormation"
    ecx = 0;
    memory<u32>(eax) = 1;
    edi = entry - 0x5C;
    memory<u32>(eax + 4) = edi;
    word74 = edx;
    edx = word38;
    eax = memory<u32>(edx + 0x10);
    word78 = ecx;
    ecx = entry - 0x38;
    enter(c, entry - 0x78, eax, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x552);
    ecx = word5C;
    eax = (entry - 0x70);
    memory<u32>(esi + 0x3E4) = ecx;
    edx = game::exe::var::text::homeBase;  // "homeBase"
    word54 = (entry - 0x70);
    ecx = 0;
    memory<u32>(eax) = 4;
    edi = entry - 0x5C;
    memory<u32>(eax + 4) = edi;
    word74 = edx;
    edx = word38;
    eax = memory<u32>(edx + 0x10);
    word78 = ecx;
    ecx = entry - 0x38;
    enter(c, entry - 0x78, eax, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x588);
    ecx = memory<u32>(esi + 0x404);
    ebp = word5C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = esi + 0x3F0;
    if (zero) goto at7F5157;
    if (ecx == 0) goto at7F5147;
    edx = edi;
    enter(c, entry - 0x68, game::exe::fn::entity::watchEnds, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x5A7);  // Observer_UnregisterPair
at7F5147:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(edi + 0x14) = ebp;
    if (zero) goto at7F5157;
    edx = edi;
    ecx = ebp;
    enter(c, entry - 0x68, game::exe::fn::entity::watch, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x5B7);  // Observer_RegisterPair
at7F5157:
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 2;
    ecx = esi + 0x40C;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::collectedDamage;  // "collectedDamage"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x5EE);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 2;
    edx = esi + 0x410;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pCollectedDamage;  // "pCollectedDamage"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x625);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 3;
    ecx = esi + 0x361;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::retreatInProgress;  // "retreatInProgress"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x65C);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 2;
    edx = entry - 0x58;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::avoidGridTanClimbAngle;  // "avoidGridTanClimbAngle"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x691);  // LuaReader_ReadField
    fpu.push(part<float>(word58, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::ai::BSP_AvoidZoneRegistry_GetSingleton, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x69E);  // AvoidZoneRegistry_GetSingleton
    fpu.push(part<float>(word5C, 0));
    word6C = 0;
    word70 = ecx;
    ecx = eax;
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::ai::BSP_AvoidZoneRegistry_SelectLayerBySlope, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x6AF);  // AvoidZoneRegistry_SelectLayerBySlope
    memory<u32>(esi + 0x350) = eax;
    enter(c, entry - 0x68, game::exe::fn::ai::BSP_AvoidZoneRegistry_GetSingleton, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x6BA);  // AvoidZoneRegistry_GetSingleton
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::ai::BSP_AvoidZoneRegistry_SelectLayerBySlope, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x6CD);  // AvoidZoneRegistry_SelectLayerBySlope
    edi = memory<u32>(esi + 0x348);
    memory<u32>(esi + 0x34C) = eax;
    ecx = game::exe::var::text::gameUnit;  // "gameUnit"
    eax = 0;
    word6C = ecx;
    word70 = eax;
    eax = word38;
    edx = memory<u32>(eax + 4);
    ecx = entry - 0x38;
    enter(c, entry - 0x70, edx, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x6EF);
    eax = entry - 0x38;
    word6C = eax;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::planes::fn_71BDC0, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x6FB);
    edx = word38;
    eax = memory<u32>(edx + 8);
    ecx = entry - 0x38;
    enter(c, entry - 0x68, eax, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x708);
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 3;
    ecx = esi + 0x408;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::isInsideHomeBase;  // "isInsideHomeBase"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x73F);  // LuaReader_ReadField
    ecx = entry - 0x38;
    word6C = ecx;
    ecx = esi + 0x37C;
    enter(c, entry - 0x6C, game::exe::fn::planes::BSP_PilotBotSettings_LoadFromArchive, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x74F);  // PilotBotSettings_LoadFromArchive
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 2;
    edx = esi + 0x374;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::EQper;  // "EQper"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x786);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 3;
    ecx = esi + 0x378;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::EnableLAutDrop;  // "EnableLAutDrop"
    enter(c, entry - 0x78, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x7BD);  // LuaReader_ReadField
    ecx = entry - 0x38;
    enter(c, entry - 0x68, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x7C6);  // LuaReader_LeaveKeyThunk
    word38 = game::exe::vtable::LuaReader;
    ecx = entry - 0x34;
    word4 = 2;
    enter(c, entry - 0x68, game::exe::fn::script::BSP_LuaObjectVector_Tidy, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x7DF);  // LuaObjectVector_Tidy
    word4 = 0xFFFFFFFFu;
    word38 = game::exe::var::rdata::rdata_CE374C;
at7F538F:
    edi = memory<u32>(esi + 0x404);
    if (edi == 0) goto at7F540C;
    edx = memory<u32>(esi + 0xC0);
    if (memory<u32>(edx + 4) == 2) goto at7F540C;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    word6C = 9;
    ecx = edi;
    enter(c, entry - 0x6C, edx, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x810);
    if (u8(eax) == 0) goto at7F53CC;
    word6C = 0x38u;
    enter(c, entry - 0x6C, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x81B);  // operator_new_00bf681b
    word54 = eax;
    word4 = 3;
    goto at7F53F1;
at7F53CC:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    word6C = 0x45u;
    ecx = edi;
    enter(c, entry - 0x6C, edx, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x837);
    if (u8(eax) == 0) goto at7F540C;
    word6C = 0x38u;
    enter(c, entry - 0x6C, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x842);  // operator_new_00bf681b
    word54 = eax;
    word4 = 4;
at7F53F1:
    if (eax == 0) goto at7F5404;
    word6C = esi;
    edi += 0x310u;
    word70 = edi;
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::ai::BSP_SquadronLaunchTask_Construct, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x864);  // SquadronLaunchTask_Construct
at7F5404:
    word4 = 0xFFFFFFFFu;
at7F540C:
    eax = memory<u32>(esi);
    fpu.push(memory<float>(esi + 0x150));
    edx = memory<u32>(eax + 0xF4);
    word6C = ecx;
    ecx = esi;
    part<float>(word6C, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, edx, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x882);
    eax = memory<u32>(esi + 0x3D0);
    if (eax == 0) goto at7F543E;
    ecx = eax + 0x170;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    enter(c, entry - 0x68, edx, game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4 + 0x898);
    memory<u32>(esi + 0x354) = eax;
at7F543E:
    ecx = wordC;
    edi = word68;
    esi = word64;
    memory<u32>(x32::g_fs) = ecx;
    ebp = word60;
    c.esp = entry + 4; return;
}

// 805490
// to be polished: plain form, because: plain form asked for
void enter_805490(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_Recon_GroupMembersUnderSquadron;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    eax = arg1;
    word14 = esi;
    esi = memory<u32>(eax + 4);
    word18 = edi;
    edi = 0;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    edx = ecx;
    word10 = edx;
    arg1 = esi;
    if (zero) goto at805662;
    word1C = ebx;
    ebx = arg2;
    word20 = ebp;
    goto at8054D4;
at8054D0:
    esi = arg1;
at8054D4:
    eax = memory<u32>(esi + 8);
    { const u32 left = memory<u32>(eax + 0xC), right = 1, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = memory<u32>(eax + 4);
    if (less) goto at805651;
    ebp = memory<u32>(ecx + 0x9D4);
    if (ebp == edi) goto at805651;
    eax = memory<u32>(edx + 0xF38);
    if (eax == edi) goto at805536;
at805500:
    ecx = memory<u32>(eax + 8);
    if (memory<u32>(ecx + 4) == ebp) goto at805511;
    eax = memory<u32>(eax + 4);
    if (eax != edi) goto at805500;
    goto at805536;
at805511:
    memory<u32>(ecx + 0xC) = edi;
    esi = memory<u32>(eax + 8);
    word24 = eax;
    edx += 0xF34u;
    word28 = edx;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_ReconList_SpliceNode, game::exe::fn::ai::BSP_Recon_GroupMembersUnderSquadron + 0x96);  // ReconList_SpliceNode
    ecx = esi + 0x10;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_ReconList_Clear, game::exe::fn::ai::BSP_Recon_GroupMembersUnderSquadron + 0x9E);  // ReconList_Clear
    if (esi != edi) goto at8055EE;
at805536:
    eax = memory<u32>(ebx + 4);
    if (eax == edi) goto at80555B;
    ecx = ecx;
at805540:
    edx = memory<u32>(eax + 8);
    if (memory<u32>(edx + 4) == ebp) goto at805551;
    eax = memory<u32>(eax + 4);
    if (eax != edi) goto at805540;
    goto at80555B;
at805551:
    esi = edx;
    if (esi != edi) goto at8055EE;
at80555B:
    word24 = 0x1Cu;
    enter(c, entry - 0x24, game::exe::fn::crt::newMemory, game::exe::fn::ai::BSP_Recon_GroupMembersUnderSquadron + 0xD2);  // operator_new_00bf681b
    esi = eax;
    arg2 = esi;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto at80559F;
    memory<u32>(esi) = game::exe::vtable::UnitReportA;
    memory<u32>(esi + 0x10) = edi;
    memory<u32>(esi + 0x14) = edi;
    memory<u32>(esi + 0x18) = edi;
    ecx = ebp + 0x1E4;
    memory<u32>(esi + 4) = ebp;
    memory<u32>(esi + 0xC) = edi;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x20, edx, game::exe::fn::ai::BSP_Recon_GroupMembersUnderSquadron + 0x10A);
    memory<u32>(esi + 8) = eax;
    goto at8055A1;
at80559F:
    esi = 0;
at8055A1:
    word24 = 0xCu;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x24, game::exe::fn::crt::newMemory, game::exe::fn::ai::BSP_Recon_GroupMembersUnderSquadron + 0x120);  // operator_new_00bf681b
    if (eax == edi) goto at8055C1;
    memory<u32>(eax) = edi;
    memory<u32>(eax + 4) = edi;
    memory<u32>(eax + 8) = edi;
    goto at8055C3;
at8055C1:
    eax = 0;
at8055C3:
    memory<u32>(eax + 8) = esi;
    ecx = memory<u32>(ebx + 8);
    memory<u32>(eax) = ecx;
    if (memory<u32>(ebx) == edi) goto at8055D7;
    edx = memory<u32>(ebx + 8);
    memory<u32>(edx + 4) = eax;
    goto at8055DA;
at8055D7:
    memory<u32>(ebx + 4) = eax;
at8055DA:
    edx = word10;
    memory<u32>(ebx + 8) = eax;
    memory<u32>(eax + 4) = edi;
    memory<u32>(ebx) += 1;
    ecx = ebp;
    enter(c, entry - 0x20, game::exe::fn::entity::watch, game::exe::fn::ai::BSP_Recon_GroupMembersUnderSquadron + 0x15E);  // Observer_RegisterPair
at8055EE:
    eax = arg1;
    ebp = memory<u32>(eax + 8);
    word24 = 0xCu;
    enter(c, entry - 0x24, game::exe::fn::crt::newMemory, game::exe::fn::ai::BSP_Recon_GroupMembersUnderSquadron + 0x16C);  // operator_new_00bf681b
    if (eax == edi) goto at80560D;
    memory<u32>(eax) = edi;
    memory<u32>(eax + 4) = edi;
    memory<u32>(eax + 8) = edi;
    goto at80560F;
at80560D:
    eax = 0;
at80560F:
    memory<u32>(eax + 8) = ebp;
    ecx = memory<u32>(esi + 0x18);
    memory<u32>(eax) = ecx;
    if (memory<u32>(esi + 0x10) == edi) goto at805624;
    edx = memory<u32>(esi + 0x18);
    memory<u32>(edx + 4) = eax;
    goto at805627;
at805624:
    memory<u32>(esi + 0x14) = eax;
at805627:
    memory<u32>(esi + 0x18) = eax;
    memory<u32>(eax + 4) = edi;
    memory<u32>(esi + 0x10) += 1;
    eax = arg1;
    eax = memory<u32>(eax + 8);
    ecx = memory<u32>(esi + 0xC);
    eax += 0xCu;
    eax = memory<u32>(eax);
    if (s32(ecx) <= s32(eax)) goto at805646;
    eax = ecx;
at805646:
    edx = word10;
    memory<u32>(esi + 0xC) = eax;
    esi = arg1;
at805651:
    eax = memory<u32>(esi + 4);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    arg1 = eax;
    if (!zero) goto at8054D0;
    ebp = word20;
    ebx = word1C;
at805662:
    ecx = wordC;
    edi = word18;
    esi = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// 8091D0
Unit* ReconPlaneClass_CreateUnitInstance(VehicleClass* self, s32 arg1) {
    auto* new_ = as<ReconPlaneUnitInstance>(exe::operator_new(3732));
    std::memset(new_, 0, 3732u);
    Unit* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::ReconPlaneUnitInstance_Construct(new_, arg1);
    }
    exe::Unit_SetVehicleClass(construct, self);
    construct->vehicleClass_354.address = addressOf(self);
    return construct;
}

// 80D9B0
// to polish: 2 places without a name
void UnitOrderRing_SetThrottleImmediate(UnitOrderRing* self, float throttle) {
    s32 readCursor = self->readCursor;
    while (readCursor != self->writeCursor) {
        const s32 value = readCursor + 1;
        at<float>(self, readCursor * 32) = throttle;
        readCursor = value < 10 ? value : 0;
    }
    at<float>(self, readCursor * 32) = throttle;
    self->currentParamA = throttle;
}

// 844CE0
Object_21* Shipyard_FindFreeLiveHangar(Shipyard* self) {
    auto* child_4 = self->field_780.field_4.get();
    auto* object = &self->field_780;
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) return nullptr;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_5C != 0 && child_42->field_5D == 0 && child_42->field_60 == 0 && child_42->field_5E == 0 && child_4->field_C == 0) {
            return child_4;
        }
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 16);
    }
}

// 845750
Object_22* Shipyard_FirstLiveHangarObject(Shipyard* self) {
    auto* child_4 = self->field_780.field_4.get();
    auto* object = &self->field_780;
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) return nullptr;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_5C != 0 && child_42->field_5D == 0 && child_42->field_60 == 0 && child_42->field_5E == 0) {
            checked::checkIterator(addressOf(child_4) < object->field_8.address);
            return child_4->field_4.get();
        }
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 16);
    }
}

// 845AC0
void Shipyard_OnHangarsLost(Shipyard* self) {
    auto* child_4 = self->field_780.field_4.get();
    auto* object = &self->field_780;
    String string{};
    string.length = addressOf(self);
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_5C != 0 && child_42->field_5D == 0 && child_42->field_60 == 0 && child_42->field_5E == 0) return;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 16);
    }
    Shipyard* length2 = pointer<Shipyard>(string.length);
    if (length2->field_71C == 0) {
        callVirtual(length2, 28, {1});
        return;
    }
    string.construct(pointer<char>(kText_InferiorFailure));
    callVirtual(length2, 101, {&string, 0});
    string.destroy();
}

// 848410
void Shipyard_CollectLiveHangarObjects(Shipyard* self, s32 arg1) {
    auto* child_4 = self->field_780.field_4.get();
    auto* object = &self->field_780;
    checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_4 == child_8) return;
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        auto* child_42 = child_4->field_4.get();
        auto* p = &child_4->field_4;
        if (child_42->field_5C != 0 && child_42->field_5D == 0 && child_42->field_60 == 0 && child_42->field_5E == 0) {
            checked::checkIterator(addressOf(child_4) < object->field_8.address);
            exe::function_6D4E40(arg1, p);
        }
        checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 16);
    }
}

// 84C920
SmallReconPlaneUnitInstance* SmallReconPlaneUnitInstance_Construct(SmallReconPlaneUnitInstance* self, s32 arg1) {
    exe::ReconPlaneUnitInstance_Construct(self, arg1);
    self->field_0 = kTable_SmallReconPlaneUnitInstance;
    self->field_10 = kTable_SmallReconPlaneUnitInstance_;
    self->field_24 = kTable_SmallReconPlaneUnitInstance__;
    self->field_170 = kTable_SmallReconPlaneUnitInstance___;
    self->field_1E4 = kTable_SmallReconPlaneUnitInstance____;
    self->field_310 = kTable_SmallReconPlaneUnitInstance_____;
    self->field_38C = kTable_SmallReconPlaneUnitInstance______;
    self->field_72C = kTable_SmallReconPlaneUnitInstance_______;
    self->field_C4 = 21;
    self->field_AAC = 11;
    return self;
}

// 84C9F0
s32 MSmallReconPlane_IsKindOf(MSmallReconPlane* self, s32 arg1) {
    if (arg1 != 21 && arg1 != 20 && arg1 != 15 && arg1 != 5 && arg1 != 4 && arg1 != 2 && arg1 != 1 && arg1 != 0 && arg1 != self->field_C4) {
        return 0;
    }
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneSquadron_CloneFrom), "auto_planes", "PlaneSquadron_CloneFrom", GAME_MEMBER(PlaneSquadron_CloneFrom)},
    {EXE_ROW(fn::planes::PlaneSquadron_ReleaseControlledUnit), "auto_planes", "PlaneSquadron_ReleaseControlledUnit", GAME_MEMBER(PlaneSquadron_ReleaseControlledUnit)},
    {s32(game::exe::fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4), "auto_planes", "PlaneSquadron_SEntityInitSlotA4", enter_7F4BA0},
    {s32(game::exe::fn::ai::BSP_Recon_GroupMembersUnderSquadron), "auto_planes", "Recon_GroupMembersUnderSquadron", enter_805490},
    {EXE_ROW(fn::planes::ReconPlaneClass_CreateUnitInstance), "auto_planes", "ReconPlaneClass_CreateUnitInstance", GAME_MEMBER(ReconPlaneClass_CreateUnitInstance)},
    {EXE_ROW(fn::planes::BSP_UnitOrderRing_SetThrottleImmediate), "auto_planes", "UnitOrderRing_SetThrottleImmediate", GAME_MEMBER(UnitOrderRing_SetThrottleImmediate)},
    {EXE_ROW(fn::ships::BSP_Shipyard_FindFreeLiveHangar), "auto_planes", "Shipyard_FindFreeLiveHangar", GAME_MEMBER(Shipyard_FindFreeLiveHangar)},
    {EXE_ROW(fn::shipyard::firstLiveHangarObject), "auto_planes", "Shipyard_FirstLiveHangarObject", GAME_MEMBER(Shipyard_FirstLiveHangarObject)},
    {EXE_ROW(fn::planes::Shipyard_OnHangarsLost), "auto_planes", "Shipyard_OnHangarsLost", GAME_MEMBER(Shipyard_OnHangarsLost)},
    {EXE_ROW(fn::ships::BSP_Shipyard_CollectLiveHangarObjects), "auto_planes", "Shipyard_CollectLiveHangarObjects", GAME_MEMBER(Shipyard_CollectLiveHangarObjects)},
    {EXE_ROW(fn::planes::BSP_SmallReconPlaneUnitInstance_Construct), "auto_planes", "SmallReconPlaneUnitInstance_Construct", GAME_MEMBER(SmallReconPlaneUnitInstance_Construct)},
    {EXE_ROW(fn::planes::MSmallReconPlane_IsKindOf), "auto_planes", "MSmallReconPlane_IsKindOf", GAME_MEMBER(MSmallReconPlane_IsKindOf)},
};
extern "C" const x32::Fn k3a_00844CE0 = GAME_MEMBER(Shipyard_FindFreeLiveHangar); extern "C" void k3_00844CE0(x32::Cpu& c) { k3a_00844CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00845750 = GAME_MEMBER(Shipyard_FirstLiveHangarObject); extern "C" void k3_00845750(x32::Cpu& c) { k3a_00845750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00848410 = GAME_MEMBER(Shipyard_CollectLiveHangarObjects); extern "C" void k3_00848410(x32::Cpu& c) { k3a_00848410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084C920 = GAME_MEMBER(SmallReconPlaneUnitInstance_Construct); extern "C" void k3_0084C920(x32::Cpu& c) { k3a_0084C920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080D9B0 = GAME_MEMBER(UnitOrderRing_SetThrottleImmediate); extern "C" void k3_0080D9B0(x32::Cpu& c) { k3a_0080D9B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
