// xplanes7f3500e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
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
    word8 = 0xC8F701u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word60 = ebp;
    word64 = esi;
    word68 = edi;
    esi = ecx;
    enter(c, entry - 0x68, 0x77FAD0u, 0x7F4BC2u);  // NetEntity_ReadReplicationState
    eax = memory<u32>(esi + 0x3CC);
    memory<u32>(esi + 0x3C8) = eax;
    eax = memory<u32>(esi + 0x3D0);
    if (eax == 0) goto at7F4BEE;
    edx = memory<u32>(eax + 0x170);
    ecx = eax + 0x170;
    eax = memory<u32>(edx);
    enter(c, entry - 0x68, eax, 0x7F4BE8u);
    memory<u32>(esi + 0x354) = eax;
at7F4BEE:
    ecx = esi;
    memory<u32>(esi + 0x3E4) = 1;
    enter(c, entry - 0x68, 0x7ED260u, 0x7F4BFFu);  // PlaneSquadron_AssignFormationIndices
    eax = memory<u32>(esi + 0xC0);
    if (memory<u32>(eax + 4) != 1) goto at7F4EEC;
    eax = memory<u32>(eax + 8);
    word6C = 0xCF8818u;  // "State"
    ecx = eax;
    enter(c, entry - 0x6C, 0x8F2260u, 0x7F4C1Eu);  // ScenePropertyBag_Find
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
    word6C = 0xCF8820u;  // "HomeBase"
    ebp = 0;
    enter(c, entry - 0x6C, 0x8F2260u, 0x7F4C4Fu);  // ScenePropertyBag_Find
    edi = eax;
    if (edi == 0) goto at7F4C8C;
    if (memory<u32>(edi + 4) != 5) goto at7F4C8C;
    ecx = edi;
    enter(c, entry - 0x68, 0x8F0E20u, 0x7F4C62u);  // SceneProperty_GetValueText
    edx = eax + 1;
at7F4C65:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at7F4C65;
    eax -= edx;
    if (eax == 0) goto at7F4C8C;
    ecx = edi;
    enter(c, entry - 0x68, 0x8F0E20u, 0x7F4C79u);  // SceneProperty_GetValueText
    word6C = eax;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x19CC);
    enter(c, entry - 0x6C, 0x925A90u, 0x7F4C8Au);  // EntityRegistry_FindEntityByName
    ebp = eax;
at7F4C8C:
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    word6C = 0xCE56B8u;  // "SpawnPoint"
    enter(c, entry - 0x6C, 0x8F2260u, 0x7F4C9Fu);  // ScenePropertyBag_Find
    edi = eax;
    if (edi == 0) goto at7F4CF2;
    if (memory<u32>(edi + 4) != 5) goto at7F4CF2;
    ecx = edi;
    enter(c, entry - 0x68, 0x8F0E20u, 0x7F4CB2u);  // SceneProperty_GetValueText
    edx = eax + 1;
at7F4CB5:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at7F4CB5;
    eax -= edx;
    if (eax == 0) goto at7F4CF2;
    ecx = edi;
    enter(c, entry - 0x68, 0x8F0E20u, 0x7F4CC9u);  // SceneProperty_GetValueText
    edx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(edx + 0x19CC);
    word6C = eax;
    enter(c, entry - 0x6C, 0x925A90u, 0x7F4CDBu);  // EntityRegistry_FindEntityByName
    edi = memory<u32>(eax + 0x3C);
    setLow(edx, 0);
    ecx = edi;
    enter(c, entry - 0x68, 0x6BCD20u, 0x7F4CE7u);  // AirOps_GetBlock
    if (eax == 0) goto at7F4CF2;
    part<u8>(word5C, 0) = u8(1);
    ebp = edi;
at7F4CF2:
    eax = word5C;
    word6C = eax;
    word70 = ebp;
    ecx = esi;
    enter(c, entry - 0x70, 0x7F1C00u, 0x7F4CFFu);  // PlaneSquadron_SetHomeAirBase
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    word6C = 0xCFC85Cu;  // "Vel3D"
    enter(c, entry - 0x6C, 0x8F2260u, 0x7F4D12u);  // ScenePropertyBag_Find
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
    enter(c, entry - 0x6C, 0x7ED1D0u, 0x7F4D49u);  // PlaneSquadron_BroadcastSlot40
at7F4D49:
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    word6C = 0xCFC840u;  // "DummyObjectID"
    enter(c, entry - 0x6C, 0x8F2260u, 0x7F4D5Cu);  // ScenePropertyBag_Find
    if (eax == 0) goto at7F4D7A;
    if (memory<u32>(eax + 4) != 0) goto at7F4D7A;
    ecx = memory<u32>(esi + 0x3D0);
    eax = memory<u32>(eax + 0xC);
    edx = memory<u32>(ecx);
    word6C = eax;
    eax = memory<u32>(edx + 0x1BC);
    enter(c, entry - 0x6C, eax, 0x7F4D7Au);
at7F4D7A:
    ecx = esi + 0x74;
    enter(c, entry - 0x68, 0x85DC80u, 0x7F4D82u);  // Matrix_OrthonormalizeBasisRows
    edi = memory<u32>(esi + 0x48);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esi + 0xC8) = u8(0);
    memory<u8>(esi + 0x10C) = u8(0);
    if (zero) goto at7F4DA5;
at7F4D97:
    ecx = edi;
    enter(c, entry - 0x68, 0x42ED50u, 0x7F4D9Eu);  // SceneNode_InvalidateSubtreePose
    edi = memory<u32>(edi + 0x44);
    if (edi != 0) goto at7F4D97;
at7F4DA5:
    if (memory<u8>(esi + 0x408) != 0) goto at7F4DB5;
    ecx = esi;
    enter(c, entry - 0x68, 0x7F2920u, 0x7F4DB5u);  // PlaneSquadron_PlaceMembersOnStations
at7F4DB5:
    ecx = memory<u32>(0xE188A8u);
    edi = 2;
    if (memory<u32>(ecx + 0x1FE4) == edi) goto at7F4E06;
    edx = memory<u32>(esi + 0x348);
    eax = memory<u32>(edx + 0x38);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x344) = eax;
    if (zero) goto at7F4E06;
    ecx = esi;
    enter(c, entry - 0x68, 0x7EDA90u, 0x7F4DE2u);  // PlaneSquadron_LeaderIsUncommittedKamikaze
    if (u8(eax) == 0) goto at7F4E06;
    ecx = memory<u32>(esi + 0x348);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x50);
    enter(c, entry - 0x68, edx, 0x7F4DF3u);
    if (eax == 0) goto at7F4E06;
    ecx = memory<u32>(esi + 0x348);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x54);
    word6C = 0;
    enter(c, entry - 0x6C, edx, 0x7F4E06u);
at7F4E06:
    ecx = memory<u32>(esi + 0x348);
    enter(c, entry - 0x68, 0x71BE40u, 0x7F4E11u);  // WeaponDirector_CurrentCommand
    if (eax != 0) goto at7F4EA3;
    eax = memory<u32>(0xE188A8u);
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
    enter(c, entry - 0x74, 0x465080u, 0x7F4E55u);  // CommandTarget_FromEntity
    word70 = eax;
    word74 = 0xE08F68u;
    goto at7F4E9C;
at7F4E5D:
    if (memory<u8>(esi + 0xC8) != 0) goto at7F4E6D;
    ecx = esi;
    enter(c, entry - 0x68, 0x414DB0u, 0x7F4E6Du);  // EntityPose_RefreshWorld
at7F4E6D:
    fpu.push(0.0);
    word6C = 1;
    word70 = ecx;
    part<float>(word70, 0) = float(fpu.pop());
    ecx = esi + 0xFC;
    word74 = ecx;
    ecx = memory<u32>(0xE188A8u);
    edx = entry - 0x50;
    word78 = edx;
    enter(c, entry - 0x78, 0x7EF8F0u, 0x7F4E8Cu);  // World_ClampPointToMapBounds
    word74 = eax;
    ecx = entry - 0x24;
    enter(c, entry - 0x74, 0x468560u, 0x7F4E96u);  // CommandTarget_InitPosition
    word70 = eax;
    word74 = 0xE08F88u;
at7F4E9C:
    ecx = esi;
    enter(c, entry - 0x74, 0x77D600u, 0x7F4EA3u);  // Entity_IssueCommand
at7F4EA3:
    eax = memory<u32>(0xE188A8u);
    eax = memory<u32>(eax + 0x1FE4);
    if (eax == 0) goto at7F4EB7;
    if (eax != 1) goto at7F4EFA;
at7F4EB7:
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    word6C = 0xCF87ECu;  // "AutoAttackTarget"
    enter(c, entry - 0x6C, 0x8F2260u, 0x7F4ECAu);  // ScenePropertyBag_Find
    if (eax == 0) goto at7F4EFA;
    if (memory<u32>(eax + 4) != 0) goto at7F4EFA;
    eax = memory<u32>(eax + 0xC);
    if (s32(eax) < 0) goto at7F4EFA;
    ecx = eax;
    enter(c, entry - 0x68, 0x521E30u, 0x7F4EE2u);  // EntityHandleTable_Resolve
    word6C = eax;
    ecx = esi;
    enter(c, entry - 0x6C, 0x7F15F0u, 0x7F4EEAu);  // PlaneSquadron_IssueInitialAttackCommand
    goto at7F4EFA;
at7F4EEC:
    if (memory<u8>(esi + 0x408) == 0) goto at7F4EFA;
    enter(c, entry - 0x68, 0x7ED6E0u, 0x7F4EFAu);  // PlaneSquadron_StowMembersInside
at7F4EFA:
    eax = memory<u32>(esi + 0xC0);
    if (eax == 0) goto at7F538F;
    if (memory<u32>(eax + 4) != 3) goto at7F538F;
    edx = (entry - 0x7C);
    word58 = (entry - 0x7C);
    word80 = edx;
    ecx = esi;
    enter(c, entry - 0x80, 0x9238A0u, 0x7F4F23u);  // SEntity_GetSavedEntityLuaData
    ecx = entry - 0x38;
    enter(c, entry - 0x7C, 0x4425C0u, 0x7F4F2Cu);  // LuaReader_Construct
    eax = (entry - 0x70);
    ecx = entry - 0x38;
    word4 = 0;
    word5C = (entry - 0x70);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD08AD4u;  // "_planeSquadron"
    enter(c, entry - 0x70, 0xBD8E20u, 0x7F4F53u);  // LuaReader_EnterKey
    eax = (entry - 0x70);
    ecx = entry - 0x38;
    word5C = (entry - 0x70);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF8880u;  // "planes"
    enter(c, entry - 0x70, 0xBD8E20u, 0x7F4F72u);  // LuaReader_EnterKey
    edi = 0;
at7F4F74:
    eax = (entry - 0x70);
    ecx = entry - 0x38;
    word54 = (entry - 0x70);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    enter(c, entry - 0x70, 0xBD5EB0u, 0x7F4F8Fu);  // LuaReader_HasKey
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
    enter(c, entry - 0x78, edx, 0x7F4FBDu);
    eax = memory<u32>(esi + 0x3CC);
    ecx = word5C;
    memory<u32>(esi + eax * 4 + 0x3D0) = ecx;
    memory<u32>(esi + 0x3CC) += 1;
    edi += 1;
    goto at7F4F74;
at7F4FDA:
    ecx = entry - 0x38;
    enter(c, entry - 0x68, 0xBD7A20u, 0x7F4FE3u);  // LuaReader_LeaveKeyThunk
    word6C = 0x22Cu;
    enter(c, entry - 0x6C, 0xBF681Bu, 0x7F4FEDu);  // operator_new_00bf681b
    word54 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at7F5007;
    word6C = esi;
    ecx = eax;
    enter(c, entry - 0x6C, 0x84D810u, 0x7F5005u);  // PlaneSquadronCommandBlock_Construct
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
    memory<u32>(eax + 4) = 0xD08AC8u;  // "attackRun"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F5052u);  // LuaReader_ReadField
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
    memory<u32>(eax + 4) = 0xD08AB8u;  // "numFollowers"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F5093u);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 1;
    ecx = esi + 0x3C8;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD08AACu;  // "initialSize"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F50CAu);  // LuaReader_ReadField
    eax = (entry - 0x70);
    edx = 0xD08AA0u;  // "psFormation"
    ecx = 0;
    memory<u32>(eax) = 1;
    edi = entry - 0x5C;
    memory<u32>(eax + 4) = edi;
    word74 = edx;
    edx = word38;
    eax = memory<u32>(edx + 0x10);
    word78 = ecx;
    ecx = entry - 0x38;
    enter(c, entry - 0x78, eax, 0x7F50F2u);
    ecx = word5C;
    eax = (entry - 0x70);
    memory<u32>(esi + 0x3E4) = ecx;
    edx = 0xD08A94u;  // "homeBase"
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
    enter(c, entry - 0x78, eax, 0x7F5128u);
    ecx = memory<u32>(esi + 0x404);
    ebp = word5C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = esi + 0x3F0;
    if (zero) goto at7F5157;
    if (ecx == 0) goto at7F5147;
    edx = edi;
    enter(c, entry - 0x68, 0x6952A0u, 0x7F5147u);  // Observer_UnregisterPair
at7F5147:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(edi + 0x14) = ebp;
    if (zero) goto at7F5157;
    edx = edi;
    ecx = ebp;
    enter(c, entry - 0x68, 0x694A60u, 0x7F5157u);  // Observer_RegisterPair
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
    memory<u32>(eax + 4) = 0xD08A84u;  // "collectedDamage"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F518Eu);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 2;
    edx = esi + 0x410;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD08A70u;  // "pCollectedDamage"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F51C5u);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 3;
    ecx = esi + 0x361;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD08A5Cu;  // "retreatInProgress"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F51FCu);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 2;
    edx = entry - 0x58;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD08A44u;  // "avoidGridTanClimbAngle"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F5231u);  // LuaReader_ReadField
    fpu.push(part<float>(word58, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    enter(c, entry - 0x68, 0x4C17D0u, 0x7F523Eu);  // AvoidZoneRegistry_GetSingleton
    fpu.push(part<float>(word5C, 0));
    word6C = 0;
    word70 = ecx;
    ecx = eax;
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, 0x41DF40u, 0x7F524Fu);  // AvoidZoneRegistry_SelectLayerBySlope
    memory<u32>(esi + 0x350) = eax;
    enter(c, entry - 0x68, 0x4C17D0u, 0x7F525Au);  // AvoidZoneRegistry_GetSingleton
    fpu.push(memory<float>(0xCE380Cu));
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, 0x41DF40u, 0x7F526Du);  // AvoidZoneRegistry_SelectLayerBySlope
    edi = memory<u32>(esi + 0x348);
    memory<u32>(esi + 0x34C) = eax;
    ecx = 0xCF8E4Cu;  // "gameUnit"
    eax = 0;
    word6C = ecx;
    word70 = eax;
    eax = word38;
    edx = memory<u32>(eax + 4);
    ecx = entry - 0x38;
    enter(c, entry - 0x70, edx, 0x7F528Fu);
    eax = entry - 0x38;
    word6C = eax;
    ecx = edi;
    enter(c, entry - 0x6C, 0x71BDC0u, 0x7F529Bu);
    edx = word38;
    eax = memory<u32>(edx + 8);
    ecx = entry - 0x38;
    enter(c, entry - 0x68, eax, 0x7F52A8u);
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 3;
    ecx = esi + 0x408;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD08A30u;  // "isInsideHomeBase"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F52DFu);  // LuaReader_ReadField
    ecx = entry - 0x38;
    word6C = ecx;
    ecx = esi + 0x37C;
    enter(c, entry - 0x6C, 0x7F0DC0u, 0x7F52EFu);  // PilotBotSettings_LoadFromArchive
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 2;
    edx = esi + 0x374;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD08A08u;  // "EQper"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F5326u);  // LuaReader_ReadField
    eax = (entry - 0x70);
    word54 = (entry - 0x70);
    memory<u32>(eax) = 3;
    ecx = esi + 0x378;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x78);
    ecx = entry - 0x38;
    word54 = (entry - 0x78);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD089F8u;  // "EnableLAutDrop"
    enter(c, entry - 0x78, 0xBD6830u, 0x7F535Du);  // LuaReader_ReadField
    ecx = entry - 0x38;
    enter(c, entry - 0x68, 0xBD7A20u, 0x7F5366u);  // LuaReader_LeaveKeyThunk
    word38 = 0xCE44FCu;
    ecx = entry - 0x34;
    word4 = 2;
    enter(c, entry - 0x68, 0x441210u, 0x7F537Fu);  // LuaObjectVector_Tidy
    word4 = 0xFFFFFFFFu;
    word38 = 0xCE374Cu;
at7F538F:
    edi = memory<u32>(esi + 0x404);
    if (edi == 0) goto at7F540C;
    edx = memory<u32>(esi + 0xC0);
    if (memory<u32>(edx + 4) == 2) goto at7F540C;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    word6C = 9;
    ecx = edi;
    enter(c, entry - 0x6C, edx, 0x7F53B0u);
    if (u8(eax) == 0) goto at7F53CC;
    word6C = 0x38u;
    enter(c, entry - 0x6C, 0xBF681Bu, 0x7F53BBu);  // operator_new_00bf681b
    word54 = eax;
    word4 = 3;
    goto at7F53F1;
at7F53CC:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    word6C = 0x45u;
    ecx = edi;
    enter(c, entry - 0x6C, edx, 0x7F53D7u);
    if (u8(eax) == 0) goto at7F540C;
    word6C = 0x38u;
    enter(c, entry - 0x6C, 0xBF681Bu, 0x7F53E2u);  // operator_new_00bf681b
    word54 = eax;
    word4 = 4;
at7F53F1:
    if (eax == 0) goto at7F5404;
    word6C = esi;
    edi += 0x310u;
    word70 = edi;
    ecx = eax;
    enter(c, entry - 0x70, 0x7F1DE0u, 0x7F5404u);  // SquadronLaunchTask_Construct
at7F5404:
    word4 = 0xFFFFFFFFu;
at7F540C:
    eax = memory<u32>(esi);
    fpu.push(memory<float>(esi + 0x150));
    edx = memory<u32>(eax + 0xF4);
    word6C = ecx;
    ecx = esi;
    part<float>(word6C, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, edx, 0x7F5422u);
    eax = memory<u32>(esi + 0x3D0);
    if (eax == 0) goto at7F543E;
    ecx = eax + 0x170;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    enter(c, entry - 0x68, edx, 0x7F5438u);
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
    word8 = 0xC904E6u;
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
    enter(c, entry - 0x28, 0x8040E0u, 0x805526u);  // ReconList_SpliceNode
    ecx = esi + 0x10;
    enter(c, entry - 0x20, 0x8042B0u, 0x80552Eu);  // ReconList_Clear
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
    enter(c, entry - 0x24, 0xBF681Bu, 0x805562u);  // operator_new_00bf681b
    esi = eax;
    arg2 = esi;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto at80559F;
    memory<u32>(esi) = 0xD08E78u;
    memory<u32>(esi + 0x10) = edi;
    memory<u32>(esi + 0x14) = edi;
    memory<u32>(esi + 0x18) = edi;
    ecx = ebp + 0x1E4;
    memory<u32>(esi + 4) = ebp;
    memory<u32>(esi + 0xC) = edi;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x20, edx, 0x80559Au);
    memory<u32>(esi + 8) = eax;
    goto at8055A1;
at80559F:
    esi = 0;
at8055A1:
    word24 = 0xCu;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x24, 0xBF681Bu, 0x8055B0u);  // operator_new_00bf681b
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
    enter(c, entry - 0x20, 0x694A60u, 0x8055EEu);  // Observer_RegisterPair
at8055EE:
    eax = arg1;
    ebp = memory<u32>(eax + 8);
    word24 = 0xCu;
    enter(c, entry - 0x24, 0xBF681Bu, 0x8055FCu);  // operator_new_00bf681b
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
    for (;;) {
        auto* child_8 = object->field_8.get();
        if (child_4 == child_8) return nullptr;
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_5C != 0 && child_42->field_5D == 0 && child_42->field_60 == 0 && child_42->field_5E == 0 && child_4->field_C == 0) {
            return child_4;
        }
        child_4 = advance(child_4, 16);
    }
}

// 845750
Object_22* Shipyard_FirstLiveHangarObject(Shipyard* self) {
    auto* child_4 = self->field_780.field_4.get();
    auto* object = &self->field_780;
    for (;;) {
        auto* child_8 = object->field_8.get();
        if (child_4 == child_8) return nullptr;
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_5C != 0 && child_42->field_5D == 0 && child_42->field_60 == 0 && child_42->field_5E == 0) {
            return child_4->field_4.get();
        }
        child_4 = advance(child_4, 16);
    }
}

// 845AC0
void Shipyard_OnHangarsLost(Shipyard* self) {
    auto* child_4 = self->field_780.field_4.get();
    auto* object = &self->field_780;
    String string{};
    string.length = addressOf(self);
    for (;;) {
        auto* child_8 = object->field_8.get();
        if (child_4 == child_8) break;
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_5C != 0 && child_42->field_5D == 0 && child_42->field_60 == 0 && child_42->field_5E == 0) return;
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
    for (;;) {
        auto* child_8 = object->field_8.get();
        if (child_4 == child_8) return;
        auto* child_42 = child_4->field_4.get();
        auto* p = &child_4->field_4;
        if (child_42->field_5C != 0 && child_42->field_5D == 0 && child_42->field_60 == 0 && child_42->field_5E == 0) {
            exe::function_6D4E40(arg1, p);
        }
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
    {0x7F3500, "auto_planes", "PlaneSquadron_CloneFrom", GAME_MEMBER(PlaneSquadron_CloneFrom)},
    {0x7F3A60, "auto_planes", "PlaneSquadron_ReleaseControlledUnit", GAME_MEMBER(PlaneSquadron_ReleaseControlledUnit)},
    {0x7F4BA0, "auto_planes", "PlaneSquadron_SEntityInitSlotA4", enter_7F4BA0},
    {0x805490, "auto_planes", "Recon_GroupMembersUnderSquadron", enter_805490},
    {0x8091D0, "auto_planes", "ReconPlaneClass_CreateUnitInstance", GAME_MEMBER(ReconPlaneClass_CreateUnitInstance)},
    {0x80D9B0, "auto_planes", "UnitOrderRing_SetThrottleImmediate", GAME_MEMBER(UnitOrderRing_SetThrottleImmediate)},
    {0x844CE0, "auto_planes", "Shipyard_FindFreeLiveHangar", GAME_MEMBER(Shipyard_FindFreeLiveHangar)},
    {0x845750, "auto_planes", "Shipyard_FirstLiveHangarObject", GAME_MEMBER(Shipyard_FirstLiveHangarObject)},
    {0x845AC0, "auto_planes", "Shipyard_OnHangarsLost", GAME_MEMBER(Shipyard_OnHangarsLost)},
    {0x848410, "auto_planes", "Shipyard_CollectLiveHangarObjects", GAME_MEMBER(Shipyard_CollectLiveHangarObjects)},
    {0x84C920, "auto_planes", "SmallReconPlaneUnitInstance_Construct", GAME_MEMBER(SmallReconPlaneUnitInstance_Construct)},
    {0x84C9F0, "auto_planes", "MSmallReconPlane_IsKindOf", GAME_MEMBER(MSmallReconPlane_IsKindOf)},
};
extern "C" const x32::Fn k3a_00844CE0 = GAME_MEMBER(Shipyard_FindFreeLiveHangar); extern "C" void k3_00844CE0(x32::Cpu& c) { k3a_00844CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00845750 = GAME_MEMBER(Shipyard_FirstLiveHangarObject); extern "C" void k3_00845750(x32::Cpu& c) { k3a_00845750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00848410 = GAME_MEMBER(Shipyard_CollectLiveHangarObjects); extern "C" void k3_00848410(x32::Cpu& c) { k3a_00848410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084C920 = GAME_MEMBER(SmallReconPlaneUnitInstance_Construct); extern "C" void k3_0084C920(x32::Cpu& c) { k3a_0084C920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080D9B0 = GAME_MEMBER(UnitOrderRing_SetThrottleImmediate); extern "C" void k3_0080D9B0(x32::Cpu& c) { k3a_0080D9B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
