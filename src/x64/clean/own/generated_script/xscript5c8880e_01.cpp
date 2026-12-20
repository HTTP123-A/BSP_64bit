// xscript5c8880e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript5c8880e_calls.h"
#include "own/shared/k3_direct.h"
#include "../auto/plain_support.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript5c8880e {
namespace {
// 5C8880
MissionRecord* function_5C8880(MissionRecord* missionRecord, MissionRecord* missionRecord2, MissionRecord* missionRecord3) {
    exe::function_5C8170(missionRecord, missionRecord2, missionRecord3);
    const s32 value = s32(addressOf(missionRecord2) - addressOf(missionRecord)) / 1076;
    return advance(missionRecord3, value * 1076);
}

// 5C92F0
Object_3* function_5C92F0(MissionTree* self, Object_3* object, MissionTree* missionTree, MissionRecord* missionRecord, MissionTree* missionTree2, MissionRecord* missionRecord2) {
    checked::checkIteratorOwner(addressOf(missionTree), addressOf(missionTree2));
    if (missionRecord != missionRecord2) {
        auto* result = exe::function_5C8880(missionRecord2, self->field_8, missionRecord);
        auto* child_8 = self->field_8.get();
        for (auto* missionRecord3 = result; missionRecord3 != child_8; missionRecord3 += 269) {
            exe::MissionRecord_Destroy_Provisional(missionRecord3);
        }
        self->field_8.address = addressOf(result);
    }
    object->missionTree_0.address = addressOf(missionTree);
    object->missionRecord_4.address = addressOf(missionRecord);
    return object;
}

// 5C9F70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_5C9F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_MissionTree_ReadGroupFromLua);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x448u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = memory<u32>(esp + 0x464);
    push(c, edi);
    esp -= 8;
    eax = esp;
    edi = ecx;
    memory<u32>(esp + 0x18) = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = edi;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::groupName;  // "groupName"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, edx, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x59);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(esp + 0x18) = esp;
    ecx = edi + 8;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::helpLine;  // "helpLine"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, eax, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x8D);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(esp + 0x18) = esp;
    ecx = edi + 0x10;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::gratMsg;  // "gratMsg"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, eax, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0xC1);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 5;
    memory<u32>(esp + 0x18) = esp;
    ecx = esp + 0x20;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::gratDate;  // "gratDate"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x20) = esp;
    enter(c, esp, eax, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0xF6);
    ecx = truncated(memory<float>(esp + 0x18));
    edx = truncated(memory<float>(esp + 0x1C));
    eax = truncated(memory<float>(esp + 0x20));
    memory<u32>(edi + 0x18) = ecx;
    memory<u32>(edi + 0x1C) = edx;
    memory<u32>(edi + 0x20) = eax;
    ebp = memory<u32>(edi + 0x2C);
    edi += 0x24u;
    if (memory<u32>(edi + 4) <= ebp) goto at5CA091;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x121);  // LIBCRT_unmatched_00bf6713
at5CA091:
    ebx = memory<u32>(edi + 4);
    if (ebx <= memory<u32>(edi + 8)) goto at5CA09E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x12E);  // LIBCRT_unmatched_00bf6713
at5CA09E:
    push(c, ebp);
    push(c, edi);
    push(c, ebx);
    push(c, edi);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::script::fn_5C92F0, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x13E);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::missions;  // "missions"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x15D);
    ebx = 1;
at5CA0D2:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x18) = esp;
    enter(c, esp, eax, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x17D);
    if (u8(eax) == 0) goto at5CA186;
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::script::BSP_MissionRecord_Construct_Provisional, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x18E);  // MissionRecord_Construct_Provisional
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x464) = 0;
    enter(c, esp, game::exe::fn::script::BSP_MissionTree_PushBackMission, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x1A1);  // MissionTree_PushBackMission
    ecx = esp + 0x24;
    memory<u32>(esp + 0x460) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::script::BSP_MissionRecord_Destroy_Provisional, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x1B5);  // MissionRecord_Destroy_Provisional
    ebp = memory<u32>(edi + 8);
    if (memory<u32>(edi + 4) <= ebp) goto at5CA132;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x1C2);  // LIBCRT_unmatched_00bf6713
at5CA132:
    eax = ebp - 0x434;
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x14) = ebp;
    if (!carry && !zero) goto at5CA146;
    if (eax >= memory<u32>(edi + 4)) goto at5CA14B;
at5CA146:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x1DB);  // LIBCRT_unmatched_00bf6713
at5CA14B:
    ebp += 0xFFFFFBCCu;
    eax = edi;
    if (ebp < memory<u32>(eax + 8)) goto at5CA15D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x1ED);  // LIBCRT_unmatched_00bf6713
at5CA15D:
    edx = memory<u32>(esi);
    eax = 1;
    push(c, ebx);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x1FD);
    push(c, esi);
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_MissionTree_ReadMissionFromLua, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x205);  // MissionTree_ReadMissionFromLua
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x20E);
    ebx += 1;
    goto at5CA0D2;
at5CA186:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua + 0x21F);
    ecx = memory<u32>(esp + 0x458);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x454u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_5C8880), "auto_script", "function_5C8880", GAME_CDECL(function_5C8880)},
    {EXE_ROW(fn::script::fn_5C92F0), "auto_script", "function_5C92F0", GAME_MEMBER(function_5C92F0)},
    {EXE_ROW(fn::script::BSP_MissionTree_ReadGroupFromLua), "auto_script", "MissionTree_ReadGroupFromLua", enter_5C9F70},
};
extern "C" const x32::Fn k3a_005C9F70 = enter_5C9F70; extern "C" void k3_005C9F70(x32::Cpu& c) { k3a_005C9F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C8880 = GAME_CDECL(function_5C8880); extern "C" void k3_005C8880(x32::Cpu& c) { k3a_005C8880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C92F0 = GAME_MEMBER(function_5C92F0); extern "C" void k3_005C92F0(x32::Cpu& c) { k3a_005C92F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
