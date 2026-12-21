// xmission4c5e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the cost of a unit lives in the owner of the role owner layer
#include "own/auto/checked_iterators.h"
#include "xmission4c5e00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission4c5e00e {
namespace {
// 4C5E00
s32 StorageManager_GetNewestSlotName(StorageManager* self, s32 out) {
    callVirtual(self, 4, {out});
    return out;
}

// 4C9A70
void Game_OnInitTitle(Game* self) {
    String string{};
    string.construct(pointer<char>(kText_GGame_OnInitTitle));
    struct { FileBlock part; u8 rest[24]; } fileBlock_{};
    FileBlock& fileBlock = fileBlock_.part;
    exe::FileBlock_Construct(&fileBlock, &string, 1);
    string.destroy();
    exe::PlayerProfile_ResetToDefaults(&self->profile);
    self->state = 2;
    String string2{};
    string2.construct(pointer<char>(kText_interface_textures_allbutingame_ats));
    exe::TextureAtlas_Load(g_F8C26C, &string2);
    string2.destroy();
    exe::FrontEndFrame_SelectLayoutSet(exe::FrontEndFrame_GetOrCreate(0), 0, 1);
    if (!g_E198BC) {
        auto* allocate2 = as<AttractScreen>(allocate(76u));
        Object_8* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::AttractScreen_Construct(allocate2);
        }
        g_E198BC.address = addressOf(construct);
        callVirtual(construct, 1);
    }
    if (g_E198CC == 0) {
        if (!g_E198C8) {
            auto* allocate3 = as<TitleScreen>(allocate(68u));
            Object_10* construct2{};
            if (!allocate3) {
                construct2 = nullptr;
            }
            else {
                construct2 = exe::TitleScreen_Construct(allocate3);
            }
            g_E198C8.address = addressOf(construct2);
            callVirtual(construct2, 1);
        }
    }
    else {
        exe::TitleScreen_Skip();
    }
    auto* object_11 = g_E188A8.get();
    if (object_11->missionPlayerRecords_21A0) exe::MissionPlayerRecords_Reset(object_11->missionPlayerRecords_21A0);
    g_E198B0 = 0;
    if (!exe::Game_IsSignInStateValid()) {
        exe::XenonSystemManager_ResetSignInState(g_F8ABE8);
        exe::Game_RebindPrimaryInput();
    }
    auto* frontEndScreen = g_E18D48.get();
    auto* p = &frontEndScreen->field_5;
    if (frontEndScreen->field_5 != 0) callVirtual(frontEndScreen, 7 /* BaseExit */);
    frontEndScreen->field_4 = 0;
    *p = 0;
    exe::FrontEndScreen_CommitVisibility(frontEndScreen);
    exe::FileBlock_Destroy(&fileBlock);
}

// 4CA120
void Game_ShowHighLatencyWarning(Game* self) {
    if (self->state == 13 && self->subtitles) {
        String string2{};
        exe::NativeString_Assign(&string2, kText_ingame_multi_highlatency);
        String string{};
        string.length = 0;
        string.characters.address = 0;
        exe::NarrativeList_PushFrontUnlessSame(self->subtitles, &string2, &string, 0);
        string.destroy();
        string2.destroy();
    }
}

// 4CEAD0
void function_4CEAD0(LegacySboString* legacySboString, s32 arg2) {
    if (legacySboString) {
        legacySboString->field_14 = 0;
        legacySboString->field_18 = 15;
        legacySboString->field_4 = 0;
        exe::LegacySboString_AssignSubstring(legacySboString, arg2, 0, -1);
    }
}

// 4CECF0
Object_15* function_4CECF0(Object_14* self, Object_15* object, s32 arg2, Object_16* object2) {
    checked::checkIteratorNode(arg2, addressOf(object2));
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        if (object2->field_20 >= 16u) exe::free(object2->field_C);
        object2->field_20 = 15u;
        object2->field_1C = 0;
        part<u8>(object2->field_C, 0) = 0;
        exe::free(object2);
        --self->field_8;
    }
    object->field_0 = arg2;
    object->field_4.address = addressOf(child_0);
    return object;
}

// 4D0E10
Object_18* function_4D0E10(Object_18* object, Object_18* object2, s32 arg3) {
    auto* allocate2 = as<Object_18>(allocate(36u));
    if (allocate2) allocate2->field_0.address = addressOf(object);
    auto* p = &allocate2->field_4;
    if (p) (*p).address = addressOf(object2);
    exe::function_4CEAD0(&allocate2->field_8, arg3);
    return allocate2;
}

// 4D27C0
void PointerCell_DestroyTwoBufferOwner(PointerCell* self) {
    auto* child_0 = self->field_0.get();
    if (!child_0) return;
    const s32 value_14 = child_0->field_14;
    if (value_14 != 0) exe::free(value_14);
    child_0->field_14 = 0;
    child_0->field_18 = 0;
    child_0->field_1C = 0;
    const s32 value_4 = child_0->field_4;
    if (value_4 != 0) exe::free(value_4);
    child_0->field_4 = 0;
    child_0->field_8 = 0;
    child_0->field_C = 0;
    exe::free(child_0);
    self->field_0.address = 0;
}

// 4D2A80
void Game_ClearPendingMissionName(Game* self) {
    self->field_10.destroy();
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, self->field_8, self, self);
        exe::free(self->field_4);
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 4D3040
void Game_CreateEnumRegistryAndUniverseLibrary() {
    auto* allocate2 = as<Object_21>(allocate(268u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kText_M;
        allocate2->field_4 = kTable_CG;
        allocate2->field_8 = 0;
        std::memset(&allocate2->field_C, 0, 256u);
    }
    g_E1867C.address = addressOf(allocate2);
    auto* allocate3 = as<PropertyTreeLibrary>(allocate(268u));
    PropTreeLibrary* constructAtStorage{};
    if (!allocate3) {
        constructAtStorage = nullptr;
    }
    else {
        constructAtStorage = exe::PropertyTreeLibrary_ConstructAtStorage(allocate3);
    }
    g_E18678.address = addressOf(constructAtStorage);
    exe::PropTreeLibrary_LoadFolder(constructAtStorage, kText_universe_Library);
}

// 4D3900
void function_4D3900(Length_error_std* self, s32 arg1) {
    auto* object = (*self->field_4.get()).get();
    auto* result = exe::function_4D0E10(object, object->field_4, arg1);
    exe::function_4CEA30(self, 1);
    object->field_4.address = addressOf(result);
    result->field_4->field_0.address = addressOf(result);
}

// 4D4A20
GameRecord* GameRecord_00ce78fc_Construct(GameRecord* self) {
    self->field_0 = kTable_GameRecord;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    self->field_78 = 0;
    self->field_7C = 0;
    self->field_80 = 0;
    exe::SquadronFreeAttackTargets_Load(self);
    return self;
}

// 4D56E0
// to be polished: plain form, because: argument nobody takes at 4D5AA9
void enter_4D56E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFC0u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_Game_ReassignUnitsOnPlayerDrop);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xE4u;
    push(c, ebx);
    ebx = memory<u32>(game::exe::var::theGame);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = 0;
    { const u32 left = memory<u32>(ebx + 0x19CC), right = ebp, result = u32(left - right); zero = result == 0; }
    edi = ecx;
    memory<u32>(esp + 0x50) = edi;
    if (zero) goto at4D5BAE;
    push(c, game::exe::var::text::ReassignOnPlayerDrop);  // "ReassignOnPlayerDrop:"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x49);
    eax = memory<u32>(ebx + 0x5FC);
    esp += 4;
    esi = 0;
    if (s32(memory<u32>(eax + 0x988)) <= s32(ebp)) goto at4D579D;
    edi += 0x18CCu;
at4D5742:
    eax = memory<u32>(edi);
    if (memory<u8>(eax + 8) == 0) goto at4D575D;
    if (memory<u8>(eax + 9) == 0) goto at4D5756;
    if (memory<u8>(eax + 0xA) == 0) goto at4D575D;
at4D5756:
    eax = 1;
    goto at4D575F;
at4D575D:
    eax = 0;
at4D575F:
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + esi + 0x68) = u8(u8(eax));
    if (zero) goto at4D5780;
    ecx = esi;
    enter(c, esp, game::exe::fn::mission::supportPoints, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x8E);  // player_support_points_00946f00
    memory<float>(esp + 0x54) = float(fpu.pop());
    ebx = memory<u32>(game::exe::var::theGame);
    { const u32 bits = memory<u32>(esp + 0x54); x0 = {}; x0.u[0] = bits; }
    goto at4D5783;
at4D5780:
    x0 = {};
at4D5783:
    ecx = memory<u32>(ebx + 0x5FC);
    memory<u32>(esp + esi * 4 + 0x7C) = x0.u[0];
    esi += 1;
    edi += 4;
    if (s32(esi) < s32(memory<u32>(ecx + 0x988))) goto at4D5742;
at4D579D:
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::other::fn_4C1630, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0xC6);
    edx = eax;
    memory<u32>(esp + 0x74) = edx;
    memory<u32>(esp + 0x78) = ebp;
    eax = memory<u32>(game::exe::var::data::data_F87198);
    memory<u32>(esp + 0xFC) = ebp;
    ebp = memory<u32>(eax);
at4D57BE:
    { const u32 left = ebp, right = memory<u32>(game::exe::var::data::data_F87198), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = ebp;
    if (zero) goto at4D5973;
    eax = memory<u32>(ebp + 8);
    { const u8 left = memory<u8>(eax + 0x5C), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = eax;
    if (zero) goto at4D592E;
    if (memory<u8>(eax + 0x5D) != 0) goto at4D592E;
    if (memory<u8>(eax + 0x60) != 0) goto at4D592E;
    if (memory<u8>(eax + 0x5E) != 0) goto at4D592E;
    ecx = memory<u32>(eax + 0x188);
    if (ecx > 7) goto at4D592E;
    esi = memory<u32>(esp + 0x50);
    ecx = memory<u32>(esi + ecx * 4 + 0x18CC);
    if (memory<u8>(ecx + 8) == 0) goto at4D5831;
    if (memory<u8>(ecx + 9) == 0) goto at4D592E;
    if (memory<u8>(ecx + 0xA) != 0) goto at4D592E;
at4D5831:
    { const u32 bits = bitsOf(::units::roleOf(eax).cost); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    memory<u32>(esp + 0x54) = x0.u[0];
    if (!parity) goto at4D592E;
    if (memory<u32>(esp + 0x78) == 0) goto at4D5947;
    esi = memory<u32>(edx);
    edi = esp + 0x70;
    ebx = edx;
at4D5863:
    if (edi == 0) goto at4D586F;
    ecx = esp + 0x70;
    if (edi == ecx) goto at4D5874;
at4D586F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x194);  // LIBCRT_unmatched_00bf6713
at4D5874:
    if (esi == ebx) goto at4D58AC;
    if (edi != 0) goto at4D5881;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x1A1);  // LIBCRT_unmatched_00bf6713
at4D5881:
    if (esi != memory<u32>(edi + 4)) goto at4D588B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x1AB);  // LIBCRT_unmatched_00bf6713
at4D588B:
    edx = memory<u32>(esi + 8);
    fpu.push(::units::roleOf(edx).cost);
    fpu.push(memory<float>(esp + 0x54));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at4D58AC;
    if (esi != memory<u32>(edi + 4)) goto at4D58A8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x1C8);  // LIBCRT_unmatched_00bf6713
at4D58A8:
    esi = memory<u32>(esi);
    goto at4D5863;
at4D58AC:
    if (edi == 0) goto at4D58B8;
    eax = esp + 0x70;
    if (edi == eax) goto at4D58BD;
at4D58B8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x1DD);  // LIBCRT_unmatched_00bf6713
at4D58BD:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = esp + 0x74;
    if (!zero) goto at4D58F1;
    eax = memory<u32>(esp + 0x78);
    edx = memory<u32>(eax + 4);
    edi = eax + 4;
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::makeUnitNode, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x1FB);
    push(c, 1);
    ecx = esp + 0x74;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeUnitRegistry_GrowCount, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x208);  // NativeUnitRegistry_GrowCount
    memory<u32>(edi) = esi;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax) = esi;
    goto at4D592E;
at4D58F1:
    edx = memory<u32>(esi + 4);
    push(c, edx);
    push(c, esi);
    memory<u32>(esp + 0x70) = esi;
    enter(c, esp, game::exe::fn::shared::makeUnitNode, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x21F);
    push(c, 1);
    ecx = esp + 0x74;
    ebp = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeUnitRegistry_GrowCount, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x22C);  // NativeUnitRegistry_GrowCount
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esi + 4) = ebp;
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax) = ebp;
    if (!zero) goto at4D591D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x23D);  // LIBCRT_unmatched_00bf6713
at4D591D:
    esi = memory<u32>(esi + 4);
    if (esi != memory<u32>(edi + 4)) goto at4D592A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x24A);  // LIBCRT_unmatched_00bf6713
at4D592A:
    ebp = memory<u32>(esp + 0x5C);
at4D592E:
    if (ebp != memory<u32>(game::exe::var::data::data_F87198)) goto at4D593B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x25B);  // LIBCRT_unmatched_00bf6713
at4D593B:
    ebp = memory<u32>(ebp);
    edx = memory<u32>(esp + 0x74);
    goto at4D57BE;
at4D5947:
    eax = memory<u32>(edx + 4);
    edi = edx + 4;
    ecx = esp + 0x4C;
    push(c, ecx);
    push(c, eax);
    push(c, edx);
    ecx = esp + 0x7C;
    enter(c, esp, game::exe::fn::shared::makeUnitNode, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x27D);
    push(c, 1);
    ecx = esp + 0x74;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeUnitRegistry_GrowCount, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x28A);  // NativeUnitRegistry_GrowCount
    memory<u32>(edi) = esi;
    ecx = memory<u32>(esi + 4);
    memory<u32>(ecx) = esi;
    goto at4D592E;
at4D5973:
    esi = memory<u32>(edx);
    ebx = esp + 0x70;
    memory<u32>(esp + 0x64) = edx;
    ecx = ecx;
at4D5980:
    if (ebx == 0) goto at4D598C;
    edx = esp + 0x70;
    if (ebx == edx) goto at4D5991;
at4D598C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x2B1);  // LIBCRT_unmatched_00bf6713
at4D5991:
    if (esi == memory<u32>(esp + 0x64)) goto at4D5B65;
    if (ebx != 0) goto at4D59A4;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x2C4);  // LIBCRT_unmatched_00bf6713
at4D59A4:
    if (esi != memory<u32>(ebx + 4)) goto at4D59AE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x2CE);  // LIBCRT_unmatched_00bf6713
at4D59AE:
    { const u32 left = esi, right = memory<u32>(ebx + 4), result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esi + 8);
    if (!zero) goto at4D59BB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x2DB);  // LIBCRT_unmatched_00bf6713
at4D59BB:
    eax = memory<u32>(esi + 8);
    fpu.push(::units::roleOf(eax).cost);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    esp -= 8;
    ecx = edi;
    memory<double>(esp) = fpu.pop();
    enter(c, esp, eax, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x2FB);
    push(c, eax);
    push(c, game::exe::var::text::s_value_f);  // "%s value %f"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x306);
    esp += 0x10u;
    if (esi != memory<u32>(ebx + 4)) goto at4D59F3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x313);  // LIBCRT_unmatched_00bf6713
at4D59F3:
    ecx = memory<u32>(esi + 8);
    edi = memory<u32>(ecx + 0x54);
    edx = memory<u32>(esp + 0x50);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A244); x0 = {}; x0.u[0] = bits; }
    ebp |= 0xFFFFFFFFu;
    ecx = 0;
    memory<u32>(esp + 0x58) = edi;
    memory<u32>(esp + 0x54) = x0.u[0];
    edx += 0x18CCu;
    ebx = ebx;
at4D5A20:
    if (memory<u8>(esp + ecx + 0x68) == 0) goto at4D5A52;
    eax = memory<u32>(edx);
    if (memory<u32>(eax + 0x28) != edi) goto at4D5A52;
    fpu.push(memory<float>(esp + ecx * 4 + 0x7C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    fpu.push(memory<float>(esp + 0x4C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at4D5A52;
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    ebp = ecx;
    memory<u32>(esp + 0x54) = x0.u[0];
at4D5A52:
    ecx += 1;
    edx += 4;
    if (s32(ecx) < 8) goto at4D5A20;
    if (ebp != 0xFFFFFFFFu) goto at4D5A85;
    if (esi != memory<u32>(ebx + 4)) goto at4D5A6C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x38C);  // LIBCRT_unmatched_00bf6713
at4D5A6C:
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x148);
    push(c, 8);
    push(c, 0x1FFu);
    enter(c, esp, eax, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x3A0);
    goto at4D5B54;
at4D5A85:
    if (esi != memory<u32>(ebx + 4)) goto at4D5A8F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x3AF);  // LIBCRT_unmatched_00bf6713
at4D5A8F:
    { const u32 left = esi, right = memory<u32>(ebx + 4), result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esi + 8);
    if (!zero) goto at4D5A9C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x3BC);  // LIBCRT_unmatched_00bf6713
at4D5A9C:
    ecx = memory<u32>(esi + 8);
    eax = memory<u32>(ecx + 0x188);
    edx = memory<u32>(esp + 0x58);
    push(c, ebp);
    push(c, eax);
    eax = memory<u32>(edi);
    push(c, edx);
    edx = memory<u32>(eax + 0x10);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x3D5);
    push(c, eax);
    push(c, game::exe::var::text::s_party_d_player_d_player_d);  // "%s(party %d player %d)=>player %d"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x3E0);
    esp += 0x14u;
    push(c, 0x53u);
    ecx = esp + 0xA0;
    enter(c, esp, game::exe::fn::message::construct, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x3F1);  // SessionMessage_ConstructBase
    memory<u16>(esp + 0xB4) = u16(0);
    memory<u8>(esp + 0xB6) = u8(0);
    memory<u32>(esp + 0xA0) = 1;
    memory<u8>(esp + 0xB8) = u8(0);
    memory<u32>(esp + 0x9C) = game::exe::var::rdata::rdata_CE74B4;
    memory<u32>(esp + 0xBC) = ebp;
    { const u32 left = esi, right = memory<u32>(ebx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xFC) = u8(1);
    if (!zero) goto at4D5B1A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x43A);  // LIBCRT_unmatched_00bf6713
at4D5B1A:
    ecx = memory<u32>(esi + 8);
    push(c, 0);
    push(c, 0);
    eax = esp + 0xA4;
    push(c, eax);
    enter(c, esp, game::exe::fn::message::sendToHost, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x44E);  // Session_RouteMessage
    { const u32 left = esi, right = memory<u32>(ebx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xFC) = u8(0);
    if (!zero) goto at4D5B40;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x460);  // LIBCRT_unmatched_00bf6713
at4D5B40:
    fpu.push(memory<float>(esp + ebp * 4 + 0x7C));
    ecx = memory<u32>(esi + 8);
    fpu[0] = fpu.sub(fpu[0], ::units::roleOf(ecx).cost);
    ebp = esp + ebp * 4 + 0x7C;
    memory<float>(ebp) = float(fpu.pop());
at4D5B54:
    if (esi != memory<u32>(ebx + 4)) goto at4D5B5E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x47E);  // LIBCRT_unmatched_00bf6713
at4D5B5E:
    esi = memory<u32>(esi);
    goto at4D5980;
at4D5B65:
    ecx = memory<u32>(esp + 0x50);
    push(c, 1);
    enter(c, esp, game::exe::fn::mission::shareUnits, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x490);  // Game_AssignPartyPlayerSlots
    ecx = memory<u32>(esp + 0x74);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(ecx + 4) = ecx;
    ecx = memory<u32>(esp + 0x74);
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x78) = 0;
    if (zero) goto at4D5BA5;
at4D5B90:
    esi = memory<u32>(eax);
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x4B8);  // _free
    ecx = memory<u32>(esp + 0x78);
    esp += 4;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto at4D5B90;
at4D5BA5:
    push(c, ecx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop + 0x4CB);  // _free
    esp += 4;
at4D5BAE:
    ecx = memory<u32>(esp + 0xF4);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_StorageManager_GetNewestSlotName), "auto_mission", "StorageManager_GetNewestSlotName", GAME_MEMBER(StorageManager_GetNewestSlotName)},
    {EXE_ROW(fn::mission::showTitle), "auto_mission", "Game_OnInitTitle", GAME_MEMBER(Game_OnInitTitle)},
    {EXE_ROW(fn::other::BSP_Game_ShowHighLatencyWarning), "auto_mission", "Game_ShowHighLatencyWarning", GAME_MEMBER(Game_ShowHighLatencyWarning)},
    {EXE_ROW(fn::mission::fn_4CEAD0), "auto_mission", "function_4CEAD0", GAME_STDCALL(function_4CEAD0)},
    {EXE_ROW(fn::mission::function_4CECF0), "auto_mission", "function_4CECF0", GAME_MEMBER(function_4CECF0)},
    {EXE_ROW(fn::mission::fn_4D0E10), "auto_mission", "function_4D0E10", GAME_STDCALL(function_4D0E10)},
    {EXE_ROW(fn::mission::PointerCell_DestroyTwoBufferOwner), "auto_mission", "PointerCell_DestroyTwoBufferOwner", GAME_MEMBER(PointerCell_DestroyTwoBufferOwner)},
    {EXE_ROW(fn::script::BSP_Game_ClearPendingMissionName), "auto_mission", "Game_ClearPendingMissionName", GAME_MEMBER(Game_ClearPendingMissionName)},
    {EXE_ROW(fn::other::BSP_Game_CreateEnumRegistryAndUniverseLibrary), "auto_mission", "Game_CreateEnumRegistryAndUniverseLibrary", GAME_STDCALL(Game_CreateEnumRegistryAndUniverseLibrary)},
    {EXE_ROW(fn::mission::function_4D3900), "auto_mission", "function_4D3900", GAME_MEMBER(function_4D3900)},
    {EXE_ROW(fn::mission::GameRecord_00ce78fc_Construct), "auto_mission", "GameRecord_00ce78fc_Construct", GAME_MEMBER(GameRecord_00ce78fc_Construct)},
    {s32(game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop), "auto_mission", "Game_ReassignUnitsOnPlayerDrop", enter_4D56E0},
};
extern "C" const x32::Fn k3a_004C9A70 = GAME_MEMBER(Game_OnInitTitle); extern "C" void k3_004C9A70(x32::Cpu& c) { k3a_004C9A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C5E00 = GAME_MEMBER(StorageManager_GetNewestSlotName); extern "C" void k3_004C5E00(x32::Cpu& c) { k3a_004C5E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CA120 = GAME_MEMBER(Game_ShowHighLatencyWarning); extern "C" void k3_004CA120(x32::Cpu& c) { k3a_004CA120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CEAD0 = GAME_STDCALL(function_4CEAD0); extern "C" void k3_004CEAD0(x32::Cpu& c) { k3a_004CEAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0E10 = GAME_STDCALL(function_4D0E10); extern "C" void k3_004D0E10(x32::Cpu& c) { k3a_004D0E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D3040 = GAME_STDCALL(Game_CreateEnumRegistryAndUniverseLibrary); extern "C" void k3_004D3040(x32::Cpu& c) { k3a_004D3040(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004D56E0 = &::game::xmission4c5e00e::enter_4D56E0; extern "C" void k3_004D56E0(x32::Cpu& c) { k3a_004D56E0(c); }   // K3 direct target (batch 6: adapter of this module)
