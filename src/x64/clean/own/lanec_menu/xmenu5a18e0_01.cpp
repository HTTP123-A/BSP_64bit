// xmenu5a18e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5a18e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5a18e0 {
namespace {
// 5A18E0
Object_2* function_5A18E0(Object_1* self, Object_2* out, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_3 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    out->field_0.address = object->field_0.address;
    out->field_4.address = addressOf(child_44);
    return out;
}

// 5A8EF0
bool HudMapScreen_OccludesLowerLevels() {
    return true;
}

// 5AB140
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5AB140(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudMapScreen_Destruct, game::exe::fn::shared::fn_5AB140 + 0x8);  // HudMapScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5AB158;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_5AB140 + 0x15);  // _free
at5AB158:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5B5C00
void function_5B5C00() {

}

// 5B7090
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5B7090(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebx;
    word8 = esi;
    esi = arg2;
    ebx = arg3;
    wordC = edi;
    edi = arg1;
    ecx = esi;
    ecx -= edi;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 1);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax = eax + eax * 2;
    eax += eax;
    eax += eax;
    ecx = eax;
    eax = ebx;
    eax -= ecx;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    edx = esi;
    if (zero) goto at5B70E5;
    ecx = ebx + 8;
    esi -= ebx;
    goto at5B70D0;
at5B70D0:
    ebx = memory<u32>(edx - 8);
    edx -= 0xCu;
    ecx -= 0xCu;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(ecx - 4) = ebx;
    ebx = memory<u32>(esi + ecx);
    memory<u32>(ecx) = ebx;
    if (!zero) goto at5B70D0;
at5B70E5:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 5B7DC0
MessageResourceReference* MessageResourceReference_CopyConstruct(MessageResourceReference* self, Ref<Object_6>* to) {
    self->field_0.address = 0;
    auto* to2 = (*to).get();
    if (to2) {
        self->field_0.address = addressOf(to2);
        hold(to2);
    }
    return self;
}

// 5C0800
s32 HudMinimapScreen_CollectChildren(HudMinimapScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_1C);
}

// 5C0910
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5C0910(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudMinimapScreen_Destruct, game::exe::fn::shared::fn_5C0910 + 0x8);  // HudMinimapScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5C0928;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_5C0910 + 0x15);  // _free
at5C0928:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5C27F0
void MissionTreeScreen_Enter() {

}

// 5C2800
void MissionTreeScreen_Exit() {

}

// 5C2830
void MissionTreeScreen_OnListboxActivateNoOp(u32, u32) {

}

// 5C2840
void MissionTreeScreen_OnListboxSelectionChangedNoOp(u32, u32) {

}

// 5C5600
// to polish: 10 places without a name
void MissionTree_StartSelectedMission(MissionTree* self) {
    auto* selectedMission = exe::MissionTreeScreen_GetSelectedMission(self);
    auto* string = as<String>(advance(g_E188A8.get(), 8600));
    auto* object = as<Object_12>(advance(selectedMission, (at<u8>(selectedMission, 184) == 0) * 340 + 184));
    string->assign(*selectedMission);
    s32 value = at<s32>(selectedMission, 36);
    if (value == 0) value = game::exe::var::data::data_E1952F;
    exe::Game_SetPendingScene(g_E188A8, value, 0);
    StringVector stringVector{};
    stringVector.field_4 = 0;
    stringVector.field_8 = 0;
    stringVector.field_C = 0;
    stringVector.field_10.length = 0;
    stringVector.field_10.characters.address = 0;
    stringVector.field_18 = 1;
    exe::StringVector_Assign(&stringVector, &object->field_64);
    auto* string2 = advance(selectedMission, 8);
    stringVector.field_10.assign(*string2);
    stringVector.field_18 = at<u8>(selectedMission, 524);
    exe::LoadingScreen_SetMissionText(&stringVector);
    auto* string3 = &g_E188A8->field_6B8;
    string3->assign(*selectedMission);
    exe::MissionStats_ResetForMission(selectedMission);
    if (object->field_4 == 0) {
        const s32 value2 = at<s32>(selectedMission, 180);
        if (value2 == 3) {
            auto* game2 = g_E188A8.get();
            game2->difficulty = game2->field_6B0;
        }
        else {
            g_E188A8->difficulty = value2;
        }
        exe::Game_RequestMissionStart();
    }
    else {
        exe::BriefingScreen_SetMissionData(g_E198AC->briefingScreen_64, selectedMission, at<u8>(selectedMission, 184) == 0);
        exe::FrontEndManager_PushInterfaceRequest(g_E198AC, 1, 0);
    }
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
    exe::Game_ClearPendingMissionName(&stringVector, 0);
}

// 5C81B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5C81B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    esi = arg2;
    if (ebx == esi) goto at5C81E1;
    wordC = edi;
    edi = arg3;
at5C81C3:
    esi -= 0x434u;
    edi -= 0x434u;
    word10 = esi;
    ecx = edi;
    enter(c, entry - 0x10, game::exe::fn::script::BSP_MissionRecord_Assign_Provisional, game::exe::fn::shared::fn_5C81B0 + 0x27);  // MissionRecord_Assign_Provisional
    if (esi != ebx) goto at5C81C3;
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
at5C81E1:
    eax = arg3;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// 5CA8E0
s32 MissionTreeScreen_GetScreenId() {
    return 2;
}

// 5CAA20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5CAA20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::script::BSP_MissionTreeScreen_Destruct, game::exe::fn::shared::fn_5CAA20 + 0x8);  // MissionTreeScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5CAA38;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_5CAA20 + 0x15);  // _free
at5CAA38:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5CAF60
void HudMovieCameraDebugScreen_UpdateNoOp(u32) {

}

// 5CB8C0
HudMovieScreen* SessionMessage52_ScalarDelete(HudMovieScreen* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 5CBAD0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5CBAD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudMovieScreen_Destruct, game::exe::fn::shared::fn_5CBAD0 + 0x8);  // HudMovieScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5CBAE8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_5CBAD0 + 0x15);  // _free
at5CBAE8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5CC700
VehicleCameraArray* VehicleCameraArray_Construct(VehicleCameraArray* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    exe::VehicleCameraLimits_Initialize(&self->field_48);
    return self;
}

// 5CDF30
s32 HudMovieScreen_CollectChildren(HudMovieScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->camera);
}

// 5CDF40
s32 HudEngineMovieScreen_CollectChildren(HudEngineMovieScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_18);
}

// 5CE5D0
s32 HudMovieCameraDebugScreen_CollectChildren(HudMovieCameraDebugScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_1C);
}

// 5CE6D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5CE6D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::camera::BSP_HudMovieCameraDebugScreen_Destruct, game::exe::fn::shared::fn_5CE6D0 + 0x8);  // HudMovieCameraDebugScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5CE6E8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_5CE6D0 + 0x15);  // _free
at5CE6E8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5CE740
void MultiChatScreen_EnterNoOp() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_5A18E0), "lanec_menu", "function_5A18E0", GAME_MEMBER(function_5A18E0)},
    {EXE_ROW(fn::menu::HudMapScreen_OccludesLowerLevels), "lanec_menu", "HudMapScreen_OccludesLowerLevels", GAME_STDCALL(HudMapScreen_OccludesLowerLevels)},
    {s32(game::exe::fn::shared::fn_5AB140), "lanec_menu", "sub_5AB140", enter_5AB140},
    {EXE_ROW(fn::menu::function_5B5C00), "lanec_menu", "function_5B5C00", GAME_STDCALL(function_5B5C00)},
    {s32(game::exe::fn::shared::fn_5B7090), "lanec_menu", "sub_5B7090", enter_5B7090},
    {EXE_ROW(fn::files::BSP_MessageResourceReference_CopyConstruct), "lanec_menu", "MessageResourceReference_CopyConstruct", GAME_MEMBER(MessageResourceReference_CopyConstruct)},
    {EXE_ROW(fn::menu::HudMinimapScreen_CollectChildren), "lanec_menu", "HudMinimapScreen_CollectChildren", GAME_MEMBER(HudMinimapScreen_CollectChildren)},
    {s32(game::exe::fn::shared::fn_5C0910), "lanec_menu", "sub_5C0910", enter_5C0910},
    {EXE_ROW(fn::menu::MissionTreeScreen_Enter), "lanec_menu", "MissionTreeScreen_Enter", GAME_STDCALL(MissionTreeScreen_Enter)},
    {EXE_ROW(fn::menu::MissionTreeScreen_Exit), "lanec_menu", "MissionTreeScreen_Exit", GAME_STDCALL(MissionTreeScreen_Exit)},
    {EXE_ROW(fn::menu::MissionTreeScreen_OnListboxActivateNoOp), "lanec_menu", "MissionTreeScreen_OnListboxActivateNoOp", GAME_STDCALL(MissionTreeScreen_OnListboxActivateNoOp)},
    {EXE_ROW(fn::menu::MissionTreeScreen_OnListboxSelectionChangedNoOp), "lanec_menu", "MissionTreeScreen_OnListboxSelectionChangedNoOp", GAME_STDCALL(MissionTreeScreen_OnListboxSelectionChangedNoOp)},
    {EXE_ROW(fn::menu::MissionTree_StartSelectedMission), "lanec_menu", "MissionTree_StartSelectedMission", GAME_MEMBER(MissionTree_StartSelectedMission)},
    {s32(game::exe::fn::shared::fn_5C81B0), "lanec_menu", "sub_5C81B0", enter_5C81B0},
    {EXE_ROW(fn::menu::MissionTreeScreen_GetScreenId), "lanec_menu", "MissionTreeScreen_GetScreenId", GAME_STDCALL(MissionTreeScreen_GetScreenId)},
    {s32(game::exe::fn::shared::fn_5CAA20), "lanec_menu", "sub_5CAA20", enter_5CAA20},
    {EXE_ROW(fn::menu::HudMovieCameraDebugScreen_UpdateNoOp), "lanec_menu", "HudMovieCameraDebugScreen_UpdateNoOp", GAME_STDCALL(HudMovieCameraDebugScreen_UpdateNoOp)},
    {EXE_ROW(fn::menu::SessionMessage52_ScalarDelete), "lanec_menu", "SessionMessage52_ScalarDelete", GAME_MEMBER(SessionMessage52_ScalarDelete)},
    {s32(game::exe::fn::shared::fn_5CBAD0), "lanec_menu", "sub_5CBAD0", enter_5CBAD0},
    {EXE_ROW(fn::menu::VehicleCameraArray_Construct), "lanec_menu", "VehicleCameraArray_Construct", GAME_MEMBER(VehicleCameraArray_Construct)},
    {EXE_ROW(fn::menu::HudMovieScreen_CollectChildren), "lanec_menu", "HudMovieScreen_CollectChildren", GAME_MEMBER(HudMovieScreen_CollectChildren)},
    {EXE_ROW(fn::menu::HudEngineMovieScreen_CollectChildren), "lanec_menu", "HudEngineMovieScreen_CollectChildren", GAME_MEMBER(HudEngineMovieScreen_CollectChildren)},
    {EXE_ROW(fn::menu::HudMovieCameraDebugScreen_CollectChildren), "lanec_menu", "HudMovieCameraDebugScreen_CollectChildren", GAME_MEMBER(HudMovieCameraDebugScreen_CollectChildren)},
    {s32(game::exe::fn::shared::fn_5CE6D0), "lanec_menu", "sub_5CE6D0", enter_5CE6D0},
    {EXE_ROW(fn::menu::MultiChatScreen_EnterNoOp), "lanec_menu", "MultiChatScreen_EnterNoOp", GAME_STDCALL(MultiChatScreen_EnterNoOp)},
};
extern "C" const x32::Fn k3a_005A18E0 = GAME_MEMBER(function_5A18E0); extern "C" void k3_005A18E0(x32::Cpu& c) { k3a_005A18E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
