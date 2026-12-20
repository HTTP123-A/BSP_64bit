// xmenu734e50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu734e50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu734e50e {
namespace {
// 734E50
void NarrativeList_ReplaceAll(NarrativeList* self, String* string, String* string2, s32 arg3) {
    auto* narrativeList = as<NarrativeList>(&self->field_4);
    exe::NarrativeList_Clear(narrativeList);
    NarrativeEntry narrativeEntry{};
    narrativeEntry.field_0 = kTable_NarrativeList;
    narrativeEntry.field_4 = 0;
    narrativeEntry.field_8 = 0;
    narrativeEntry.field_C = 0;
    narrativeEntry.field_10 = 0;
    narrativeEntry.field_14 = 0;
    auto* child_4 = narrativeList->field_4.get();
    auto* buyNode = exe::NarrativeList_BuyNode(child_4, child_4->field_4, &narrativeEntry);
    exe::STL_NarrativeList_Incsize(narrativeList, 1);
    child_4->field_4.address = addressOf(buyNode);
    (*buyNode->field_4.get()).address = addressOf(buyNode);
    exe::NarrativeEntry_Destruct(&narrativeEntry);
    auto* child_42 = narrativeList->field_4.get();
    auto* child_43 = child_42->field_4.get();
    checked::checkIterator(addressOf(child_43) != addressOf(child_42));
    checked::checkIterator(addressOf(child_43) != at<u32>(narrativeList, 4));
    auto* string3 = &child_43->field_C;
    string3->assign(*string);
    auto* string4 = &child_43->field_14;
    string4->assign(*string2);
    child_43->field_1C = arg3;
}

// 735030
MissionNarrative* MissionNarrative_Construct(MissionNarrative* self) {
    auto* narrativeList = &self->field_4;
    self->field_0 = kText_Ts;
    narrativeList->field_4.address = addressOf(exe::MissionNarrativeList_BuyHeadNode());
    narrativeList->field_8 = 0;
    self->field_10.field_0 = kTable_CountdownCallbackHolder;
    self->field_2C.length = 0;
    self->field_2C.characters.address = 0;
    self->field_34 = 0;
    self->field_38.field_0 = kTable_NarrativeCallbackHolder;
    self->field_4C.length = 0;
    self->field_4C.characters.address = 0;
    self->field_54 = 0;
    return self;
}

// 735080
void MissionNarrative_Destruct(MissionNarrative* self) {
    self->field_0 = kText_Ts;
    exe::NarrativeCallbackHolder_Destruct(&self->field_38);
    exe::CountdownCallbackHolder_Destruct(&self->field_10);
    auto* narrativeList = &self->field_4;
    exe::NarrativeList_Clear(narrativeList);
    exe::free(narrativeList->field_4);
    narrativeList->field_4.address = 0;
}

// 735100
// to polish: block left with break
u8 MissionNarrative_Update(MissionNarrative* self, u32) {
    if (self->field_14 != 0 && exe::InputAction_WasPressedThisFrame(231)) exe::MissionNarrative_EndEntry(self);
    LuaArgsHolder luaArgsHolder{};
    String string{};
    u32 value{};
    s32 value2{};
    float x_21F0{};
    do {
        x_21F0 = g_E188A8->field_21F0;
        if (self->field_3C != 0) {
            luaArgsHolder.field_0 = self->field_44;
            const float x_0 = luaArgsHolder.field_0;
            luaArgsHolder.field_0 = x_0 - (g_F876A4 - self->field_48);
            const float x_02 = luaArgsHolder.field_0;
            if (!(0.0f > x_02) && luaArgsHolder.field_0 > 0.0f) {
                auto* hudPanel_58 = g_E198C4->hudPanel_58.get();
                luaArgsHolder.field_0 = x_02 / x_0;
                exe::HudPanel_SetPendingValue(hudPanel_58, luaArgsHolder.field_0, x_02);
                value2 = 1;
                value = 0x1000000u;
                break;
            }
            self->field_3C = 0;
            exe::function_5BCAB0(g_E198C4->hudPanel_58);
            auto* string2 = &self->field_4C;
            if (string2->length != 0) {
                exe::NativeString_CopyConstruct(&string, string2);
                exe::NativeString_AssignCString(string2, s32(game::exe::var::strings::empty));
                const s32 value_54 = self->field_54;
                luaArgsHolder.field_0 = floatOf(value_54);
                self->field_54 = 0;
                exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, &string, value_54, 0, -1);
                exe::LuaArgsHolder_Destroy(&luaArgsHolder);
                auto* characters = string.characters.get();
                if (characters) {
                    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                    value2 = 0;
                    value = 0u;
                    break;
                }
            }
        }
        value2 = 0;
        value = 0u;
    } while (false);
    if (self->field_14 == 0) {
        if (self->field_4.field_8 == 0) return u8(value2);
        auto* child_4 = self->field_4.field_4.get();
        auto* child_0 = child_4->field_0.get();
        auto* narrativeList = &self->field_4;
        checked::checkIterator(addressOf(child_0) != addressOf(child_4));
        exe::MissionNarrative_StartEntry(self, advance(child_0, 12), advance(child_0, 20), child_0->field_1C);
        child_0->field_1C = 0;
        exe::function_734D20(narrativeList, &string, narrativeList, narrativeList->field_4->field_0);
        return 1;
    }
    const s32 value_18 = self->field_18;
    if (value_18 == 0) {
        const float x = 1.0f / self->field_1C * x_21F0 + self->field_28;
        luaArgsHolder.field_0 = x;
        const float x_03 = luaArgsHolder.field_0;
        self->field_28 = x_03;
        if (x_03 >= 1.0f) self->field_18 = 1;
    }
    else {
        const s32 value3 = value_18 - 1;
        if (value_18 == 1) {
            exe::NativeString_Assign(&string, s32(game::exe::var::menu::staysForEver));
            const s32 value4 = exe::NativeString_NotEqualCaseInsensitive(&self->field_2C, &string);
            string.destroy();
            if (u8(value4) != 0) self->field_20 -= x_21F0;
            if (0.0f >= self->field_20) self->field_18 = 2;
            value2 = value >> 24;
            self->field_28 = 1.0f;
        }
        else if (value3 == 1) {
            const float x2 = self->field_28 - 1.0f / self->field_24 * x_21F0;
            self->field_28 = x2;
        }
    }
    float x_28 = self->field_28;
    if (0.0f > x_28) {
        x_28 = 0.0f;
    }
    else if (x_28 > 1.0f) x_28 = 1.0f;
    self->field_28 = x_28;
    exe::Narrative_QueryText(g_E198C4->narrative_A4, self->field_28);
    if (!(self->field_28 > 0.0f)) {
        if (self->field_18 != 2) return u8(value2);
        exe::MissionNarrative_EndEntry(self);
        if (self->field_4.field_8 == 0) return u8(value2);
    }
    return 1;
}

// 7361A0
void Singleton_Destroy_7361A0() {
    if (g_F8BBF8) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_F8BBF8) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_F8BBF8);
            auto* object_17 = g_F8BBF8.get();
            if (object_17) callVirtual(object_17, 0, {1});
            g_F8BBF8.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 736250
void Singleton_Destroy_736250() {
    if (g_F8BC5C) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_F8BC5C) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_F8BC5C);
            auto* object_17 = g_F8BC5C.get();
            if (object_17) callVirtual(object_17, 0, {1});
            g_F8BC5C.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 736300
void Singleton_Destroy_736300() {
    if (g_F8BF44) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_F8BF44) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_F8BF44);
            auto* object_17 = g_F8BF44.get();
            if (object_17) callVirtual(object_17, 0, {1});
            g_F8BF44.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 7363B0
void Singleton_Destroy_0109cf14() {
    if (g_109CF14) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_109CF14) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_109CF14);
            auto* object_17 = g_109CF14.get();
            if (object_17) callVirtual(object_17, 0, {1});
            g_109CF14.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 737730
// to polish: 2 places without a name
void* MovieFactory_CreateDecoder(u32) {
    auto* allocate2 = as<MovieDecoder>(allocate(56u));
    if (allocate2) {
        auto* construct = exe::MovieDecoder_Construct(allocate2, 1);
        if (construct) return as<void>(&construct->items_0[at<s32>(pointer<u8>(at<s32>(construct, 0)), 4)]);
    }
    return nullptr;
}

// 73BAE0
// to polish: 3 places without a name
void FontSystem_LoadDefinitions() {
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    exe::NativeString_Assign(advance(&string2, 8), exe::GameSettings_GetLanguageFontPath(game::exe::var::settingsObject));
    string2.construct(pointer<char>(kText_Fonts_Fonts_lua));
    String string{};
    string.construct(pointer<char>(kText_Fonts));
    exe::FontRegistry_LoadLuaDescriptors(exe::FontSystem_GetRegistry(&string2), &string, &string2, advance(&string2, 8));
    string.destroy();
    string2.destroy();
    advance(&string2, 8)->destroy();
    auto* singleton = exe::FingerprintPayload_GetSingleton(0);
    exe::FingerprintPayload_GetData(singleton);
    exe::GuiManager_LoadResources(exe::GuiManager_GetOrCreate(singleton));
}

// 73C340
void function_73C340() {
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

// 73C3B0
void SystemOptions_ProbeHardware() {
    Object_25 local2{};
    local2.hardwareInfo_0.address = 0;
    Object_25 local{};
    local.hardwareInfo_0.address = 0;
    Object_25 local3{};
    local3.hardwareInfo_0.address = 0;
    struct { Object_26 part; u8 rest[19484]; } local4_{};
    Object_26& local4 = local4_.part;
    local4.field_C = 0;
    std::memset(&local4.field_D, 0, 1023u);
    local4.field_0 = 1024;
    const bool qword = exe::HardwareRegistry_ReadQword(kText_MemSize, &local2);
    const bool qword2 = exe::HardwareRegistry_ReadQword(kText_CPUSpeed, &local);
    const bool qword3 = exe::HardwareRegistry_ReadQword(kText_GPUDeviceID, &local3);
    if (qword + qword2 + qword3 + exe::HardwareRegistry_ReadString(kText_SoundDevice, &local4.field_C, &local4) == 4) {
        auto* languageFromOptions = exe::SystemOptions_ReadLanguageFromOptions();
        exe::HardwareInfo_Construct(&local4.field_C40C, languageFromOptions);
        local4.field_840C = 0;
        std::memset(&local4.field_840E, 0, 8190u);
        auto* gpuDeviceId = exe::HardwareInfo_GpuDeviceId(&local4.field_C40C);
        auto* hardwareInfo_0 = local3.hardwareInfo_0.get();
        const s32 global_CE2268 = g_CE2268;
        String string{};
        s32 value{};
        if (gpuDeviceId == hardwareInfo_0) {
            value = 0;
        }
        else {
            string.length = addressOf(exe::HardwareInfo_GpuDeviceName(hardwareInfo_0));
            local2.field_4.address = addressOf(exe::HardwareInfo_GpuDeviceName(exe::HardwareInfo_GpuDeviceId(&local4.field_C40C)));
            local4.field_40C = 0;
            std::memset(&local4.field_40E, 0, 8190u);
            call(u32(global_CE2268), 0, {0, 0, string.length, 4096, &local4.field_40C, 4096});
            local4.field_640C = 0;
            std::memset(&local4.field_640E, 0, 8190u);
            call(u32(global_CE2268), 0, {0, 0, local2.field_4, 4096, &local4.field_640C, 4096});
            exe::LocalizedMessage_Format(4096, &local4.field_840C, exe::Localization_AlreadyRunningMessage(languageFromOptions, 2));
            value = 1;
        }
        local4.field_440C = 0;
        std::memset(&local4.field_440E, 0, 8190u);
        local2.field_4.address = addressOf(exe::NativeString_Assign(&local4.field_4, &local4.field_C));
        auto* assign = exe::NativeString_Assign(&string, exe::HardwareInfo_SoundDeviceName());
        const u32 value2 = exe::NativeString_NotEqualCaseInsensitive(assign, local2.field_4) * 0x1000000;
        string.destroy();
        local4.field_4.destroy();
        if (value2 >> 24 != 0u) {
            ++value;
            local4.field_640C = 0;
            std::memset(&local4.field_640E, 0, 8190u);
            call(u32(global_CE2268), 0, {0, 0, &local4.field_C, 4096, &local4.field_640C, 4096});
            local4.field_40C = 0;
            std::memset(&local4.field_40E, 0, 8190u);
            call(u32(global_CE2268), 0, {0, 0, exe::HardwareInfo_SoundDeviceName(), 4096, &local4.field_40C, 4096});
            exe::LocalizedMessage_Format(4096, &local4.field_440C, exe::Localization_AlreadyRunningMessage(languageFromOptions, 3));
        }
        local4.field_A40C = 0;
        std::memset(&local4.field_A40E, 0, 8190u);
        auto* cpuSpeed = exe::HardwareInfo_CpuSpeed(&local4.field_C40C);
        if (cpuSpeed != local.hardwareInfo_0.get()) {
            ++value;
            exe::HardwareInfo_CpuSpeed(&local4.field_C40C);
            exe::LocalizedMessage_Format(4096, &local4.field_A40C, exe::Localization_AlreadyRunningMessage(languageFromOptions, 4));
        }
        local4.field_240C = 0;
        std::memset(&local4.field_240E, 0, 8190u);
        auto* memorySize = exe::HardwareInfo_MemorySize(&local4.field_C40C);
        if (memorySize != local2.hardwareInfo_0.get()) {
            ++value;
            exe::HardwareInfo_MemorySize(&local4.field_C40C);
            exe::LocalizedMessage_Format(4096, &local4.field_240C, exe::Localization_AlreadyRunningMessage(languageFromOptions, 5));
        }
        if (value > 0) {
            local4.field_40C = 0;
            std::memset(&local4.field_40E, 0, 8190u);
            exe::Localization_AlreadyRunningMessage(languageFromOptions, 7);
            exe::LocalizedMessage_Format(4096, &local4.field_40C, s32(game::exe::var::rdata::rdata_CFF128));
            const s32 alreadyRunningMessage = exe::Localization_AlreadyRunningMessage(languageFromOptions, 6);
            if (call<s32>(imported(kImport_MessageBoxW), 0, {0, &local4.field_40C, alreadyRunningMessage, 52}) == 6) {
                exe::HardwareInfo_WriteDefaultOptionsFile(&local4.field_C40C, kText_options_txt);
            }
            exe::HardwareRegistry_WriteDword(kText_MemSize, exe::HardwareInfo_MemorySize(&local4.field_C40C));
            exe::HardwareRegistry_WriteDword(kText_CPUSpeed, exe::HardwareInfo_CpuSpeed(&local4.field_C40C));
            exe::HardwareRegistry_WriteDword(kText_GPUDeviceID, exe::HardwareInfo_GpuDeviceId(&local4.field_C40C));
            exe::HardwareRegistry_WriteString(kText_SoundDevice, exe::HardwareInfo_SoundDeviceName());
        }
        const s32 value_C420 = local4.field_C420;
        if (value_C420 != 0) exe::free(value_C420);
        const s32 value_C410 = local4.field_C410;
        local4.field_C420 = 0;
        local4.field_C424 = 0;
        local4.field_C428 = 0;
        if (value_C410 != 0) exe::free(value_C410);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::narrativeList::replaceAll), "auto_menu", "NarrativeList_ReplaceAll", GAME_MEMBER(NarrativeList_ReplaceAll)},
    {EXE_ROW(fn::menu::MissionNarrative_Construct), "auto_menu", "MissionNarrative_Construct", GAME_MEMBER(MissionNarrative_Construct)},
    {EXE_ROW(fn::menu::MissionNarrative_Destruct), "auto_menu", "MissionNarrative_Destruct", GAME_MEMBER(MissionNarrative_Destruct)},
    {EXE_ROW(fn::menu::MissionNarrative_Update), "auto_menu", "MissionNarrative_Update", GAME_MEMBER(MissionNarrative_Update)},
    {EXE_ROW(fn::app::BSP_Singleton_Destroy_00f8bbf8), "auto_menu", "Singleton_Destroy_7361A0", GAME_STDCALL(Singleton_Destroy_7361A0)},
    {EXE_ROW(fn::app::BSP_Singleton_Destroy_00f8bc5c), "auto_menu", "Singleton_Destroy_736250", GAME_STDCALL(Singleton_Destroy_736250)},
    {EXE_ROW(fn::app::BSP_Singleton_Destroy_00f8bf44), "auto_menu", "Singleton_Destroy_736300", GAME_STDCALL(Singleton_Destroy_736300)},
    {EXE_ROW(fn::app::BSP_Singleton_Destroy_0109cf14), "auto_menu", "Singleton_Destroy_0109cf14", GAME_STDCALL(Singleton_Destroy_0109cf14)},
    {EXE_ROW(fn::menu::MovieFactory_CreateDecoder), "auto_menu", "MovieFactory_CreateDecoder", GAME_STDCALL(MovieFactory_CreateDecoder)},
    {EXE_ROW(fn::hud::BSP_FontSystem_LoadDefinitions), "auto_menu", "FontSystem_LoadDefinitions", GAME_STDCALL(FontSystem_LoadDefinitions)},
    {EXE_ROW(fn::menu::fn_73C340), "auto_menu", "function_73C340", GAME_STDCALL(function_73C340)},
    {EXE_ROW(fn::other::BSP_SystemOptions_ProbeHardware), "auto_menu", "SystemOptions_ProbeHardware", GAME_STDCALL(SystemOptions_ProbeHardware)},
};
extern "C" const x32::Fn k3a_007363B0 = GAME_STDCALL(Singleton_Destroy_0109cf14); extern "C" void k3_007363B0(x32::Cpu& c) { k3a_007363B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0073C3B0 = GAME_STDCALL(SystemOptions_ProbeHardware); extern "C" void k3_0073C3B0(x32::Cpu& c) { k3a_0073C3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00734E50 = GAME_MEMBER(NarrativeList_ReplaceAll); extern "C" void k3_00734E50(x32::Cpu& c) { k3a_00734E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007361A0 = GAME_STDCALL(Singleton_Destroy_7361A0); extern "C" void k3_007361A0(x32::Cpu& c) { k3a_007361A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00736250 = GAME_STDCALL(Singleton_Destroy_736250); extern "C" void k3_00736250(x32::Cpu& c) { k3a_00736250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00736300 = GAME_STDCALL(Singleton_Destroy_736300); extern "C" void k3_00736300(x32::Cpu& c) { k3a_00736300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0073C340 = GAME_STDCALL(function_73C340); extern "C" void k3_0073C340(x32::Cpu& c) { k3a_0073C340(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
