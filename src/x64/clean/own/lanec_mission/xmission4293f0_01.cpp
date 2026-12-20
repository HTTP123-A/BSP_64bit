// xmission4293f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission4293f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission4293f0 {
namespace {
// 4293F0
void BitCursor_ReadNumericFloat(BitCursor* self, Object_48* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Object_48& local = argumentObject<Object_48>(2);
    if (part<u8>(local.field_0, 0) != 0) {
        part<u8>(local.field_0, 0) = 0;
        exe::BitCursor_ReadBits(self, &local, 1);
        if (part<u8>(local.field_0, 0) == 1) {
            object->field_0 = bitsOf(0.0f);
            return;
        }
    }
    const s32 value_C = local.field_C;
    if (value_C == 32) {
        exe::BitCursor_ReadBits(self, object, value_C);
    }
    else {
        local.field_0 = 0;
        float x{};
        if (local.field_4 == 0) {
            exe::BitCursor_ReadBits(self, &local, value_C);
            float x2 = float(local.field_0);
            if (local.field_0 < 0) x2 += 4.2949673e+09f;
            local.field_0 = (1u << s32(value_C & 0x1Fu)) - 1;
            x = x2 / float(local.field_0);
        }
        else {
            exe::BitCursor_ReadBits(self, &local, value_C);
            if (value_C < 32) {
                const u32 value = 0xFFFFFFFFu << s32((value_C - 1) & 0x1Fu);
                if (local.field_0 & value) local.field_0 |= value;
            }
            const float x3 = float(local.field_0);
            local.field_0 = (1u << s32((value_C - 1) & 0x1Fu)) - 1;
            x = x3 / float(local.field_0);
        }
        object->field_0 = bitsOf(x);
    }
    const float x_8 = local.field_8;
    if (x_8 != 3.4028235e+38f) object->field_0 = bitsOf(x_8 * floatOf(object->field_0));
}

// 4295C0
// to polish: block left with break
void BitCursor_WriteNumericFloat(BitCursor* self, float x1, s32 arg2, s32 arg3, s32 arg4, u32 arg5) {
    Object_49& local2 = argumentObject<Object_49>(2);
    if (part<u8>(local2.field_0, 0) != 0) {
        const bool yes = x1 == 0.0f;
        part<u8>(local2.field_0, 0) = yes;
        exe::BitCursor_WriteBits(self, &local2, 1);
        if (yes) return;
    }
    do {
        const float x_8 = local2.field_8;
        if (x_8 != 3.4028235e+38f) {
            local2.field_0 = x1 / x_8;
            if (-1.0f > local2.field_0) {
                x1 = -1.0f;
            }
            else {
                x1 = local2.field_0;
                if (x1 > 1.0f) {
                    local2.field_0 = 1.0f;
                    break;
                }
            }
        }
        local2.field_0 = x1;
    } while (false);
    const u32 value_C = local2.field_C;
    if (value_C == 32u) {
        exe::BitCursor_WriteBits(self, &local2, value_C);
        return;
    }
    if (part<u8>(local2.field_4, 0) != 0) {
        local2.field_4 = (1u << s32((value_C - 1) & 0x1Fu)) - 1;
        const float x = float(local2.field_4) * local2.field_0;
        if (!(x > 0.0f)) {
            local2.field_0 = floatOf(s32(x - 0.5f));
            exe::BitCursor_WriteBits(self, &local2, value_C);
            return;
        }
        local2.field_0 = floatOf(s32(x + 0.5f));
        exe::BitCursor_WriteBits(self, &local2, value_C);
        return;
    }
    local2.field_4 = (1u << s32(value_C & 0x1Fu)) - 1;
    const float x2 = float(local2.field_4) * local2.field_0;
    s32 local{};
    s32 local3{};
    if (x2 > 0.0f) {
        local2.field_4 = part<u16>(local2.field_0, 0) | 0xC00u;
        local = s32(s64(x2 + 0.5f));
        local3 = local;
    }
    else {
        local2.field_4 = part<u16>(local2.field_0, 0) | 0xC00u;
        local = s32(s64(x2 - 0.5f));
        local3 = local;
    }
    local2.field_0 = floatOf(local3);
    exe::BitCursor_WriteBits(self, &local2, value_C);
}

// 44D0C0
String* STL_NativeStringRange_UninitializedCopy(s32 value, s32 extra, String* string, u32, u32, u32) {
    for (;;) {
        if (value == extra) return string;
        exe::NativeString_ConstructCopy(string, value);
        ++string;
        value += 8;
    }
}

// 45F970
// to polish: 27 places without a name
void EngineMovie_Advance(EngineMovie* self, s32 extra, float x1) {
    if (x1 > 1.0f) x1 = 0.01f;
    const s32 value_60 = self->field_60;
    if (value_60 == 0 || value_60 == 3) return;
    if (value_60 == 2) x1 *= 0.5f;
    auto* object = &self->field_C;
    auto* object2 = object;
    s32 value = 2;
    float x = 0.0f;
    s32 value2{};
    for (;;) {
        auto* object3 = advance(object2, 40);
        value2 = value - 1;
        const float x2 = at<float>(object2, -4) + x + at<float>(object3, -40) + at<float>(object3, -36);
        const float x3 = x2 + at<float>(object3, -32) + at<float>(object3, -28) + at<float>(object3, -24);
        x = x3 + at<float>(object3, -20) + at<float>(object3, -16) + at<float>(object3, -12) + at<float>(object3, -8);
        if (value == 1) break;
        object2 = object3;
        value = value2;
    }
    s32 value3 = value2 + 2;
    const float x4 = (x + x1) / 21.0f;
    for (;;) {
        auto* object4 = advance(object, 32);
        const s32 value4 = value3 - 1;
        at<float>(object4, -36) = object->field_0;
        at<float>(object4, -32) = at<float>(object4, -28);
        at<float>(object4, -28) = at<float>(object4, -24);
        at<float>(object4, -24) = at<float>(object4, -20);
        at<float>(object4, -20) = at<float>(object4, -16);
        at<float>(object4, -16) = at<float>(object4, -12);
        at<float>(object4, -12) = at<float>(object4, -8);
        at<float>(object4, -8) = at<float>(object4, -4);
        if (value3 == 1) break;
        object = object4;
        value3 = value4;
    }
    self->field_48 = self->field_4C;
    self->field_4C = self->field_50;
    self->field_50 = bitsOf(self->field_54);
    self->field_54 = x1;
    const float x5 = self->field_4 + x4;
    self->field_4 = x5;
    if (!(x5 >= self->field_0)) {
        exe::EngineMovie_UpdateTracks(self);
        return;
    }
    exe::EngineMovie_Stop(self, extra);
}

// 4E4000
// to polish: 4 places without a name, block left with break
void Game_EnterFrontEndShell(Game* self) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.length = 0;
    g_F8D394->field_18 = 0x20000000;
    at<s32>(&string, 8) = addressOf(self);
    callVirtual(g_F8D394.get(), 28, {kText_Textures_before_mainmenu});
    exe::SoundSystem_SampleFmodMemoryStats(kText_Sounds_before_mainmenu);
    exe::STL_inst_86B0B0(exe::GameplayEffectManager_GetSingleton(0), kText_Effects_before_mainmenu);
    auto* object_27 = g_E198C8.get();
    if (object_27) {
        callVirtual(object_27, 0, {1});
        g_E198C8.address = 0;
    }
    bool leave{};
    s32 value{};
    do {
        const s32 value_719C = self->field_719C;
        leave = false;
        if (u8(value_719C) != 0) {
            if (g_E198B8 && g_E198AC) {
                leave = true;
                break;
            }
            if (u8(value_719C) != 0) {
                value = kText_GILoading_SLM_LOAD_FRONTEND_RETURN;
                break;
            }
        }
        value = kText_GILoading_SLM_LOAD_FRONTEND;
    } while (false);
    if (!leave) {
        exe::NativeString_Assign(&string, value);
        struct { FileBlock part; u8 rest[24]; } fileBlock_{};
        FileBlock& fileBlock = fileBlock_.part;
        exe::FileBlock_Construct(&fileBlock, &string, 1);
        string.destroy();
        struct { LoadingScreen part; u8 rest[24]; } loadingScreen_{};
        LoadingScreen& loadingScreen = loadingScreen_.part;
        exe::LoadingScreen_PublishConfig(exe::LoadingScreen_BuildDefaultConfig(&loadingScreen));
        exe::Game_ClearPendingMissionName(&loadingScreen, 3);
        exe::LoadingScreen_Begin(0);
        exe::FileBlock_Destroy(&fileBlock);
    }
    exe::LoadingScreen_ReportProgress(s32(floatBits(0.1f)));
    exe::Game_OnInit(g_E188A8);
    exe::Game_PollPlatformSessionEvents(self);
    if (self->state != 3) {
        exe::LoadingScreen_End();
        return;
    }
    if (!g_E198B8) {
        auto* allocate2 = as<OptionsMenu>(allocate(76u));
        string.length = addressOf(allocate2);
        Object_29* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::OptionsMenu_Construct(allocate2);
        }
        g_E198B8.address = addressOf(construct);
        callVirtual(construct, 1);
    }
    if (!g_E198AC) {
        auto* allocate3 = as<OptionsMenu>(allocate(120u));
        string.length = addressOf(allocate3);
        FrontEndManager* construct2{};
        if (!allocate3) {
            construct2 = nullptr;
        }
        else {
            construct2 = exe::MainMenu_Construct(allocate3);
        }
        g_E198AC.address = addressOf(construct2);
        callVirtual(construct2, 1 /* OnObservedReleased */);
    }
    if (!g_E198B4) {
        auto* allocate4 = as<OptionsMenu>(allocate(104u));
        string.length = addressOf(allocate4);
        Object_31* construct3{};
        if (!allocate4) {
            construct3 = nullptr;
        }
        else {
            construct3 = exe::MultiMenu_Construct(allocate4);
        }
        g_E198B4.address = addressOf(construct3);
        callVirtual(construct3, 1);
    }
    auto* luaMachine_4 = self->scriptHost->luaMachine_4.get();
    if (luaMachine_4) exe::LuaMachine_RunString(luaMachine_4, kText_collectgarbage_collect, 0, 0, 2);
    auto* frontEndManager = g_E198AC.get();
    if (frontEndManager->currentInterface != 4) exe::FrontEndManager_PushInterfaceRequest(frontEndManager, 1, 0);
    callVirtual(g_E198AC.get(), 2 /* NoOpRet4 */);
    exe::MainMenu_StartTitleMusic(5);
    self->state = 5;
    if (exe::Game_AcceptPendingInvite(5)) exe::Game_RaiseMultiplayerMenu(self);
    String string2{};
    exe::NativeString_Assign(&string2, kText_GA_HM);
    auto* game2 = g_E188A8.get();
    const s32 value_6F4 = game2->field_6F4;
    void* p = &game2->field_6F0;
    string.length = 1;
    String string3{};
    auto* result = exe::function_4C8B80(p, &string3, &string2);
    checked::checkIteratorOwner(at<u32>(result, 0), addressOf(p));
    s32 value2{};
    if (result->field_4 == value_6F4 && exe::LegacySave_MidwayFolderPreexisted(5)) {
        value2 = 1;
    }
    else {
        value2 = 0;
    }
    string2.destroy();
    if (u8(value2) != 0) {
        exe::NativeString_Assign(&string2, kText_GA_HM);
        const s32 achievementId = exe::AwardRegistry_GetAchievementId(g_E19900, &string2);
        string2.destroy();
        if (u32(achievementId - 1) <= 98u && exe::XenonSystemManager_IsLiveEnabledAccount(g_F8ABE8) && exe::XenonSystemManager_IsSignedIntoLive(g_F8ABE8)) {
            exe::OnlineAwards_GrantIfSessionActive(g_F8ABE8, achievementId);
            exe::NativeString_Assign(&string3, kText_GA_HM);
            exe::AwardTracker_RecordAtLeast(&g_E188A8->profile, &string3, 1);
            exe::NativeString_DestroyStorage(&string3);
        }
    }
    exe::LoadingScreen_End();
    Session* session = pointer<Session>(at<s32>(&string, 8) + 7920);
    if (session->field_27D != 0) exe::Session_SetMode(session, 0);
    session->field_27D = 0;
}

// 53BAB0
// to be polished: plain form, because: takes a list of arguments
void enter_53BAB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    ecx = arg2;
    edx = arg1;
    eax = entry + 0xC;
    word4 = eax;
    word8 = ecx;
    wordC = 0x210u;
    word10 = edx;
    enter(c, entry - 0x10, game::exe::fn::other::fn_BF7289, game::exe::fn::app::BSP_FrameStats_Printf + 0x19);
    c.esp = entry + 4; return;
}

// 53BB40
void FrameStats_ResetAccumulators(FrameStats* self) {
    self->field_90 = 0;
    self->field_8C = 0;
    self->field_50 = 0;
    self->field_4C = 0;
    self->field_58 = 0;
    self->field_54 = 0;
    self->field_60 = 0;
    self->field_5C = 0;
    self->field_68 = 0;
    self->field_64 = 0;
    self->field_70 = 0;
    self->field_6C = 0;
    self->field_78 = 0;
    self->field_74 = 0;
    self->field_80 = 0;
    self->field_7C = 0;
    self->field_88 = 0;
    self->field_84 = 0;
}

// 53BCC0
// to be polished: plain form, because: number of arguments unknown
void enter_53BCC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFC0u;
    esp -= 0x2BCu;
    push(c, esi);
    esi = ecx;
    { const u32 left = memory<u32>(esi + 8), right = 1, result = u32(left - right); zero = result == 0; }
    push(c, 1);
    memory<u8>(esp + 0xB4) = u8(0);
    push(c, game::exe::var::strings::empty);
    if (!zero) goto at53BFAC;
    ecx = memory<u32>(esi + 0x10);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x30);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x18);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x3F);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x1C);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x4E);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x14);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x5D);  // GuiText_SetLocalisedCString
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(ebp + 8); x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at53BD37;
    memory<u32>(esp + 0x20) = x1.u[0];
    goto at53BD52;
at53BD37:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4C04); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at53BD4C;
    memory<u32>(esp + 0x20) = x1.u[0];
    goto at53BD52;
at53BD4C:
    memory<u32>(esp + 0x20) = x0.u[0];
at53BD52:
    ecx = memory<u32>(game::exe::var::data::data_109CEFC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    enter(c, esp, edx, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x9F);
    memory<u32>(esp + 0x28) = eax;
    fpu.push(memory<s32>(esp + 0x28));
    esp -= 8;
    eax = esp + 0xB8;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDB38));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<double>(esp) = fpu.pop();
    push(c, game::exe::var::text::FPS_1f);  // "FPS:%.1f"
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_FrameStats_Printf, game::exe::fn::app::BSP_FrameStats_FormatLines + 0xCD);  // FrameStats_Printf
    esp += 0x10u;
    push(c, 1);
    ecx = esp + 0xB4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0xE2);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x24);
    push(c, 1);
    edx = esp + 0xB4;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0xF4);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x28);
    push(c, 1);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x106);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(game::exe::var::mission::renderer);
    enter(c, esp, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x111);  // D3D9Renderer_GetDevice
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x10);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x119);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esp + 0x24) = eax;
    fpu.push(memory<s32>(esp + 0x24));
    if (!less) goto at53BDEB;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
at53BDEB:
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDB38));
    esp -= 8;
    eax = esp + 0xB8;
    memory<double>(esp) = fpu.pop();
    push(c, game::exe::var::text::VidM_1f);  // "VidM:%.1f"
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_FrameStats_Printf, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x149);  // FrameStats_Printf
    esp += 0x10u;
    push(c, 1);
    ecx = esp + 0xB4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x2C);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x15E);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x30);
    push(c, 1);
    edx = esp + 0xB4;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x170);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x34);
    push(c, 1);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x182);  // GuiText_SetLocalisedCString
    fpu.push(memory<float>(esp + 0x28));
    esp -= 8;
    memory<double>(esp) = fpu.pop();
    ecx = esp + 0xB8;
    push(c, game::exe::var::text::MEM_1f);  // "MEM:%.1f"
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_FrameStats_Printf, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x19E);  // FrameStats_Printf
    ecx = memory<u32>(esi + 0x38);
    esp += 0x10u;
    push(c, 1);
    edx = esp + 0xB4;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x1B3);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x3C);
    push(c, 1);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x1C5);  // GuiText_SetLocalisedCString
    push(c, 1);
    ecx = esp + 0xB4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x40);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x1D7);  // GuiText_SetLocalisedCString
    fpu.push(memory<float>(esi + 0x68));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    edx = esp + 0xB4;
    push(c, game::exe::var::text::APP_dms);  // "APP:%dms"
    push(c, edx);
    enter(c, esp, game::exe::fn::app::BSP_FrameStats_Printf, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x1F8);  // FrameStats_Printf
    ecx = memory<u32>(esi + 0x44);
    esp += 0xCu;
    push(c, 1);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x20D);  // GuiText_SetLocalisedCString
    push(c, 1);
    ecx = esp + 0xB4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x48);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x21F);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x4C);
    push(c, 1);
    edx = esp + 0xB4;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x231);  // GuiText_SetLocalisedCString
    fpu.push(memory<float>(esi + 0x6C));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    eax = esp + 0xB4;
    push(c, game::exe::var::text::GAM_dms);  // "GAM:%dms"
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_FrameStats_Printf, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x252);  // FrameStats_Printf
    esp += 0xCu;
    push(c, 1);
    ecx = esp + 0xB4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x50);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x267);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x54);
    push(c, 1);
    edx = esp + 0xB4;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x279);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x58);
    push(c, 1);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x28B);  // GuiText_SetLocalisedCString
    fpu.push(memory<float>(esi + 0x70));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    ecx = esp + 0xB4;
    push(c, game::exe::var::text::REN_dms);  // "REN:%dms"
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_FrameStats_Printf, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x2AC);  // FrameStats_Printf
    ecx = memory<u32>(esi + 0x5C);
    esp += 0xCu;
    push(c, 1);
    edx = esp + 0xB4;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x2C1);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x60);
    push(c, 1);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x2D3);  // GuiText_SetLocalisedCString
    push(c, 1);
    ecx = esp + 0xB4;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x64);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x2E5);  // GuiText_SetLocalisedCString
    esi = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at53BFAC:
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x2F4);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x24);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x303);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x28);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x312);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x321);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x30);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x330);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x34);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x33F);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x38);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x34E);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x3C);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x35D);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x40);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x36C);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x44);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x37B);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x48);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x38A);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x4C);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x399);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x50);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x3A8);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x54);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x3B7);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x58);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x3C6);  // GuiText_SetLocalisedCString
    edx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(edx + 0x1FE4) == 0) goto at53C276;
    ecx = memory<u32>(edx + 0x2078);
    if (ecx != 0) goto at53C0A9;
    ecx = memory<u32>(edx + 0x207C);
at53C0A9:
    eax = memory<u32>(ecx + 0x88);
    eax += memory<u32>(ecx + 0x80);
    eax += memory<u32>(ecx + 0x78);
    eax += memory<u32>(ecx + 0x70);
    eax += memory<u32>(ecx + 0x68);
    eax += memory<u32>(ecx + 0x60);
    eax += memory<u32>(ecx + 0x58);
    eax += memory<u32>(ecx + 0x50);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esp + 0x24) = eax;
    fpu.push(memory<s32>(esp + 0x24));
    if (!less) goto at53C0D9;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
at53C0D9:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEDAE8));
    ecx = memory<u32>(edx + 0x2078);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    if (!zero) goto at53C0F7;
    ecx = memory<u32>(edx + 0x207C);
at53C0F7:
    eax = memory<u32>(ecx + 0x84);
    eax += memory<u32>(ecx + 0x7C);
    eax += memory<u32>(ecx + 0x74);
    eax += memory<u32>(ecx + 0x6C);
    eax += memory<u32>(ecx + 0x64);
    eax += memory<u32>(ecx + 0x5C);
    eax += memory<u32>(ecx + 0x54);
    eax += memory<u32>(ecx + 0x4C);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esp + 0x24) = eax;
    fpu.push(memory<s32>(esp + 0x24));
    if (!less) goto at53C124;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
at53C124:
    eax = memory<u32>(edx + 0x2078);
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<float>(esp + 0x28) = float(fpu.pop());
    if (!zero) goto at53C13A;
    eax = memory<u32>(edx + 0x207C);
at53C13A:
    eax = memory<u32>(eax + 0x90);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esp + 0x24) = eax;
    fpu.push(memory<s32>(esp + 0x24));
    if (!less) goto at53C152;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
at53C152:
    eax = memory<u32>(edx + 0x2078);
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<float>(esp + 0x24) = float(fpu.pop());
    if (!zero) goto at53C168;
    eax = memory<u32>(edx + 0x207C);
at53C168:
    ecx = memory<u32>(eax + 0x8C);
    fpu.push(memory<s32>(eax + 0x8C));
    if (s32(ecx) >= 0) goto at53C17E;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
at53C17E:
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    esp -= 0x18u;
    edx = esp + 0x48;
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<double>(esp + 0x10) = fpu[0];
    fpu.push(memory<float>(esp + 0x38));
    memory<double>(esp + 8) = fpu[0];
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<double>(esp) = fpu.pop();
    push(c, game::exe::var::text::UP_1fK_2fK_2fK);  // "UP:_%.1fK_(%.2fK,%.2fK)  "
    push(c, edx);
    enter(c, esp, game::exe::fn::other::BSP_FormatString128, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x4EB);  // FormatString128
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0xD4;
    push(c, 0x210u);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::fn_BF97CB, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x502);
    fpu.push(memory<float>(esp + 0x58));
    esp += 0x14u;
    memory<double>(esp + 0x10) = fpu[0];
    edx = esp + 0x48;
    fpu.push(memory<float>(esp + 0x3C));
    memory<double>(esp + 8) = fpu[0];
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<double>(esp) = fpu.pop();
    push(c, game::exe::var::text::DN_1fK_2fK_2fK);  // "DN:_%.1fK_(%.2fK,%.2fK)  "
    push(c, edx);
    enter(c, esp, game::exe::fn::other::BSP_FormatString128, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x529);  // FormatString128
    eax = esp + 0x50;
    push(c, eax);
    ecx = esp + 0xD4;
    push(c, 0x210u);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::fn_BF97CB, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x540);
    ecx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(ecx + 0x2078);
    esp += 0x2Cu;
    if (eax == 0) goto at53C217;
    ecx = eax;
    goto at53C21D;
at53C217:
    ecx = memory<u32>(ecx + 0x207C);
at53C21D:
    enter(c, esp, game::exe::fn::app::BSP_FrameStats_ResetAccumulators, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x562);  // FrameStats_ResetAccumulators
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) != 2) goto at53C238;
    ecx = memory<u32>(eax + 0x2174);
    goto at53C23E;
at53C238:
    ecx = memory<u32>(eax + 0x2170);
at53C23E:
    edx = memory<u32>(eax + 0x2178);
    eax = memory<u32>(eax + 0x217C);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    ecx = esp + 0x3C;
    push(c, game::exe::var::text::GMsg_d_d_d);  // " GMsg:_%d,_%d,_%d   "
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::BSP_FormatString128, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x59C);  // FormatString128
    edx = esp + 0x44;
    push(c, edx);
    eax = esp + 0xC8;
    push(c, 0x210u);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_BF97CB, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x5B3);
    esp += 0x20u;
at53C276:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(ebp + 8); x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at53C293;
    memory<u32>(esp + 0x20) = x1.u[0];
    goto at53C405;
at53C293:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4C04); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at53C3EE;
    x0 = x1;
    memory<u32>(esp + 0x20) = x0.u[0];
at53C2AD:
    fpu.push(memory<float>(esp + 0x20));
    esp -= 8;
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_CE47A0), fpu[0]);
    edx = truncated(x0.f[0]);
    eax = esp + 0x38;
    memory<double>(esp) = fpu.pop();
    push(c, edx);
    push(c, game::exe::var::text::FPS_d_1fms);  // " FPS:_%d/%.1fms    "
    push(c, eax);
at53C2CC:
    enter(c, esp, game::exe::fn::other::BSP_FormatString128, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x611);  // FormatString128
    esp += 0x14u;
    ecx = esp + 0x30;
    push(c, ecx);
    edx = esp + 0xB4;
    push(c, 0x210u);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::fn_BF97CB, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x62B);
    ecx = memory<u32>(game::exe::var::data::data_109CEFC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    esp += 0xCu;
    enter(c, esp, edx, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x63B);
    memory<u32>(esp + 0x24) = eax;
    fpu.push(memory<s32>(esp + 0x24));
    esp -= 8;
    eax = esp + 0x38;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDB38));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<double>(esp) = fpu.pop();
    push(c, game::exe::var::text::MEM_1fM);  // " MEM:_%.1fM  "
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_FormatString128, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x666);  // FormatString128
    ecx = esp + 0x40;
    push(c, ecx);
    edx = esp + 0xC4;
    push(c, 0x210u);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::fn_BF97CB, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x67D);
    ecx = memory<u32>(esi + 0x10);
    esp += 0x1Cu;
    push(c, 0);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x692);  // GuiText_SetLocalisedCString
    { const u32 bits = memory<u32>(esi + 0x7C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_CE47A0), fpu[0]);
    eax = truncated(fpu.pop());  // to a whole number
    ecx = truncated(memory<float>(esp + 0x20));
    push(c, eax);
    push(c, ecx);
    edx = esp + 0xB8;
    push(c, game::exe::var::text::min_d_fps_dms);  // "min: %d fps/%dms"
    push(c, edx);
    enter(c, esp, game::exe::fn::app::BSP_FrameStats_Printf, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x6C6);  // FrameStats_Printf
    ecx = memory<u32>(esi + 0x18);
    esp += 0x10u;
    push(c, 1);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x6DB);  // GuiText_SetLocalisedCString
    { const u32 bits = memory<u32>(esi + 0x80); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_CE47A0), fpu[0]);
    eax = truncated(fpu.pop());  // to a whole number
    ecx = truncated(memory<float>(esp + 0x20));
    push(c, eax);
    push(c, ecx);
    edx = esp + 0xB8;
    push(c, game::exe::var::text::max_d_fps_dms);  // "max: %d fps/%dms"
    push(c, edx);
    enter(c, esp, game::exe::fn::app::BSP_FrameStats_Printf, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x712);  // FrameStats_Printf
    ecx = memory<u32>(esi + 0x1C);
    esp += 0x10u;
    push(c, 1);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::app::BSP_FrameStats_FormatLines + 0x727);  // GuiText_SetLocalisedCString
    esi = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at53C3EE:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x20) = x0.u[0];
    if (carry || zero) goto at53C2AD;
at53C405:
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_CE47A0), fpu[0]);
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    esp -= 8;
    memory<double>(esp) = fpu.pop();
    push(c, game::exe::var::text::FPS_1f_dms);  // " FPS:_%.1f/%dms  "
    ecx = esp + 0x40;
    push(c, ecx);
    goto at53C2CC;
}

// 5663B0
s32 function_5663B0(Object_43* self, s32 arg1) {
    checked::checkIndex<160>(self, arg1);
    return arg1 * 160 + self->field_4;
}

// 750F90
s32 STL_allocator_allocate(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 24u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 24)));
}

// 751800
MetricStringData* MetricStringData_Construct(MetricStringData* self, s32 arg1) {
    self->field_0 = kTable_MetricStringData;
    exe::function_A529D0(&self->field_4, arg1);
    return self;
}

// 7520A0
void Metric_AddString(Metric* self, s32 arg1, s32 arg2) {
    auto* result = exe::function_A51E50(16);
    Object_5 local{};
    local.metricStringData_4.address = addressOf(result);
    MetricStringData* construct{};
    if (!result) {
        construct = nullptr;
    }
    else {
        construct = exe::MetricStringData_Construct(result, arg2);
    }
    const s32 value_4 = self->field_8->field_4;
    local.metricStringData_0.address = addressOf(construct);
    call(u32(value_4), &self->field_8, {arg1, &local});
}

// 752360
IHashable_iostdnet* STL_inst_752360(s32 value, s32 extra, IHashable_iostdnet* iHashable_iostdnet, u32, u32, u32) {
    for (;;) {
        if (value == extra) return iHashable_iostdnet;
        if (iHashable_iostdnet) {
            exe::function_A529D0(iHashable_iostdnet, value);
            exe::function_A529D0(advance(iHashable_iostdnet, 12), value + 12);
        }
        iHashable_iostdnet = advance(iHashable_iostdnet, 24);
        value += 24;
    }
}

// 7526D0
Object_42* STL_inst_7526D0(Object_41* self, Object_42* object) {
    const s32 value_4 = self->field_4;
    object->field_0.address = 0;
    checked::checkIteratorRange(value_4, at<u32>(self, 8));
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 752900
void STL_inst_752900(ZMemoryPooledObject_iostdnet* self, ZMemoryPooledObject_iostdnet* zMemoryPooledObject_iostdnet, u32, u32) {
    for (; self != zMemoryPooledObject_iostdnet; self += 6) {
        exe::function_A53210(advance(self, 12));
        exe::function_A53210(self);
    }
}

// 754260
void STL_xlen_throw() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 754380
Object_11* STL_inst_754380(Object_11* self, Object_12* object) {
    const u32 value_4 = object->field_4;
    u32 value{};
    if (value_4 == 0u) {
        value = 0u;
    }
    else {
        const u32 value2 = (object->field_8 - s32(value_4)) / 24;
        value = value2;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0xAAAAAAAu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_allocator_allocate(value);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(value * 24);
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(at<u32>(object, 4), value_8);
    const u32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, object->field_8);
    const s32 value3 = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::STL_inst(value_42, value_8, self->field_4, self, value3, value3);
    return self;
}

// 755520
void* STL_inst_755520(Object_13* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_21 == 0);
    }
    u32 local[2]{};
    Object_14 local2{};
    Object_15 local3{};
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
        local3.field_0 = *key;
        exe::STL_inst_754380(&local3.field_4, &local2);
        auto* inst = exe::STL_inst_755320(self, local, self, child_4, &local3);
        const s32 value_8 = local3.field_8;
        self = inst->field_0.get();
        child_4 = inst->field_4.get();
        if (value_8 != 0) {
            exe::STL_inst_752900(value_8, local3.field_C, &local3.field_4, key);
            exe::free(local3.field_8);
        }
        const s32 value_4 = local2.field_4;
        local3.field_8 = 0;
        local3.field_C = 0;
        local3.field_10 = 0;
        if (value_4 != 0) {
            exe::STL_inst_752900(value_4, local2.field_8, &local2, key);
            exe::free(local2.field_4);
        }
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 76A750
void function_76A750() {

}

// 783FA0
Object_45* function_783FA0(Object_44* self, Object_45* object) {
    const s32 value_4 = self->field_4;
    object->field_0.address = 0;
    checked::checkIteratorRange(value_4, at<u32>(self, 8));
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 7BA2E0
Math* Math_HeadingToDirectionXZ(Math* self, float x1) {
    float x = 1.5707964f - x1;
    if (0.0f > x) x += 6.2831855f;
    self->field_0 = float(std::cos(double(x)));
    self->field_4 = 0.0f;
    self->field_8 = float(std::sin(double(x)));
    return self;
}

// 86B0B0
void STL_inst_86B0B0(Object_36* self, u32) {
    auto* object = as<Object_38>(advance(self, 4));
    Object_37 local{};
    local.field_4 = *self->field_8.get();
    local.field_0.address = addressOf(object);
    for (;;) {
        const s32 value_4 = object->field_4;
        checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (local.field_4 == value_4) return;
        exe::STL_IntPointerTree18_IncrementCheckedIterator(&local);
    }
}

// A4D41C
void function_A4D41C(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    call(imported(kImport_xlive_5292), 0, {arg1, arg2, arg3, arg4});
}

// BE3300
void ProfilerCounterRecord_Reset(ProfilerCounterRecord* self) {
    self->hitCount = 0;
    self->depth = 0;
    self->accumulatedTicks = 0;
    self->field_4 = 0;
}

// BE3360
float PerfCounter_TicksToSeconds(PerfCounter* self) {
    return float(double(std::int64_t(self->field_0)) / g_109DB48);
}

// ---- functions whose arguments come in registers
void enter_45F970(Cpu& c) { enterPrivate(c, 1, [&] { return EngineMovie_Advance(incoming<EngineMovie*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::reader::float32), "lanec_mission", "BitCursor_ReadNumericFloat", GAME_MEMBER(BitCursor_ReadNumericFloat)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteNumericFloat), "lanec_mission", "BitCursor_WriteNumericFloat", GAME_MEMBER(BitCursor_WriteNumericFloat)},
    {EXE_ROW(fn::app::STL_NativeStringRange_UninitializedCopy_0044D0C0), "lanec_mission", "STL_NativeStringRange_UninitializedCopy", GAME_REGISTERS(STL_NativeStringRange_UninitializedCopy)},
    {s32(game::exe::fn::planes::BSP_EngineMovie_Advance), "lanec_mission", "EngineMovie_Advance", enter_45F970},
    {EXE_ROW(fn::mission::Game_EnterFrontEndShell), "lanec_mission", "Game_EnterFrontEndShell", GAME_MEMBER(Game_EnterFrontEndShell)},
    {s32(game::exe::fn::app::BSP_FrameStats_Printf), "lanec_mission", "FrameStats_Printf", enter_53BAB0},
    {EXE_ROW(fn::app::BSP_FrameStats_ResetAccumulators), "lanec_mission", "FrameStats_ResetAccumulators", GAME_MEMBER(FrameStats_ResetAccumulators)},
    {s32(game::exe::fn::app::BSP_FrameStats_FormatLines), "lanec_mission", "FrameStats_FormatLines", enter_53BCC0},
    {EXE_ROW(fn::network::fn_5663B0), "lanec_mission", "function_5663B0", GAME_MEMBER(function_5663B0)},
    {EXE_ROW(fn::other::STL_allocator_allocate_00750f90), "lanec_mission", "STL_allocator_allocate", GAME_MEMBER(STL_allocator_allocate)},
    {EXE_ROW(fn::other::BSP_MetricStringData_Construct), "lanec_mission", "MetricStringData_Construct", GAME_MEMBER(MetricStringData_Construct)},
    {EXE_ROW(fn::mission::Metric_AddString), "lanec_mission", "Metric_AddString", GAME_MEMBER(Metric_AddString)},
    {EXE_ROW(fn::other::STL_inst_00752360), "lanec_mission", "STL_inst_752360", GAME_REGISTERS(STL_inst_752360)},
    {EXE_ROW(fn::mission::STL_inst_7526D0), "lanec_mission", "STL_inst_7526D0", GAME_MEMBER(STL_inst_7526D0)},
    {EXE_ROW(fn::other::STL_inst_00752900), "lanec_mission", "STL_inst_752900", GAME_REGISTERS(STL_inst_752900)},
    {EXE_ROW(fn::other::STL_xlen_throw_00754260), "lanec_mission", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::other::STL_inst_00754380), "lanec_mission", "STL_inst_754380", GAME_MEMBER(STL_inst_754380)},
    {EXE_ROW(fn::mission::STL_inst_755520), "lanec_mission", "STL_inst_755520", GAME_MEMBER(STL_inst_755520)},
    {EXE_ROW(fn::mission::fn_76A750), "lanec_mission", "function_76A750", GAME_STDCALL(function_76A750)},
    {EXE_ROW(fn::network::fn_783FA0), "lanec_mission", "function_783FA0", GAME_MEMBER(function_783FA0)},
    {EXE_ROW(fn::other::BSP_Math_HeadingToDirectionXZ), "lanec_mission", "Math_HeadingToDirectionXZ", GAME_MEMBER(Math_HeadingToDirectionXZ)},
    {EXE_ROW(fn::other::STL_inst_0086b0b0), "lanec_mission", "STL_inst_86B0B0", GAME_MEMBER(STL_inst_86B0B0)},
    {EXE_ROW(fn::mission::function_A4D41C), "lanec_mission", "function_A4D41C", GAME_STDCALL(function_A4D41C)},
    {EXE_ROW(fn::mission::ProfilerCounterRecord_Reset), "lanec_mission", "ProfilerCounterRecord_Reset", GAME_MEMBER(ProfilerCounterRecord_Reset)},
    {EXE_ROW(fn::mission::PerfCounter_TicksToSeconds), "lanec_mission", "PerfCounter_TicksToSeconds", GAME_MEMBER(PerfCounter_TicksToSeconds)},
};
extern "C" const x32::Fn k3a_004293F0 = GAME_MEMBER(BitCursor_ReadNumericFloat); extern "C" void k3_004293F0(x32::Cpu& c) { k3a_004293F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004295C0 = GAME_MEMBER(BitCursor_WriteNumericFloat); extern "C" void k3_004295C0(x32::Cpu& c) { k3a_004295C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0044D0C0 = GAME_REGISTERS(STL_NativeStringRange_UninitializedCopy); extern "C" void k3_0044D0C0(x32::Cpu& c) { k3a_0044D0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005663B0 = GAME_MEMBER(function_5663B0); extern "C" void k3_005663B0(x32::Cpu& c) { k3a_005663B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00750F90 = GAME_MEMBER(STL_allocator_allocate); extern "C" void k3_00750F90(x32::Cpu& c) { k3a_00750F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00751800 = GAME_MEMBER(MetricStringData_Construct); extern "C" void k3_00751800(x32::Cpu& c) { k3a_00751800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00752360 = GAME_REGISTERS(STL_inst_752360); extern "C" void k3_00752360(x32::Cpu& c) { k3a_00752360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00754260 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_00754260(x32::Cpu& c) { k3a_00754260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00754380 = GAME_MEMBER(STL_inst_754380); extern "C" void k3_00754380(x32::Cpu& c) { k3a_00754380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076A750 = GAME_STDCALL(function_76A750); extern "C" void k3_0076A750(x32::Cpu& c) { k3a_0076A750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00783FA0 = GAME_MEMBER(function_783FA0); extern "C" void k3_00783FA0(x32::Cpu& c) { k3a_00783FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0086B0B0 = GAME_MEMBER(STL_inst_86B0B0); extern "C" void k3_0086B0B0(x32::Cpu& c) { k3a_0086B0B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
