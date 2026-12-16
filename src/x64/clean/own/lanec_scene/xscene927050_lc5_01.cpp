// xscene927050_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene927050_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xscene927050_lc5 {
namespace {
// 927050
// to be polished: plain form, because: plain form asked for
void enter_927050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &wordA4 = memory<u32>(entry - 0xA4);
    u32 &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4);
    u32 &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4);
    u32 &wordC8 = memory<u32>(entry - 0xC8), &wordD4 = memory<u32>(entry - 0xD4);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionEntity_ApplySpawnDescriptor;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordB4 = ebp;
    wordB8 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0xC0);
    ebp = 0;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    wordBC = edi;
    if (zero) goto at927386;
    ecx = memory<u32>(eax + 4);
    if (ecx != 1) goto at92721B;
    ecx = memory<u32>(eax + 8);
    wordC0 = game::exe::var::planes::nameRace;  // "Race"
    enter(c, entry - 0xC0, game::exe::fn::scenePropertyBag::find, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x49);  // ScenePropertyBag_Find
    eax = memory<u32>(eax + 0xC);
    memory<u32>(esi + 0x58) = eax;
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    wordC0 = game::exe::var::planes::nameParty;  // "Party"
    enter(c, entry - 0xC0, game::exe::fn::scenePropertyBag::find, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x62);  // ScenePropertyBag_Find
    eax = memory<u32>(eax + 0xC);
    ecx = memory<u32>(esi + 0xC0);
    memory<u32>(esi + 0x54) = eax;
    ecx = memory<u32>(ecx + 8);
    wordC0 = game::exe::var::text::GuiName;  // "GuiName"
    enter(c, entry - 0xC0, game::exe::fn::scenePropertyBag::find, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x7B);  // ScenePropertyBag_Find
    if (eax == 0) goto at927133;
    edx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(edx + 8);
    wordC0 = game::exe::var::text::GuiName;  // "GuiName"
    enter(c, entry - 0xC0, game::exe::fn::scenePropertyBag::find, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x92);  // ScenePropertyBag_Find
    ecx = eax;
    enter(c, entry - 0xBC, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x99);  // SceneProperty_GetStringValue
    wordC0 = eax;
    ecx = entry - 0xAC;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0xA3);  // NativeString_Assign
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    wordC0 = ebp;
    ecx = entry - 0xAC;
    wordC4 = ecx;
    ecx = esi;
    word4 = ebp;
    enter(c, entry - 0xC4, edx, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0xB9);
    eax = wordA8;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at927133;
    ecx = wordAC;
    wordC0 = 1;
    ecx += 1;
    wordC4 = ecx;
    wordC8 = eax;
    enter(c, entry - 0xC8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0xDC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0xE3);  // SizedStoragePool_ReturnBlock
at927133:
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    wordC0 = game::exe::var::text::SetHierarchy;  // "SetHierarchy"
    enter(c, entry - 0xC0, game::exe::fn::scenePropertyBag::find, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0xF6);  // ScenePropertyBag_Find
    if (eax == ebp) goto at927386;
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    wordC0 = eax;
    ecx += 4;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_ScenePropertyBag_RemoveRecord, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x110);  // ScenePropertyBag_RemoveRecord
    edx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(edx + 8);
    wordC0 = game::exe::var::text::HierarchyParent;  // "HierarchyParent"
    enter(c, entry - 0xC0, game::exe::fn::scenePropertyBag::find, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x123);  // ScenePropertyBag_Find
    edi = eax;
    if (edi == 0) goto at9271B7;
    if (memory<u32>(edi + 4) != 5) goto at9271B7;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::hud::BSP_SceneProperty_GetValueText, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x136);  // SceneProperty_GetValueText
    edx = eax + 1;
at927190:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at927190;
    eax -= edx;
    if (eax == 0) goto at9271B7;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::hud::BSP_SceneProperty_GetValueText, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x154);  // SceneProperty_GetValueText
    wordC0 = eax;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x19CC);
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x165);  // EntityRegistry_FindEntityByName
    ebp = eax;
at9271B7:
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    wordC0 = game::exe::var::text::HierarchyMatrix;  // "HierarchyMatrix"
    enter(c, entry - 0xC0, game::exe::fn::scenePropertyBag::find, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x17A);  // ScenePropertyBag_Find
    if (eax == 0) goto at9271E4;
    edx = entry - 0x4C;
    wordC0 = edx;
    ecx = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_SceneProperty_CopyFloat16, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x18A);  // SceneProperty_CopyFloat16
    wordC0 = eax;
    ecx = entry - 0x8C;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x194);  // Matrix_Copy4x4X87
at9271E4:
    edx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(esi);
    ecx = entry - 0x8C;
    wordC0 = ecx;
    ecx = memory<u32>(edx + 0x19CC);
    edx = memory<u32>(eax + 0x98);
    wordC4 = ecx;
    wordC8 = ebp;
    ecx = esi;
    enter(c, entry - 0xC8, edx, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x1B3);
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    edi = wordBC;
    esi = wordB8;
    ebp = wordB4;
    c.esp = entry + 4; return;
at92721B:
    if (ecx != 3) goto at927386;
    eax = (entry - 0xD0);
    wordA4 = (entry - 0xD0);
    wordD4 = eax;
    ecx = esi;
    enter(c, entry - 0xD4, game::exe::fn::saved::data, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x1E5);  // SEntity_GetSavedEntityLuaData
    ecx = entry - 0xA0;
    enter(c, entry - 0xD0, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x1EE);  // LuaReader_Construct
    eax = (entry - 0xC4);
    ecx = entry - 0xA0;
    word4 = 1;
    wordAC = (entry - 0xC4);
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::entity_D190E4;  // "_entity"
    enter(c, entry - 0xC4, game::exe::fn::saved::enterKey, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x214);  // LuaReader_EnterKey
    eax = (entry - 0xC4);
    wordAC = (entry - 0xC4);
    memory<u32>(eax) = 3;
    ecx = entry - 0xAE;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0xCC);
    ecx = entry - 0xA0;
    wordAC = (entry - 0xCC);
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::active;  // "active"
    enter(c, entry - 0xCC, game::exe::fn::saved::readField, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x245);  // LuaReader_ReadField
    if (part<u8>(wordB0, 2) != 0) goto at9272A4;
    wordC0 = ebp;
    ecx = esi;
    enter(c, entry - 0xC0, game::exe::fn::planes::disableNode, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x254);  // SceneNode_Disable
at9272A4:
    eax = (entry - 0xC4);
    memory<u32>(eax) = 3;
    memory<u8>(eax + 4) = u8(0);
    wordAC = (entry - 0xC4);
    eax = (entry - 0xCC);
    wordAC = (entry - 0xCC);
    memory<u32>(eax) = 3;
    edx = entry - 0xAD;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0xD4);
    ecx = entry - 0xA0;
    wordAC = (entry - 0xD4);
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::deadMeat;  // "deadMeat"
    enter(c, entry - 0xD4, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x298);  // LuaReader_ReadFieldOrDefault
    if (part<u8>(wordB0, 3) == 0) goto at9272FA;
    memory<u8>(esi + 0x5D) = u8(1);
    memory<u32>(esi + 0x70) = 1;
at9272FA:
    x0 = {};
    eax = (entry - 0xC4);
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    wordAC = (entry - 0xC4);
    eax = (entry - 0xCC);
    wordAC = (entry - 0xCC);
    memory<u32>(eax) = 2;
    ecx = entry - 0xA4;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0xD4);
    ecx = entry - 0xA0;
    wordAC = (entry - 0xD4);
    memory<u32>(eax) = ebp;
    memory<u32>(eax + 4) = game::exe::var::text::invincible;  // "invincible"
    enter(c, entry - 0xD4, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x2F2);  // LuaReader_ReadFieldOrDefault
    { const u32 bits = wordA4; x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at927369;
    edx = memory<u32>(esi);
    fpu.push(part<float>(wordA4, 0));
    eax = memory<u32>(edx + 0xF4);
    wordC0 = ecx;
    ecx = esi;
    part<float>(wordC0, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, eax, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x319);
at927369:
    ecx = entry - 0xA0;
    enter(c, entry - 0xBC, game::exe::fn::saved::leaveKey, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x322);  // LuaReader_LeaveKeyThunk
    ecx = entry - 0xA0;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xBC, game::exe::fn::saved::endReader, game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor + 0x336);  // LuaReader_DestroyStackInstance
at927386:
    ecx = wordC;
    edi = wordBC;
    esi = wordB8;
    memory<u32>(x32::g_fs) = ecx;
    ebp = wordB4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_MissionEntity_ApplySpawnDescriptor), "lanec_scene", "MissionEntity_ApplySpawnDescriptor", enter_927050},
};
const bool installed = install(rows);
}  // namespace
}
