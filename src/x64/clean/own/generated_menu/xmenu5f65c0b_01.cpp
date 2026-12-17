// xmenu5f65c0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5f65c0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5f65c0b {
namespace {
// 5F65C0
// to be polished: plain form, because: plain form asked for
void enter_5F65C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_OptionsScreen_CommitSettings);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    eax = 0x4CF8u;
    memory<u32>(x32::g_fs) = esp;
    esp -= eax;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebp = ecx;
    push(c, edi);
    esi = ebp + 0xD8;
    push(c, game::exe::var::settingsObject);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_Settings_VideoModeDiffers, game::exe::fn::optionsScreen::commitSettings + 0x37);  // Settings_VideoModeDiffers
    memory<u8>(esp + 0x1F) = u8(u8(eax));
    eax = memory<u32>(game::exe::var::menu::revertVideoValue);
    { const u32 left = eax, right = memory<u32>(ebp + 0x150), result = u32(left - right); zero = result == 0; }
    eax = memory<u8>(ebp + 0x188);
    setLow(ebx, (!zero) ? 1 : 0);
    if (memory<u8>(game::exe::var::data::gamepadPresent) == u8(eax)) goto at5F6623;
    push(c, eax);
    ecx = game::exe::var::settingsObject;
    enter(c, esp, game::exe::fn::mission::setXboxCompatible, game::exe::fn::optionsScreen::commitSettings + 0x63);  // Settings_SetXboxCompatibilityMode
at5F6623:
    push(c, esi);
    ecx = game::exe::var::settingsObject;
    enter(c, esp, game::exe::fn::other::BSP_OptionsSettings_CopyAssign, game::exe::fn::optionsScreen::commitSettings + 0x6E);  // OptionsSettings_CopyAssign
    ecx = memory<u32>(game::exe::var::theGame);
    ecx += 0x3Cu;
    enter(c, esp, game::exe::fn::inputConfiguration::load, game::exe::fn::optionsScreen::commitSettings + 0x7C);  // InputConfiguration_Load
    if (memory<u8>(game::exe::var::data::data_F88A15) == 0) goto at5F664D;
    if (u8(ebx) == 0) goto at5F6E31;
at5F664D:
    eax = 0;
    memory<u32>(esp + 0x3C) = eax;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x44) = eax;
    memory<u32>(esp + 0x4D10) = eax;
    enter(c, esp, game::exe::fn::other::BSP_SystemOptions_ReadLanguageFromOptions, game::exe::fn::optionsScreen::commitSettings + 0xA7);  // SystemOptions_ReadLanguageFromOptions
    edi = eax;
    push(c, edi);
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::other::BSP_HardwareInfo_Construct, game::exe::fn::optionsScreen::commitSettings + 0xB6);  // HardwareInfo_Construct
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    push(c, game::exe::var::text::bp);
    memory<u8>(esp + 0x4D1C) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0xD1);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x24) = esp;
    push(c, game::exe::var::text::GameId);  // "GameId"
    memory<u8>(esp + 0x4D24) = u8(2);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0xEC);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0xFD);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(3);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x10F);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x120);  // OptionRow_Destruct
    push(c, game::exe::var::text::none);  // "none"
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x12E);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::users);
    setLow(ebx, 4);
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, game::exe::fn::optionsScreen::commitSettings + 0x142);  // XenonSystemManager_HasSelectedUser
    if (u8(eax) == 0) goto at5F679D;
    ecx = memory<u32>(game::exe::var::users);
    memory<u8>(esp + 0x68) = u8(0);
    enter(c, esp, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, game::exe::fn::optionsScreen::commitSettings + 0x15A);  // XenonSystemManager_GetActiveXuid
    push(c, edx);
    push(c, eax);
    ecx = esp + 0x70;
    push(c, game::exe::var::text::llx);  // "%llx"
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::optionsScreen::commitSettings + 0x16B);  // _sprintf
    esp += 0x10u;
    edx = esp + 0x68;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x17C);  // NativeString_Assign
    esi = eax;
    eax = esp + 0x30;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x4D10) = u8(5);
    if (zero) goto at5F6777;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::optionsScreen::commitSettings + 0x19C);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at5F6777;
    ecx = memory<u32>(esp + 0x30);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x34);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::optionsScreen::commitSettings + 0x1B4);  // _memcpy
    esp += 0xCu;
at5F6777:
    ecx = memory<u32>(esp + 0x18);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    if (zero) goto at5F679D;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::optionsScreen::commitSettings + 0x1D6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::optionsScreen::commitSettings + 0x1DD);  // SizedStoragePool_ReturnBlock
at5F679D:
    esp -= 8;
    esi = esp;
    ecx = esp + 0x38;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1C) = esp;
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto at5F67E4;
    edx = memory<u32>(esp + 0x38);
    push(c, 1);
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::optionsScreen::commitSettings + 0x209);  // NativeString_Resize
    if (memory<u32>(esp + 0x38) == 0) goto at5F67E4;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    push(c, eax);
    eax = memory<u32>(esp + 0x40);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::optionsScreen::commitSettings + 0x221);  // _memcpy
    esp += 0xCu;
at5F67E4:
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::PlayerID);  // "PlayerID"
    memory<u8>(esp + 0x4D24) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x23F);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x24F);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(7);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x261);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x271);  // OptionRow_Destruct
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, edi);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::optionsScreen::commitSettings + 0x280);  // NativeString_FromInt
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::LandID);  // "LandID"
    memory<u8>(esp + 0x4D24) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x29B);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x2AB);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(9);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x2BD);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x2CD);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, game::exe::fn::models::BSP_HardwareInfo_GpuModelName, game::exe::fn::optionsScreen::commitSettings + 0x2D9);  // HardwareInfo_GpuModelName
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x2E8);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::D3D);  // "D3D"
    memory<u8>(esp + 0x4D24) = u8(0xAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x303);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x313);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0xBu);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x325);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x335);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, game::exe::fn::other::BSP_HardwareInfo_GpuDeviceId, game::exe::fn::optionsScreen::commitSettings + 0x341);  // HardwareInfo_GpuDeviceId
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::optionsScreen::commitSettings + 0x350);  // NativeString_FromInt
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::D3DID);  // "D3DID"
    memory<u8>(esp + 0x4D24) = u8(0xCu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x36B);  // NativeString_Assign
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x37B);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0xDu);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x38D);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x39D);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, game::exe::fn::menu::fn_98C810, game::exe::fn::optionsScreen::commitSettings + 0x3A9);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x3B8);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::OSVerzion);  // "OSVerzion"
    memory<u8>(esp + 0x4D24) = u8(0xEu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x3D3);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x3E3);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x3F5);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x405);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, game::exe::fn::sound::BSP_HardwareInfo_SoundDeviceName, game::exe::fn::optionsScreen::commitSettings + 0x411);  // HardwareInfo_SoundDeviceName
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x420);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::Sound);  // "Sound"
    memory<u8>(esp + 0x4D24) = u8(0x10u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x43B);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x44B);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x11u);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x45D);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x46D);  // OptionRow_Destruct
    esp -= 8;
    edx = esp + 0x108;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x483);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::CPU);  // "CPU"
    memory<u8>(esp + 0x4D24) = u8(0x12u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x49E);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x4AE);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x13u);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x4C0);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x4D0);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, game::exe::fn::other::BSP_HardwareInfo_CpuSpeed, game::exe::fn::optionsScreen::commitSettings + 0x4DC);  // HardwareInfo_CpuSpeed
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromUnsigned_005f1750, game::exe::fn::optionsScreen::commitSettings + 0x4EB);  // NativeString_FromUnsigned_005f1750
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::CPUSpeed);  // "CPUSpeed"
    memory<u8>(esp + 0x4D24) = u8(0x14u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x506);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x516);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x15u);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x528);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x538);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, game::exe::fn::other::BSP_HardwareInfo_MemorySize, game::exe::fn::optionsScreen::commitSettings + 0x544);  // HardwareInfo_MemorySize
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromUnsigned_005f1750, game::exe::fn::optionsScreen::commitSettings + 0x553);  // NativeString_FromUnsigned_005f1750
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::Memory);  // "Memory"
    memory<u8>(esp + 0x4D24) = u8(0x16u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x56E);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x57E);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x17u);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x590);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x5A0);  // OptionRow_Destruct
    esp -= 8;
    eax = esp + 0xB08;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x5B6);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::VideoCard);  // "VideoCard"
    memory<u8>(esp + 0x4D24) = u8(0x18u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x5D1);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x5E1);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x19u);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x5F3);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x603);  // OptionRow_Destruct
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    edx = esp + 0xC08;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x619);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::VGADriverVersion);  // "VGADriverVersion"
    memory<u8>(esp + 0x4D24) = u8(0x1Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x634);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x644);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x656);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x666);  // OptionRow_Destruct
    push(c, game::exe::var::rdata::rdata_CF3A84);  // " x "
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x674);  // NativeString_Assign
    eax = memory<u32>(game::exe::var::menu::cam4ScreenH);
    push(c, eax);
    ecx = esp + 0x24;
    memory<u8>(esp + 0x4D14) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructSignedDecimal, game::exe::fn::optionsScreen::commitSettings + 0x68B);  // NativeString_ConstructSignedDecimal
    ecx = esp + 0x14;
    push(c, ecx);
    edx = esp + 0x54;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x4D18) = u8(0x1Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::optionsScreen::commitSettings + 0x6A4);  // NativeString_Concat
    ecx = memory<u32>(game::exe::var::menu::screenHeight);
    push(c, ecx);
    edx = esp + 0x4C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x4D18) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::optionsScreen::commitSettings + 0x6BF);  // NativeString_ConcatInt
    eax = memory<u32>(esp + 0x54);
    esi = 0;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x4D10) = u8(0x20u);
    if (zero) goto at5F6CA8;
    ecx = memory<u32>(esp + 0x50);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::optionsScreen::commitSettings + 0x6E1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::optionsScreen::commitSettings + 0x6E8);  // SizedStoragePool_ReturnBlock
at5F6CA8:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x4D10) = u8(0x21u);
    if (zero) goto at5F6CCF;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::optionsScreen::commitSettings + 0x708);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::optionsScreen::commitSettings + 0x70F);  // SizedStoragePool_ReturnBlock
at5F6CCF:
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x4D10) = u8(0x22u);
    if (zero) goto at5F6CF6;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::optionsScreen::commitSettings + 0x72F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::optionsScreen::commitSettings + 0x736);  // SizedStoragePool_ReturnBlock
at5F6CF6:
    eax = memory<u32>(esp + 0x4C);
    if (eax != esi) goto at5F6D03;
    eax = game::exe::var::data::data_E19654;
at5F6D03:
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x752);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, game::exe::var::text::Resolution);  // "Resolution"
    memory<u8>(esp + 0x4D24) = u8(0x23u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::optionsScreen::commitSettings + 0x76D);  // NativeString_Assign
    ecx = esp + 0x68;
    memory<u8>(esp + 0x4D20) = u8(0x22u);
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Construct, game::exe::fn::optionsScreen::commitSettings + 0x77E);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x24u);
    enter(c, esp, game::exe::fn::other::fn_5F6530, game::exe::fn::optionsScreen::commitSettings + 0x790);
    ecx = esp + 0x58;
    memory<u8>(esp + 0x4D10) = u8(0x22u);
    enter(c, esp, game::exe::fn::other::BSP_OptionRow_Destruct, game::exe::fn::optionsScreen::commitSettings + 0x7A1);  // OptionRow_Destruct
    ecx = memory<u32>(game::exe::var::data::data_E1AED4);
    if (ecx == esi) goto at5F6D75;
    eax = esp + 0x38;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_MetricsSystem_SendHardware, game::exe::fn::optionsScreen::commitSettings + 0x7B5);  // MetricsSystem_SendHardware
at5F6D75:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(game::exe::var::data::data_F88A15) = u8(1);
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    if (zero) goto at5F6DA2;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::optionsScreen::commitSettings + 0x7DB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::optionsScreen::commitSettings + 0x7E2);  // SizedStoragePool_ReturnBlock
at5F6DA2:
    ecx = memory<u32>(esp + 0x34);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x4D10) = u8(1);
    if (zero) goto at5F6DC9;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::optionsScreen::commitSettings + 0x802);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::optionsScreen::commitSettings + 0x809);  // SizedStoragePool_ReturnBlock
at5F6DC9:
    eax = memory<u32>(esp + 0xE0);
    if (eax == esi) goto at5F6DDD;
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::optionsScreen::commitSettings + 0x81A);  // _free
    esp += 4;
at5F6DDD:
    eax = memory<u32>(esp + 0xD0);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE0) = esi;
    memory<u32>(esp + 0xE4) = esi;
    memory<u32>(esp + 0xE8) = esi;
    if (zero) goto at5F6E06;
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::optionsScreen::commitSettings + 0x843);  // _free
    esp += 4;
at5F6E06:
    ecx = esp + 0x38;
    memory<u32>(esp + 0xD0) = esi;
    memory<u32>(esp + 0xD4) = esi;
    memory<u32>(esp + 0xD8) = esi;
    memory<u32>(esp + 0x4D10) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::menu::fn_5F5F80, game::exe::fn::optionsScreen::commitSettings + 0x86F);
    goto at5F6E33;
at5F6E31:
    esi = 0;
at5F6E33:
    push(c, 1);
    enter(c, esp, game::exe::fn::menu::soundAnswerCall2, game::exe::fn::optionsScreen::commitSettings + 0x87A);
    ecx = eax;
    enter(c, esp, game::exe::fn::menu::soundAnswerCall, game::exe::fn::optionsScreen::commitSettings + 0x881);
    { const u8 left = memory<u8>(esp + 0x1F), right = 0, result = u8(left - right); zero = result == 0; }
    eax = game::exe::fn::other::BSP_OptionsScreen_ShowRestartNotice;
    if (!zero) goto at5F6E52;
    eax = game::exe::fn::session::nothingToDo;
at5F6E52:
    push(c, eax);
    ecx = game::exe::var::settingsObject;
    enter(c, esp, game::exe::fn::settings::save, game::exe::fn::optionsScreen::commitSettings + 0x89D);  // Settings_SaveToProfile
    if (memory<u8>(ebp + 0x252) == 0) goto at5F6EB7;
    push(c, esi);
    ecx = game::exe::var::data::data_F88A24;
    enter(c, esp, game::exe::fn::stringArray::resize, game::exe::fn::optionsScreen::commitSettings + 0x8B1);  // NativeStringVector_Resize
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::optionsScreen::commitSettings + 0x8B6);  // GuiManager_GetOrCreate
    ecx = eax;
    enter(c, esp, game::exe::fn::guiManager::resetScreens, game::exe::fn::optionsScreen::commitSettings + 0x8BD);  // GuiManager_ResetScreens
    ecx = memory<u32>(ebp + 0x88);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, esi);
    enter(c, esp, eax, game::exe::fn::optionsScreen::commitSettings + 0x8CB);
    ecx = memory<u32>(ebp + 0x88);
    memory<u8>(ecx + 0x77) = u8(1);
    ecx = memory<u32>(ebp + 0x88);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, esi);
    enter(c, esp, eax, game::exe::fn::optionsScreen::commitSettings + 0x8E3);
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::other::BSP_Game_RequestReturnToTitle, game::exe::fn::optionsScreen::commitSettings + 0x8EE);  // Game_RequestReturnToTitle
    memory<u8>(ebp + 0x252) = u8(0);
    goto at5F6EC8;
at5F6EB7:
    ecx = game::exe::var::settingsObject;
    enter(c, esp, game::exe::fn::menu::applySettings, game::exe::fn::optionsScreen::commitSettings + 0x901);  // Settings_ApplyAll
    ecx = ebp;
    enter(c, esp, game::exe::fn::optionsScreen::buildMainList, game::exe::fn::optionsScreen::commitSettings + 0x908);  // OptionsScreen_BuildMainList
at5F6EC8:
    ecx = memory<u32>(esp + 0x4D08);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x4D04u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::optionsScreen::commitSettings), "auto_menu", "OptionsScreen_CommitSettings", enter_5F65C0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005F65C0 = &::game::xmenu5f65c0b::enter_5F65C0; extern "C" void k3_005F65C0(x32::Cpu& c) { k3a_005F65C0(c); }   // K3 direct target (batch 6: adapter of this module)
