// xscene6e5a80b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene6e5a80b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene6e5a80b {
namespace {
// 6E5A80
// to be polished: plain form, because: plain form asked for
void enter_6E5A80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    bool less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    word8 = edi;
    edi = arg1;
    { const u32 left = edi, right = memory<u32>(ecx + 0x98), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    esi = ecx + 0x94;
    if (less) goto at6E5A9F;
    eax = edi + 1;
    wordC = eax;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::mountArray::resize, game::exe::fn::app::BSP_Entity_ChildLocalFrame_006e5a80 + 0x1F);  // RefCountedPointerArray_Resize
at6E5A9F:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + edi * 4);
    edi = word8;
    eax += 0x4Cu;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6F5CC0
// to be polished: plain form, because: plain form asked for
void enter_6F5CC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false, overflow = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word190 = memory<u32>(entry - 0x190);
    u32 &word194 = memory<u32>(entry - 0x194), &word198 = memory<u32>(entry - 0x198), &word1DC = memory<u32>(entry - 0x1DC), &word1E0 = memory<u32>(entry - 0x1E0);
    u32 &word1E4 = memory<u32>(entry - 0x1E4), &word1E8 = memory<u32>(entry - 0x1E8), &word1EC = memory<u32>(entry - 0x1EC), &word1F0 = memory<u32>(entry - 0x1F0);
    u32 &word1F4 = memory<u32>(entry - 0x1F4), &word1F8 = memory<u32>(entry - 0x1F8), &word1FC = memory<u32>(entry - 0x1FC), &word200 = memory<u32>(entry - 0x200);
    u32 &word204 = memory<u32>(entry - 0x204), &word208 = memory<u32>(entry - 0x208), &word20C = memory<u32>(entry - 0x20C), &word210 = memory<u32>(entry - 0x210);
    u32 &word214 = memory<u32>(entry - 0x214), &word218 = memory<u32>(entry - 0x218), &word21C = memory<u32>(entry - 0x21C), &word220 = memory<u32>(entry - 0x220);
    u32 &word224 = memory<u32>(entry - 0x224), &word228 = memory<u32>(entry - 0x228), &word22C = memory<u32>(entry - 0x22C), &word230 = memory<u32>(entry - 0x230);
    u32 &word234 = memory<u32>(entry - 0x234), &word238 = memory<u32>(entry - 0x238), &word23C = memory<u32>(entry - 0x23C);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_CommandBuilding_AdoptNearbyGarrison;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(game::exe::var::theGame);
    word224 = ebx;
    word228 = ebp;
    word22C = esi;
    esi = ecx;
    ecx = memory<u32>(eax + 0x19CC);
    ebp = memory<u32>(ecx + 0x58);
    { const u32 result = u32(ebp); zero = result == 0; }
    word230 = edi;
    if (zero) goto at6F5EB8;
    ebx |= 0xFFFFFFFFu;
    ebx = ebx;
at6F5D00:
    edi = memory<u32>(ebp + 8);
    if (edi == esi) goto at6F5EAD;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word234 = 0x1Bu;
    ecx = edi;
    enter(c, entry - 0x234, eax, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x56);
    if (u8(eax) != 0) goto at6F5D3C;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word234 = 0x45u;
    ecx = edi;
    enter(c, entry - 0x234, eax, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x65);
    if (u8(eax) != 0) goto at6F5D3C;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word234 = 0x46u;
    ecx = edi;
    enter(c, entry - 0x234, eax, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x74);
    if (u8(eax) == 0) goto at6F5EAD;
at6F5D3C:
    if (memory<u8>(esi + 0xC8) != 0) goto at6F5D4C;
    ecx = esi;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x8C);  // EntityPose_RefreshWorld
at6F5D4C:
    if (memory<u8>(edi + 0xC8) != 0) goto at6F5D5C;
    ecx = edi;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x9C);  // EntityPose_RefreshWorld
at6F5D5C:
    fpu.push(memory<float>(edi + 0xFC));
    eax = memory<u32>(esi + 0x7C8);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    ecx = eax;
    ecx *= eax;
    part<float>(word218, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x100));
    part<float>(word21C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    part<float>(word220, 0) = float(fpu.pop());
    fpu.push(part<float>(word218, 0));
    fpu.push(part<float>(word21C, 0));
    fpu.push(part<float>(word220, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word220, 0) = float(fpu.pop());
    fpu.push(part<float>(word220, 0));
    word220 = ecx;
    fpu.push(part<s32>(word220, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at6F5EAD;
    if (memory<u32>(edi + 0x724) == 0) goto at6F5EAD;
    eax = 0;
    word1EC = eax;
    word1E8 = eax;
    word1E4 = eax;
    part<u8>(word1E0, 0) = u8(1);
    word1F0 = game::exe::vtable::WeaponGroupUnitWatcher;
    word198 = eax;
    edx = entry - 0x1F0;
    ecx = edi;
    word4 = eax;
    word1DC = edi;
    enter(c, entry - 0x230, game::exe::fn::entity::watch, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x154);  // Observer_RegisterPair
    if (memory<u8>(edi + 0xC8) != 0) goto at6F5E24;
    ecx = edi;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x164);  // EntityPose_RefreshWorld
at6F5E24:
    eax = edi + 0xCC;
    word234 = eax;
    ecx = entry - 0x1D8;
    enter(c, entry - 0x234, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x174);  // Matrix_Copy4x4X87
    ecx = memory<u32>(edi + 0x724);
    enter(c, entry - 0x230, game::exe::fn::scenePropertyBag::clone, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x17F);  // ScenePropertyBag_Clone
    word234 = game::exe::var::text::MinLevel;  // "MinLevel"
    ecx = eax;
    word198 = eax;
    enter(c, entry - 0x234, game::exe::fn::scenePropertyBag::find, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x192);  // ScenePropertyBag_Find
    if (eax == 0) goto at6F5E5B;
    eax = memory<u32>(eax + 0xC);
    goto at6F5E5D;
at6F5E5B:
    eax = 0;
at6F5E5D:
    ecx = word198;
    word234 = game::exe::var::text::LevelX;  // "LevelX"
    word194 = eax;
    enter(c, entry - 0x234, game::exe::fn::scenePropertyBag::find, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x1B5);  // ScenePropertyBag_Find
    if (eax == 0) goto at6F5E7E;
    eax = memory<u32>(eax + 0xC);
    goto at6F5E80;
at6F5E7E:
    eax = 0;
at6F5E80:
    edx = entry - 0x1F0;
    word234 = edx;
    ecx = esi + 0x778;
    word190 = eax;
    enter(c, entry - 0x234, game::exe::fn::other::BSP_GarrisonVector_PushBack, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x1D7);  // GarrisonVector_PushBack
    ecx = entry - 0x1F0;
    memory<u32>(edi + 0x71C) = esi;
    word4 = ebx;
    enter(c, entry - 0x230, game::exe::fn::other::BSP_GarrisonEntry_Destruct, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x1ED);  // GarrisonEntry_Destruct
at6F5EAD:
    ebp = memory<u32>(ebp + 4);
    if (ebp != 0) goto at6F5D00;
at6F5EB8:
    if (memory<u32>(esi + 0x77C) == 0) goto at6F5EC8;
    ecx = esi;
    enter(c, entry - 0x230, game::exe::fn::other::BSP_CommandBuilding_RespawnGarrison, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x208);  // CommandBuilding_RespawnGarrison
at6F5EC8:
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x19CC);
    ebx = memory<u32>(ecx + 0x3B8);
    { const u32 result = u32(ebx); zero = result == 0; }
    word21C = ebx;
    if (zero) goto at6F6436;
at6F5EE5:
    edi = memory<u32>(ebx + 8);
    { const u32 left = memory<u32>(edi + 0x3C), right = 0, result = u32(left - right); zero = result == 0; }
    word218 = edi;
    if (zero) goto at6F61C8;
    ecx = memory<u32>(edi + 0x3C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    word234 = 0x46u;
    enter(c, entry - 0x234, eax, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x242);
    if (u8(eax) != 0) goto at6F5FA9;
    ecx = memory<u32>(edi + 0x3C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    word234 = 0x45u;
    enter(c, entry - 0x234, eax, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x256);
    if (u8(eax) != 0) goto at6F5FA9;
    if (memory<u8>(esi + 0xC8) != u8(eax)) goto at6F5F2D;
    ecx = esi;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x26D);  // EntityPose_RefreshWorld
at6F5F2D:
    if (memory<u8>(edi + 0xC8) != 0) goto at6F5F3D;
    ecx = edi;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x27D);  // EntityPose_RefreshWorld
at6F5F3D:
    fpu.push(memory<float>(edi + 0xFC));
    eax = memory<u32>(esi + 0x7C8);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    ecx = eax;
    ecx *= eax;
    part<float>(word208, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x100));
    part<float>(word204, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    part<float>(word200, 0) = float(fpu.pop());
    fpu.push(part<float>(word208, 0));
    fpu.push(part<float>(word204, 0));
    fpu.push(part<float>(word200, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word220, 0) = float(fpu.pop());
    fpu.push(part<float>(word220, 0));
    word220 = ecx;
    fpu.push(part<s32>(word220, 0));
    goto at6F63DF;
at6F5FA9:
    if (memory<u8>(esi + 0xC8) != 0) goto at6F6081;
    ecx = memory<u32>(esi + 0x3C);
    if (ecx == 0) goto at6F5FC2;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x302);  // EntityPose_RefreshWorld
at6F5FC2:
    eax = memory<u32>(esi + 0x3C);
    if (eax == 0) goto at6F5FE1;
    eax += 0xCCu;
    word234 = eax;
    edx = entry - 0x18C;
    word238 = edx;
    ecx = esi + 0x74;
    enter(c, entry - 0x238, game::exe::fn::ship::multiplied, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x31F);  // Matrix_Multiply4x4
    goto at6F5FE4;
at6F5FE1:
    eax = esi + 0x74;
at6F5FE4:
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0xCC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(esi + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(esi + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(esi + 0xE0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(esi + 0xE4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(esi + 0xE8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(esi + 0xEC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(esi + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(esi + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(esi + 0xF8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(esi + 0xFC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(esi + 0x100) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(esi + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(esi + 0x108) = float(fpu.pop());
    memory<u8>(esi + 0xC8) = u8(1);
    memory<u8>(esi + 0x10C) = u8(0);
at6F6081:
    ebp = memory<u32>(edi + 0x3C);
    if (memory<u8>(ebp + 0xC8) != 0) goto at6F615C;
    ecx = memory<u32>(ebp + 0x3C);
    if (ecx == 0) goto at6F609D;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x3DD);  // EntityPose_RefreshWorld
at6F609D:
    eax = memory<u32>(ebp + 0x3C);
    if (eax == 0) goto at6F60BC;
    eax += 0xCCu;
    word234 = eax;
    eax = entry - 0x4C;
    word238 = eax;
    ecx = ebp + 0x74;
    enter(c, entry - 0x238, game::exe::fn::ship::multiplied, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x3FA);  // Matrix_Multiply4x4
    goto at6F60BF;
at6F60BC:
    eax = ebp + 0x74;
at6F60BF:
    fpu.push(memory<float>(eax));
    memory<float>(ebp + 0xCC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ebp + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(ebp + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(ebp + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(ebp + 0xE0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(ebp + 0xE4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(ebp + 0xE8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(ebp + 0xEC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(ebp + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(ebp + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(ebp + 0xF8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(ebp + 0xFC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(ebp + 0x100) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(ebp + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(ebp + 0x108) = float(fpu.pop());
    memory<u8>(ebp + 0xC8) = u8(1);
    memory<u8>(ebp + 0x10C) = u8(0);
at6F615C:
    fpu.push(memory<float>(ebp + 0xFC));
    eax = memory<u32>(esi + 0x7C8);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    ecx = eax;
    ecx *= eax;
    part<float>(word1FC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x100));
    part<float>(word1F8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    part<float>(word1F4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1FC, 0));
    fpu.push(part<float>(word1F8, 0));
    fpu.push(part<float>(word1F4, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word220, 0) = float(fpu.pop());
    fpu.push(part<float>(word220, 0));
    word220 = ecx;
    fpu.push(part<s32>(word220, 0));
    goto at6F63DF;
at6F61C8:
    if (memory<u8>(esi + 0xC8) != 0) goto at6F62A0;
    ecx = memory<u32>(esi + 0x3C);
    if (ecx == 0) goto at6F61E1;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x521);  // EntityPose_RefreshWorld
at6F61E1:
    eax = memory<u32>(esi + 0x3C);
    if (eax == 0) goto at6F6200;
    eax += 0xCCu;
    word234 = eax;
    edx = entry - 0x10C;
    word238 = edx;
    ecx = esi + 0x74;
    enter(c, entry - 0x238, game::exe::fn::ship::multiplied, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x53E);  // Matrix_Multiply4x4
    goto at6F6203;
at6F6200:
    eax = esi + 0x74;
at6F6203:
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0xCC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(esi + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(esi + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(esi + 0xE0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(esi + 0xE4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(esi + 0xE8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(esi + 0xEC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(esi + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(esi + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(esi + 0xF8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(esi + 0xFC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(esi + 0x100) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(esi + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(esi + 0x108) = float(fpu.pop());
    memory<u8>(esi + 0xC8) = u8(1);
    memory<u8>(esi + 0x10C) = u8(0);
at6F62A0:
    if (memory<u8>(edi + 0xC8) != 0) goto at6F6378;
    ecx = memory<u32>(edi + 0x3C);
    if (ecx == 0) goto at6F62B9;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x5F9);  // EntityPose_RefreshWorld
at6F62B9:
    eax = memory<u32>(edi + 0x3C);
    if (eax == 0) goto at6F62D8;
    eax += 0xCCu;
    word234 = eax;
    eax = entry - 0x8C;
    word238 = eax;
    ecx = edi + 0x74;
    enter(c, entry - 0x238, game::exe::fn::ship::multiplied, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x616);  // Matrix_Multiply4x4
    goto at6F62DB;
at6F62D8:
    eax = edi + 0x74;
at6F62DB:
    fpu.push(memory<float>(eax));
    memory<float>(edi + 0xCC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(edi + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(edi + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(edi + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(edi + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(edi + 0xE0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(edi + 0xE4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(edi + 0xE8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(edi + 0xEC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(edi + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(edi + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(edi + 0xF8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(edi + 0xFC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(edi + 0x100) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(edi + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(edi + 0x108) = float(fpu.pop());
    memory<u8>(edi + 0xC8) = u8(1);
    memory<u8>(edi + 0x10C) = u8(0);
at6F6378:
    fpu.push(memory<float>(edi + 0xFC));
    eax = memory<u32>(esi + 0x7C8);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    ecx = eax;
    ecx *= eax;
    part<float>(word214, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x100));
    part<float>(word210, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    part<float>(word20C, 0) = float(fpu.pop());
    fpu.push(part<float>(word210, 0));
    fpu.push(part<float>(word214, 0));
    fpu.push(part<float>(word20C, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word220, 0) = float(fpu.pop());
    fpu.push(part<float>(word220, 0));
    word220 = ecx;
    fpu.push(part<s32>(word220, 0));
at6F63DF:
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at6F6427;
    ebx = memory<u32>(esi + 0x788);
    eax = memory<u32>(ebx + 4);
    ebp = esi + 0x784;
    edx = entry - 0x218;
    word234 = edx;
    word238 = eax;
    word23C = ebx;
    ecx = ebp;
    enter(c, entry - 0x23C, game::exe::fn::scene::fn_5A0650, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x744);
    word234 = 1;
    ecx = ebp;
    word220 = eax;
    enter(c, entry - 0x234, game::exe::fn::other::fn_5A5880, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x751);
    eax = word220;
    memory<u32>(ebx + 4) = eax;
    ecx = memory<u32>(eax + 4);
    ebx = word21C;
    memory<u32>(ecx) = eax;
    memory<u32>(edi + 0x344) = esi;
at6F6427:
    ebx = memory<u32>(ebx + 4);
    { const u32 result = u32(ebx); zero = result == 0; }
    word21C = ebx;
    if (!zero) goto at6F5EE5;
at6F6436:
    edx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(edx + 0x19CC);
    ebx = memory<u32>(eax + 0x178);
    if (ebx == 0) goto at6F6726;
at6F6450:
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    edi = memory<u32>(ebx + 8);
    if (!zero) goto at6F652B;
    ecx = memory<u32>(esi + 0x3C);
    if (ecx == 0) goto at6F646C;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x7AC);  // EntityPose_RefreshWorld
at6F646C:
    eax = memory<u32>(esi + 0x3C);
    if (eax == 0) goto at6F648B;
    eax += 0xCCu;
    word234 = eax;
    ecx = entry - 0x14C;
    word238 = ecx;
    ecx = esi + 0x74;
    enter(c, entry - 0x238, game::exe::fn::ship::multiplied, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x7C9);  // Matrix_Multiply4x4
    goto at6F648E;
at6F648B:
    eax = esi + 0x74;
at6F648E:
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0xCC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(esi + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(esi + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(esi + 0xE0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(esi + 0xE4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(esi + 0xE8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(esi + 0xEC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(esi + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(esi + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(esi + 0xF8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(esi + 0xFC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(esi + 0x100) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(esi + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(esi + 0x108) = float(fpu.pop());
    memory<u8>(esi + 0xC8) = u8(1);
    memory<u8>(esi + 0x10C) = u8(0);
at6F652B:
    if (memory<u8>(edi + 0xC8) != 0) goto at6F6603;
    ecx = memory<u32>(edi + 0x3C);
    if (ecx == 0) goto at6F6544;
    enter(c, entry - 0x230, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x884);  // EntityPose_RefreshWorld
at6F6544:
    eax = memory<u32>(edi + 0x3C);
    if (eax == 0) goto at6F6563;
    eax += 0xCCu;
    word234 = eax;
    edx = entry - 0xCC;
    word238 = edx;
    ecx = edi + 0x74;
    enter(c, entry - 0x238, game::exe::fn::ship::multiplied, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x8A1);  // Matrix_Multiply4x4
    goto at6F6566;
at6F6563:
    eax = edi + 0x74;
at6F6566:
    fpu.push(memory<float>(eax));
    memory<float>(edi + 0xCC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(edi + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(edi + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(edi + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(edi + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(edi + 0xE0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(edi + 0xE4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(edi + 0xE8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(edi + 0xEC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(edi + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(edi + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(edi + 0xF8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(edi + 0xFC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(edi + 0x100) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(edi + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(edi + 0x108) = float(fpu.pop());
    memory<u8>(edi + 0xC8) = u8(1);
    memory<u8>(edi + 0x10C) = u8(0);
at6F6603:
    fpu.push(memory<float>(edi + 0xFC));
    eax = memory<u32>(esi + 0x7CC);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    ecx = eax;
    ecx *= eax;
    part<float>(word214, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x100));
    part<float>(word210, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    part<float>(word20C, 0) = float(fpu.pop());
    fpu.push(part<float>(word210, 0));
    fpu.push(part<float>(word214, 0));
    fpu.push(part<float>(word20C, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word220, 0) = float(fpu.pop());
    fpu.push(part<float>(word220, 0));
    word220 = ecx;
    fpu.push(part<s32>(word220, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at6F671B;
    eax = memory<u32>(esi + 0x79C);
    edx = memory<u32>(esi + 0x798);
    if (edx != eax) goto at6F66FF;
    eax = eax + eax + 2;
    if (eax <= memory<u32>(esi + 0x79C)) goto at6F66FF;
    ecx = 0;
    memory<u32>(esi + 0x79C) = eax;
    edx = 4;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    word234 = ecx;
    enter(c, entry - 0x234, game::exe::fn::memory::takeBytes, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0x9EE);  // operator_new
    { const u32 left = memory<u32>(esi + 0x794), right = 0, result = u32(left - right); zero = result == 0; }
    ebp = eax;
    if (zero) goto at6F66F9;
    ecx = memory<u32>(esi + 0x798);
    eax = 0;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    if (carry || zero) goto at6F66EA;
    goto at6F66D0;
at6F66D0:
    edx = memory<u32>(esi + 0x794);
    ecx = memory<u32>(edx + eax * 4);
    memory<u32>(ebp + eax * 4) = ecx;
    edx = memory<u32>(esi + 0x798);
    eax += 1;
    if (eax < edx) goto at6F66D0;
at6F66EA:
    eax = memory<u32>(esi + 0x794);
    word234 = eax;
    enter(c, entry - 0x234, game::exe::fn::crt::free, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison + 0xA36);  // _free_00bf6989
at6F66F9:
    memory<u32>(esi + 0x794) = ebp;
at6F66FF:
    ecx = memory<u32>(esi + 0x798);
    edx = memory<u32>(esi + 0x794);
    memory<u32>(edx + ecx * 4) = edi;
    memory<u32>(esi + 0x798) += 1;
    memory<u32>(edi + 0x220) = esi;
at6F671B:
    ebx = memory<u32>(ebx + 4);
    if (ebx != 0) goto at6F6450;
at6F6726:
    ecx = wordC;
    edi = word230;
    esi = word22C;
    ebp = word228;
    ebx = word224;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::app::BSP_Entity_ChildLocalFrame_006e5a80), "auto_scene", "Entity_ChildLocalFrame", enter_6E5A80},
    {s32(game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison), "auto_scene", "CommandBuilding_AdoptNearbyGarrison", enter_6F5CC0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006F5CC0 = &::game::xscene6e5a80b::enter_6F5CC0; extern "C" void k3_006F5CC0(x32::Cpu& c) { k3a_006F5CC0(c); }   // K3 direct target (batch 6: adapter of this module)
