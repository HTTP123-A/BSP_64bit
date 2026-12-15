// xmenu5f65c0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5f65c0b_calls.h"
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
    push(c, 0xC763A6u);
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
    push(c, 0xF88980u);
    ecx = esi;
    enter(c, esp, 0x8D4210u, 0x5F65F7u);  // Settings_VideoModeDiffers
    memory<u8>(esp + 0x1F) = u8(u8(eax));
    eax = memory<u32>(0xF889F8u);
    { const u32 left = eax, right = memory<u32>(ebp + 0x150), result = u32(left - right); zero = result == 0; }
    eax = memory<u8>(ebp + 0x188);
    setLow(ebx, (!zero) ? 1 : 0);
    if (memory<u8>(0xF88A30u) == u8(eax)) goto at5F6623;
    push(c, eax);
    ecx = 0xF88980u;
    enter(c, esp, 0x8D44C0u, 0x5F6623u);  // Settings_SetXboxCompatibilityMode
at5F6623:
    push(c, esi);
    ecx = 0xF88980u;
    enter(c, esp, 0x5F52C0u, 0x5F662Eu);  // OptionsSettings_CopyAssign
    ecx = memory<u32>(0xE188A8u);
    ecx += 0x3Cu;
    enter(c, esp, 0x698A10u, 0x5F663Cu);  // InputConfiguration_Load
    if (memory<u8>(0xF88A15u) == 0) goto at5F664D;
    if (u8(ebx) == 0) goto at5F6E31;
at5F664D:
    eax = 0;
    memory<u32>(esp + 0x3C) = eax;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x44) = eax;
    memory<u32>(esp + 0x4D10) = eax;
    enter(c, esp, 0x992830u, 0x5F6667u);  // SystemOptions_ReadLanguageFromOptions
    edi = eax;
    push(c, edi);
    ecx = esp + 0xD0;
    enter(c, esp, 0x9927D0u, 0x5F6676u);  // HardwareInfo_Construct
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    push(c, 0xCF3AF4u);
    memory<u8>(esp + 0x4D1C) = u8(1);
    enter(c, esp, 0x41E870u, 0x5F6691u);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x24) = esp;
    push(c, 0xCF3AECu);  // "GameId"
    memory<u8>(esp + 0x4D24) = u8(2);
    enter(c, esp, 0x41E870u, 0x5F66ACu);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(1);
    enter(c, esp, 0x5EFFA0u, 0x5F66BDu);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(3);
    enter(c, esp, 0x5F6530u, 0x5F66CFu);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(1);
    enter(c, esp, 0x5EFDC0u, 0x5F66E0u);  // OptionRow_Destruct
    push(c, 0xCE43ECu);  // "none"
    ecx = esp + 0x34;
    enter(c, esp, 0x41E870u, 0x5F66EEu);  // NativeString_Assign
    ecx = memory<u32>(0xF8ABE8u);
    setLow(ebx, 4);
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0xA3E510u, 0x5F6702u);  // XenonSystemManager_HasSelectedUser
    if (u8(eax) == 0) goto at5F679D;
    ecx = memory<u32>(0xF8ABE8u);
    memory<u8>(esp + 0x68) = u8(0);
    enter(c, esp, 0xA3EB00u, 0x5F671Au);  // XenonSystemManager_GetActiveXuid
    push(c, edx);
    push(c, eax);
    ecx = esp + 0x70;
    push(c, 0xCF3AE4u);  // "%llx"
    push(c, ecx);
    enter(c, esp, 0xBF7A6Au, 0x5F672Bu);  // _sprintf
    esp += 0x10u;
    edx = esp + 0x68;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, 0x41E870u, 0x5F673Cu);  // NativeString_Assign
    esi = eax;
    eax = esp + 0x30;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x4D10) = u8(5);
    if (zero) goto at5F6777;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x38;
    enter(c, esp, 0x41DD40u, 0x5F675Cu);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at5F6777;
    ecx = memory<u32>(esp + 0x30);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x34);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5F6774u);  // _memcpy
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
    enter(c, esp, 0x419CC0u, 0x5F6796u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5F679Du);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x41DD40u, 0x5F67C9u);  // NativeString_Resize
    if (memory<u32>(esp + 0x38) == 0) goto at5F67E4;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    push(c, eax);
    eax = memory<u32>(esp + 0x40);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0x5F67E1u);  // _memcpy
    esp += 0xCu;
at5F67E4:
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3AD8u);  // "PlayerID"
    memory<u8>(esp + 0x4D24) = u8(6);
    enter(c, esp, 0x41E870u, 0x5F67FFu);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F680Fu);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(7);
    enter(c, esp, 0x5F6530u, 0x5F6821u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F6831u);  // OptionRow_Destruct
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, edi);
    enter(c, esp, 0x4260B0u, 0x5F6840u);  // NativeString_FromInt
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3AD0u);  // "LandID"
    memory<u8>(esp + 0x4D24) = u8(8);
    enter(c, esp, 0x41E870u, 0x5F685Bu);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F686Bu);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(9);
    enter(c, esp, 0x5F6530u, 0x5F687Du);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F688Du);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, 0x98C820u, 0x5F6899u);  // HardwareInfo_GpuModelName
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, 0x41E870u, 0x5F68A8u);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3ACCu);  // "D3D"
    memory<u8>(esp + 0x4D24) = u8(0xAu);
    enter(c, esp, 0x41E870u, 0x5F68C3u);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F68D3u);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0xBu);
    enter(c, esp, 0x5F6530u, 0x5F68E5u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F68F5u);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, 0x98C870u, 0x5F6901u);  // HardwareInfo_GpuDeviceId
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, 0x4260B0u, 0x5F6910u);  // NativeString_FromInt
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3AC4u);  // "D3DID"
    memory<u8>(esp + 0x4D24) = u8(0xCu);
    enter(c, esp, 0x41E870u, 0x5F692Bu);  // NativeString_Assign
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    ecx = esp + 0x30;
    enter(c, esp, 0x5EFFA0u, 0x5F693Bu);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0xDu);
    enter(c, esp, 0x5F6530u, 0x5F694Du);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F695Du);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, 0x98C810u, 0x5F6969u);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, 0x41E870u, 0x5F6978u);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3AB8u);  // "OSVerzion"
    memory<u8>(esp + 0x4D24) = u8(0xEu);
    enter(c, esp, 0x41E870u, 0x5F6993u);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F69A3u);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0xFu);
    enter(c, esp, 0x5F6530u, 0x5F69B5u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F69C5u);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, 0x98D3D0u, 0x5F69D1u);  // HardwareInfo_SoundDeviceName
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, 0x41E870u, 0x5F69E0u);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCEA3FCu);  // "Sound"
    memory<u8>(esp + 0x4D24) = u8(0x10u);
    enter(c, esp, 0x41E870u, 0x5F69FBu);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F6A0Bu);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x11u);
    enter(c, esp, 0x5F6530u, 0x5F6A1Du);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F6A2Du);  // OptionRow_Destruct
    esp -= 8;
    edx = esp + 0x108;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, edx);
    enter(c, esp, 0x41E870u, 0x5F6A43u);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3AB4u);  // "CPU"
    memory<u8>(esp + 0x4D24) = u8(0x12u);
    enter(c, esp, 0x41E870u, 0x5F6A5Eu);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F6A6Eu);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x13u);
    enter(c, esp, 0x5F6530u, 0x5F6A80u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F6A90u);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, 0x98C7F0u, 0x5F6A9Cu);  // HardwareInfo_CpuSpeed
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, 0x5F1750u, 0x5F6AABu);  // NativeString_FromUnsigned_005f1750
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3AA8u);  // "CPUSpeed"
    memory<u8>(esp + 0x4D24) = u8(0x14u);
    enter(c, esp, 0x41E870u, 0x5F6AC6u);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F6AD6u);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x15u);
    enter(c, esp, 0x5F6530u, 0x5F6AE8u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F6AF8u);  // OptionRow_Destruct
    ecx = esp + 0xCC;
    enter(c, esp, 0x98C800u, 0x5F6B04u);  // HardwareInfo_MemorySize
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, 0x5F1750u, 0x5F6B13u);  // NativeString_FromUnsigned_005f1750
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCE3A94u);  // "Memory"
    memory<u8>(esp + 0x4D24) = u8(0x16u);
    enter(c, esp, 0x41E870u, 0x5F6B2Eu);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F6B3Eu);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x17u);
    enter(c, esp, 0x5F6530u, 0x5F6B50u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F6B60u);  // OptionRow_Destruct
    esp -= 8;
    eax = esp + 0xB08;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, 0x41E870u, 0x5F6B76u);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3A9Cu);  // "VideoCard"
    memory<u8>(esp + 0x4D24) = u8(0x18u);
    enter(c, esp, 0x41E870u, 0x5F6B91u);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F6BA1u);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x19u);
    enter(c, esp, 0x5F6530u, 0x5F6BB3u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F6BC3u);  // OptionRow_Destruct
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    edx = esp + 0xC08;
    push(c, edx);
    enter(c, esp, 0x41E870u, 0x5F6BD9u);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3A88u);  // "VGADriverVersion"
    memory<u8>(esp + 0x4D24) = u8(0x1Au);
    enter(c, esp, 0x41E870u, 0x5F6BF4u);  // NativeString_Assign
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4D20) = u8(u8(ebx));
    enter(c, esp, 0x5EFFA0u, 0x5F6C04u);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x1Bu);
    enter(c, esp, 0x5F6530u, 0x5F6C16u);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    enter(c, esp, 0x5EFDC0u, 0x5F6C26u);  // OptionRow_Destruct
    push(c, 0xCF3A84u);  // " x "
    ecx = esp + 0x18;
    enter(c, esp, 0x41E870u, 0x5F6C34u);  // NativeString_Assign
    eax = memory<u32>(0xF88994u);
    push(c, eax);
    ecx = esp + 0x24;
    memory<u8>(esp + 0x4D14) = u8(0x1Cu);
    enter(c, esp, 0x5F1840u, 0x5F6C4Bu);  // NativeString_ConstructSignedDecimal
    ecx = esp + 0x14;
    push(c, ecx);
    edx = esp + 0x54;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x4D18) = u8(0x1Du);
    enter(c, esp, 0x4261A0u, 0x5F6C64u);  // NativeString_Concat
    ecx = memory<u32>(0xF88998u);
    push(c, ecx);
    edx = esp + 0x4C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x4D18) = u8(0x1Eu);
    enter(c, esp, 0x4263B0u, 0x5F6C7Fu);  // NativeString_ConcatInt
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
    enter(c, esp, 0x419CC0u, 0x5F6CA1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5F6CA8u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x5F6CC8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5F6CCFu);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x5F6CEFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5F6CF6u);  // SizedStoragePool_ReturnBlock
at5F6CF6:
    eax = memory<u32>(esp + 0x4C);
    if (eax != esi) goto at5F6D03;
    eax = 0xE19654u;
at5F6D03:
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, eax);
    enter(c, esp, 0x41E870u, 0x5F6D12u);  // NativeString_Assign
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x20) = esp;
    push(c, 0xCF3A78u);  // "Resolution"
    memory<u8>(esp + 0x4D24) = u8(0x23u);
    enter(c, esp, 0x41E870u, 0x5F6D2Du);  // NativeString_Assign
    ecx = esp + 0x68;
    memory<u8>(esp + 0x4D20) = u8(0x22u);
    enter(c, esp, 0x5EFFA0u, 0x5F6D3Eu);  // OptionRow_Construct
    push(c, eax);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x4D14) = u8(0x24u);
    enter(c, esp, 0x5F6530u, 0x5F6D50u);
    ecx = esp + 0x58;
    memory<u8>(esp + 0x4D10) = u8(0x22u);
    enter(c, esp, 0x5EFDC0u, 0x5F6D61u);  // OptionRow_Destruct
    ecx = memory<u32>(0xE1AED4u);
    if (ecx == esi) goto at5F6D75;
    eax = esp + 0x38;
    push(c, eax);
    enter(c, esp, 0x753570u, 0x5F6D75u);  // MetricsSystem_SendHardware
at5F6D75:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(0xF88A15u) = u8(1);
    memory<u8>(esp + 0x4D10) = u8(u8(ebx));
    if (zero) goto at5F6DA2;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5F6D9Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5F6DA2u);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, 0x419CC0u, 0x5F6DC2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5F6DC9u);  // SizedStoragePool_ReturnBlock
at5F6DC9:
    eax = memory<u32>(esp + 0xE0);
    if (eax == esi) goto at5F6DDD;
    push(c, eax);
    enter(c, esp, 0xBF65ACu, 0x5F6DDAu);  // _free
    esp += 4;
at5F6DDD:
    eax = memory<u32>(esp + 0xD0);
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE0) = esi;
    memory<u32>(esp + 0xE4) = esi;
    memory<u32>(esp + 0xE8) = esi;
    if (zero) goto at5F6E06;
    push(c, eax);
    enter(c, esp, 0xBF65ACu, 0x5F6E03u);  // _free
    esp += 4;
at5F6E06:
    ecx = esp + 0x38;
    memory<u32>(esp + 0xD0) = esi;
    memory<u32>(esp + 0xD4) = esi;
    memory<u32>(esp + 0xD8) = esi;
    memory<u32>(esp + 0x4D10) = 0xFFFFFFFFu;
    enter(c, esp, 0x5F5F80u, 0x5F6E2Fu);
    goto at5F6E33;
at5F6E31:
    esi = 0;
at5F6E33:
    push(c, 1);
    enter(c, esp, 0x4C1710u, 0x5F6E3Au);
    ecx = eax;
    enter(c, esp, 0xA4C2D0u, 0x5F6E41u);
    { const u8 left = memory<u8>(esp + 0x1F), right = 0, result = u8(left - right); zero = result == 0; }
    eax = 0x5F0090u;
    if (!zero) goto at5F6E52;
    eax = 0xBD53C0u;
at5F6E52:
    push(c, eax);
    ecx = 0xF88980u;
    enter(c, esp, 0x8D6C00u, 0x5F6E5Du);  // Settings_SaveToProfile
    if (memory<u8>(ebp + 0x252) == 0) goto at5F6EB7;
    push(c, esi);
    ecx = 0xF88A24u;
    enter(c, esp, 0x427110u, 0x5F6E71u);  // NativeStringVector_Resize
    enter(c, esp, 0x4C12B0u, 0x5F6E76u);  // GuiManager_GetOrCreate
    ecx = eax;
    enter(c, esp, 0xAA0F70u, 0x5F6E7Du);  // GuiManager_ResetScreens
    ecx = memory<u32>(ebp + 0x88);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, esi);
    enter(c, esp, eax, 0x5F6E8Bu);
    ecx = memory<u32>(ebp + 0x88);
    memory<u8>(ecx + 0x77) = u8(1);
    ecx = memory<u32>(ebp + 0x88);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, esi);
    enter(c, esp, eax, 0x5F6EA3u);
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4D7F90u, 0x5F6EAEu);  // Game_RequestReturnToTitle
    memory<u8>(ebp + 0x252) = u8(0);
    goto at5F6EC8;
at5F6EB7:
    ecx = 0xF88980u;
    enter(c, esp, 0x8D5B50u, 0x5F6EC1u);  // Settings_ApplyAll
    ecx = ebp;
    enter(c, esp, 0x5F54F0u, 0x5F6EC8u);  // OptionsScreen_BuildMainList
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
    {0x5F65C0, "auto_menu", "OptionsScreen_CommitSettings", enter_5F65C0},
};
const bool installed = install(rows);
}  // namespace
}
