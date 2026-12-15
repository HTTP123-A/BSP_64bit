// xsounda7ff80c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7ff80c_calls.h"
#include "../auto/plain_support.h"

namespace game::xsounda7ff80c {
namespace {
// A7FF80
// to be polished: plain form, because: plain form asked for
void enter_A7FF80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xCB5AAFu);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x8E4u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = ecx;
    push(c, 1);
    ebx = 0;
    push(c, 0x1Bu);
    ecx = esp + 0xC4;
    memory<u32>(esp + 0x4C) = ebp;
    memory<u32>(esp + 0xC4) = ebx;
    memory<u32>(esp + 0xC8) = ebx;
    enter(c, esp, 0x41DD40u, 0xA7FFCBu);  // NativeString_Resize
    esi = memory<u32>(esp + 0xC0);
    if (esi == ebx) goto atA7FFFF;
    edi = memory<u32>(esp + 0xBC);
    edi += 1;
    push(c, edi);
    push(c, 0xD5AFE4u);  // "Failed to init sound system"
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0xA7FFECu);  // _memcpy
    esp += 0xCu;
    push(c, 1);
    push(c, edi);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0xA7FFF8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA7FFFFu);  // SizedStoragePool_ReturnBlock
atA7FFFF:
    ecx = memory<u32>(ebp + 0x44);
    eax = ebp + 0x140;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0xC2DE84u, 0xA8000Fu);
    if (eax != 0x2Bu) goto atA80026;
    edx = esp + 0x30;
    push(c, edx);
    eax = esp + 0xF4;
    push(c, eax);
    enter(c, esp, 0xC2DDEEu, 0xA80026u);
atA80026:
    ecx = esp + 0x428;
    enter(c, esp, 0xB66BD0u, 0xA80032u);  // LuaStateOwner_Construct
    push(c, 1);
    ecx = esp + 0x42C;
    memory<u32>(esp + 0x900) = ebx;
    enter(c, esp, 0xB6A020u, 0xA80047u);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x8C;
    memory<u32>(esp + 0x8C) = ebx;
    memory<u32>(esp + 0x90) = ebx;
    enter(c, esp, 0x41DD40u, 0xA80065u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x88);
    if (eax == ebx) goto atA80089;
    ecx = memory<u32>(esp + 0x84);
    ecx += 1;
    push(c, ecx);
    push(c, 0xD5AFCCu);  // "sound/soundsetup.lua"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA80086u);  // _memcpy
    esp += 0xCu;
atA80089:
    push(c, ebx);
    edx = esp + 0x88;
    push(c, edx);
    ecx = esp + 0x430;
    memory<u8>(esp + 0x904) = u8(1);
    enter(c, esp, 0xB66CA0u, 0xA800A6u);  // LuaStateOwner_LoadAndCallChunk
    ecx = memory<u32>(esp + 0x88);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0);
    if (zero) goto atA800D3;
    eax = memory<u32>(esp + 0x84);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA800CCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA800D3u);  // SizedStoragePool_ReturnBlock
atA800D3:
    ecx = esp + 0x1C;
    enter(c, esp, 0xB65F50u, 0xA800DCu);  // LuaObject_Construct
    eax = esp + 0x400;
    setLow(ebx, 2);
    push(c, eax);
    ecx = esp + 0x42C;
    memory<u8>(esp + 0x900) = u8(u8(ebx));
    enter(c, esp, 0xB67980u, 0xA800F9u);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AFB8u);  // "PlayerSoundBoost"
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(3);
    enter(c, esp, 0xB67800u, 0xA80115u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(4);
    enter(c, esp, 0xB67690u, 0xA80127u);  // LuaObject_Assign
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0x8FC) = u8(3);
    enter(c, esp, 0xB67700u, 0xA8013Bu);  // LuaObject_Destruct
    ecx = esp + 0x400;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA8014Eu);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA80157u);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA80167;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA80164u);  // LuaObject_GetNumber
    memory<float>(ebp + 4) = float(fpu.pop());
atA80167:
    edx = esp + 0x194;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA8017Bu);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AFA8u);  // "HRTFMinAngle"
    ecx = esp + 0x2D8;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(5);
    enter(c, esp, 0xB67800u, 0xA80197u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(6);
    enter(c, esp, 0xB67690u, 0xA801A9u);  // LuaObject_Assign
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0x8FC) = u8(5);
    enter(c, esp, 0xB67700u, 0xA801BDu);  // LuaObject_Destruct
    ecx = esp + 0x194;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA801D0u);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA801D9u);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA801E9;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA801E6u);  // LuaObject_GetNumber
    memory<float>(ebp + 8) = float(fpu.pop());
atA801E9:
    edx = esp + 0x1BC;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA801FDu);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF98u);  // "HRTFMaxAngle"
    ecx = esp + 0x418;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(7);
    enter(c, esp, 0xB67800u, 0xA80219u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(8);
    enter(c, esp, 0xB67690u, 0xA8022Bu);  // LuaObject_Assign
    ecx = esp + 0x414;
    memory<u8>(esp + 0x8FC) = u8(7);
    enter(c, esp, 0xB67700u, 0xA8023Fu);  // LuaObject_Destruct
    ecx = esp + 0x1BC;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA80252u);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA8025Bu);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA8026B;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA80268u);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC) = float(fpu.pop());
atA8026B:
    edx = esp + 0x1E4;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA8027Fu);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF8Cu);  // "HRTFFreq"
    ecx = esp + 0x15C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(9);
    enter(c, esp, 0xB67800u, 0xA8029Bu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0xAu);
    enter(c, esp, 0xB67690u, 0xA802ADu);  // LuaObject_Assign
    ecx = esp + 0x158;
    memory<u8>(esp + 0x8FC) = u8(9);
    enter(c, esp, 0xB67700u, 0xA802C1u);  // LuaObject_Destruct
    ecx = esp + 0x1E4;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA802D4u);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA802DDu);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA802ED;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA802EAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x10) = float(fpu.pop());
atA802ED:
    edx = esp + 0x20C;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA80301u);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF7Cu);  // "DopplerConstant"
    ecx = esp + 0x3A0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0xBu);
    enter(c, esp, 0xB67800u, 0xA8031Du);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0xCu);
    enter(c, esp, 0xB67690u, 0xA8032Fu);  // LuaObject_Assign
    ecx = esp + 0x39C;
    memory<u8>(esp + 0x8FC) = u8(0xBu);
    enter(c, esp, 0xB67700u, 0xA80343u);  // LuaObject_Destruct
    ecx = esp + 0x20C;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA80356u);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA8035Fu);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA8036F;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA8036Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x14) = float(fpu.pop());
atA8036F:
    edx = esp + 0x234;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA80383u);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF70u);  // "DopplerMin"
    ecx = esp + 0x328;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0xDu);
    enter(c, esp, 0xB67800u, 0xA8039Fu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0xEu);
    enter(c, esp, 0xB67690u, 0xA803B1u);  // LuaObject_Assign
    ecx = esp + 0x324;
    memory<u8>(esp + 0x8FC) = u8(0xDu);
    enter(c, esp, 0xB67700u, 0xA803C5u);  // LuaObject_Destruct
    ecx = esp + 0x234;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA803D8u);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA803E1u);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA803F1;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA803EEu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x18) = float(fpu.pop());
atA803F1:
    edx = esp + 0x25C;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA80405u);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF64u);  // "DopplerMax"
    ecx = esp + 0x3F0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0xFu);
    enter(c, esp, 0xB67800u, 0xA80421u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x10u);
    enter(c, esp, 0xB67690u, 0xA80433u);  // LuaObject_Assign
    ecx = esp + 0x3EC;
    memory<u8>(esp + 0x8FC) = u8(0xFu);
    enter(c, esp, 0xB67700u, 0xA80447u);  // LuaObject_Destruct
    ecx = esp + 0x25C;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA8045Au);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA80463u);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA80473;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA80470u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C) = float(fpu.pop());
atA80473:
    edx = esp + 0x284;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA80487u);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF54u);  // "SoundDistance1"
    ecx = esp + 0x350;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x11u);
    enter(c, esp, 0xB67800u, 0xA804A3u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x12u);
    enter(c, esp, 0xB67690u, 0xA804B5u);  // LuaObject_Assign
    ecx = esp + 0x34C;
    memory<u8>(esp + 0x8FC) = u8(0x11u);
    enter(c, esp, 0xB67700u, 0xA804C9u);  // LuaObject_Destruct
    ecx = esp + 0x284;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA804DCu);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA804E5u);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA804F5;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA804F2u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x20) = float(fpu.pop());
atA804F5:
    edx = esp + 0x2AC;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA80509u);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF44u);  // "SoundDistance2"
    ecx = esp + 0x3C8;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x13u);
    enter(c, esp, 0xB67800u, 0xA80525u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x14u);
    enter(c, esp, 0xB67690u, 0xA80537u);  // LuaObject_Assign
    ecx = esp + 0x3C4;
    memory<u8>(esp + 0x8FC) = u8(0x13u);
    enter(c, esp, 0xB67700u, 0xA8054Bu);  // LuaObject_Destruct
    ecx = esp + 0x2AC;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA8055Eu);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA80567u);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA80577;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA80574u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x24) = float(fpu.pop());
atA80577:
    edx = esp + 0x16C;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA8058Bu);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF34u);  // "SoundDistance3"
    ecx = esp + 0x378;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x15u);
    enter(c, esp, 0xB67800u, 0xA805A7u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x16u);
    enter(c, esp, 0xB67690u, 0xA805B9u);  // LuaObject_Assign
    ecx = esp + 0x374;
    memory<u8>(esp + 0x8FC) = u8(0x15u);
    enter(c, esp, 0xB67700u, 0xA805CDu);  // LuaObject_Destruct
    ecx = esp + 0x16C;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA805E0u);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA805E9u);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA805F9;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA805F6u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x28) = float(fpu.pop());
atA805F9:
    edx = esp + 0x1A8;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA8060Du);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF24u);  // "SoundDistance4"
    ecx = esp + 0x184;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x17u);
    enter(c, esp, 0xB67800u, 0xA80629u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x18u);
    enter(c, esp, 0xB67690u, 0xA8063Bu);  // LuaObject_Assign
    ecx = esp + 0x180;
    memory<u8>(esp + 0x8FC) = u8(0x17u);
    enter(c, esp, 0xB67700u, 0xA8064Fu);  // LuaObject_Destruct
    ecx = esp + 0x1A8;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA80662u);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA8066Bu);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA8067B;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA80678u);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C) = float(fpu.pop());
atA8067B:
    edx = esp + 0x1F8;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA8068Fu);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF14u);  // "PassDistance"
    ecx = esp + 0x1D4;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x19u);
    enter(c, esp, 0xB67800u, 0xA806ABu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x1Au);
    enter(c, esp, 0xB67690u, 0xA806BDu);  // LuaObject_Assign
    ecx = esp + 0x1D0;
    memory<u8>(esp + 0x8FC) = u8(0x19u);
    enter(c, esp, 0xB67700u, 0xA806D1u);  // LuaObject_Destruct
    ecx = esp + 0x1F8;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA806E4u);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA806EDu);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA806FD;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA806FAu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x30) = float(fpu.pop());
atA806FD:
    edx = esp + 0x248;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA80711u);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AF08u);  // "PassTime"
    ecx = esp + 0x224;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x1Bu);
    enter(c, esp, 0xB67800u, 0xA8072Du);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x1Cu);
    enter(c, esp, 0xB67690u, 0xA8073Fu);  // LuaObject_Assign
    ecx = esp + 0x220;
    memory<u8>(esp + 0x8FC) = u8(0x1Bu);
    enter(c, esp, 0xB67700u, 0xA80753u);  // LuaObject_Destruct
    ecx = esp + 0x248;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA80766u);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66050u, 0xA8076Fu);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA8077F;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB66270u, 0xA8077Cu);  // LuaObject_GetNumber
    memory<float>(ebp + 0x34) = float(fpu.pop());
atA8077F:
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x8FC) = u8(0);
    enter(c, esp, 0xB67700u, 0xA80790u);  // LuaObject_Destruct
    push(c, 0x44u);
    edx = esp + 0x114;
    push(c, 0);
    push(c, edx);
    enter(c, esp, 0xBF79F0u, 0xA807A1u);  // _memset
    ecx = memory<u32>(ebp + 0x44);
    esp += 0xCu;
    eax = esp + 0x110;
    push(c, eax);
    push(c, ecx);
    memory<u32>(esp + 0x118) = 0x44u;
    enter(c, esp, 0xC2DE7Eu, 0xA807C0u);
    if (eax != 0x2Bu) goto atA807DA;
    edx = esp + 0xEC;
    push(c, edx);
    eax = esp + 0xEC;
    push(c, eax);
    enter(c, esp, 0xC2DDEEu, 0xA807DAu);
atA807DA:
    { const u32 bits = memory<u32>(ebp + 8); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ebp + 0x44);
    memory<u32>(esp + 0x134) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0xC); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x110;
    push(c, ecx);
    memory<u32>(esp + 0x13C) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x10); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    memory<u32>(esp + 0x144) = x0.u[0];
    enter(c, esp, 0xC2DE78u, 0xA80815u);
    if (eax != 0x2Bu) goto atA8082F;
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0xCC;
    push(c, ecx);
    enter(c, esp, 0xC2DDEEu, 0xA8082Fu);
atA8082F:
    edx = esp + 0x270;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA80843u);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AEF8u);  // "Channelgroups"
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x1Du);
    enter(c, esp, 0xB67800u, 0xA8085Cu);  // LuaObject_GetByName
    ecx = esp + 0x270;
    memory<u8>(esp + 0x8FC) = u8(0x1Fu);
    enter(c, esp, 0xB67700u, 0xA80870u);  // LuaObject_Destruct
    ecx = esp + 0x5C;
    enter(c, esp, 0xB65F50u, 0xA80879u);  // LuaObject_Construct
    ecx = esp + 0x90;
    memory<u8>(esp + 0x8FC) = u8(0x20u);
    enter(c, esp, 0xB65F50u, 0xA8088Du);  // LuaObject_Construct
    edx = esp + 0x90;
    push(c, edx);
    eax = esp + 0x60;
    push(c, eax);
    ecx = esp + 0x78;
    memory<u8>(esp + 0x904) = u8(0x21u);
    enter(c, esp, 0xB67080u, 0xA808ABu);  // LuaObject_IterateFirst
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x74;
    enter(c, esp, 0xB66420u, 0xA808B9u);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto atA80A72;
atA808C1:
    edx = esp + 0xCC;
    push(c, edx);
    ecx = esp + 0x60;
    memory<u8>(esp + 0x92) = u8(0);
    enter(c, esp, 0xB68630u, 0xA808DAu);  // LuaObject_ToDisplayString
    ecx = memory<u32>(esp + 0xD0);
    edi = 0;
    if (ecx == edi) goto atA80901;
    eax = memory<u32>(esp + 0xCC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA808FAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA80901u);  // SizedStoragePool_ReturnBlock
atA80901:
    push(c, 0xD5AEF0u);  // "System"
    ecx = esp + 0x60;
    enter(c, esp, 0xB660F0u, 0xA8090Fu);  // LuaObject_EqualsCString
    if (u8(eax) != 0) goto atA80A09;
    ecx = esp + 0x5C;
    enter(c, esp, 0xB662B0u, 0xA80920u);  // LuaObject_GetString
    esi = eax;
    memory<u32>(esp + 0xB4) = edi;
    memory<u32>(esp + 0xB8) = edi;
    edx = eax + 1;
atA80933:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA80933;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, 0x41DD40u, 0xA8094Du);  // NativeString_Resize
    edi = memory<u32>(esp + 0xB8);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(esp + 0xB4);
    if (zero) goto atA8096D;
    eax = ebx + 1;
    push(c, eax);
    push(c, esi);
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0xA8096Au);  // _memcpy
    esp += 0xCu;
atA8096D:
    eax = memory<u32>(ebp + 0x130);
    { const u32 left = memory<u32>(ebp + 0x12C), right = eax, result = u32(left - right); zero = result == 0; }
    esi = ebp + 0x128;
    memory<u8>(esp + 0x8FC) = u8(0x22u);
    if (!zero) goto atA8099E;
    eax += 0x10u;
    if (s32(eax) > 16) goto atA80996;
    eax = 0x10u;
atA80996:
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0xA7F160u, 0xA8099Eu);  // SoundConfiguredGroups_Reserve
atA8099E:
    eax = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    ecx = eax + eax * 2;
    eax = edx + ecx * 8;
    ecx = 0;
    if (eax == ecx) goto atA809C0;
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax + 8) = ecx;
    memory<u32>(eax + 0xC) = ecx;
    memory<u32>(eax + 0x10) = ecx;
    memory<u32>(eax + 0x14) = ecx;
atA809C0:
    memory<u32>(esi + 4) += 1;
    eax = memory<u32>(esi + 4);
    ecx = esp + 0x90;
    push(c, ecx);
    ecx = memory<u32>(esi);
    edx = esp + 0xB8;
    push(c, edx);
    eax = eax + eax * 2;
    edx = ecx + eax * 8 - 0x18;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, 0xA7DE10u, 0xA809E8u);  // SoundSystem_ConfigureChannelGroup
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    if (zero) goto atA80A46;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0xA80A00u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA80A07u);  // SizedStoragePool_ReturnBlock
    goto atA80A46;
atA80A09:
    push(c, 0xD5AE2Cu);  // "DSP"
    eax = esp + 0x29C;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0xA80A22u);  // LuaObject_GetByName
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0x900) = u8(0x23u);
    enter(c, esp, 0xA7E0D0u, 0xA80A32u);  // SoundSystem_ConfigureSystemDsps
    ecx = esp + 0x298;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0xA80A46u);  // LuaObject_Destruct
atA80A46:
    ecx = esp + 0x90;
    push(c, ecx);
    edx = esp + 0x60;
    push(c, edx);
    ecx = esp + 0x78;
    enter(c, esp, 0xB67190u, 0xA80A5Cu);  // LuaObject_IterateNext
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x74;
    enter(c, esp, 0xB66420u, 0xA80A6Au);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atA808C1;
atA80A72:
    ecx = esp + 0x2E8;
    push(c, ecx);
    ecx = esp + 0x42C;
    memory<u8>(esp + 0x93) = u8(0);
    enter(c, esp, 0xB67980u, 0xA80A8Eu);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AEE4u);  // "Listeners"
    edx = esp + 0x2C4;
    setLow(ebx, 0x24u);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(u8(ebx));
    enter(c, esp, 0xB67800u, 0xA80AABu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x74;
    memory<u8>(esp + 0x900) = u8(0x25u);
    enter(c, esp, 0xB67690u, 0xA80ABDu);  // LuaObject_Assign
    ecx = esp + 0x2C0;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA80AD0u);  // LuaObject_Destruct
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0xA80AE4u);  // LuaObject_Destruct
    eax = esp + 0x90;
    push(c, eax);
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = esp + 0x78;
    enter(c, esp, 0xB67080u, 0xA80AFAu);  // LuaObject_IterateFirst
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x74;
    enter(c, esp, 0xB66420u, 0xA80B08u);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto atA80C9B;
atA80B10:
    esi = 0;
    memory<u32>(esp + 0x34) = 0xCEB130u;
    memory<u32>(esp + 0x38) = 1;
    memory<u32>(esp + 0x34) = 0xD5ABB0u;
    memory<u32>(esp + 0x3C) = esi;
    memory<u32>(esp + 0x40) = esi;
    ecx = esp + 0x90;
    memory<u8>(esp + 0x8FC) = u8(0x26u);
    enter(c, esp, 0xB662B0u, 0xA80B46u);  // LuaObject_GetString
    ebx = eax;
    if (ebx == esi) goto atA80B5F;
    edx = eax + 1;
atA80B50:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA80B50;
    eax -= edx;
    esi = eax;
    goto atA80B61;
atA80B5F:
    esi = 0;
atA80B61:
    eax = memory<u32>(esp + 0x3C);
    if (esi == eax) goto atA80BD7;
    edi = 0;
    if (esi != edi) goto atA80B94;
    ecx = memory<u32>(esp + 0x40);
    if (ecx == edi) goto atA80B8A;
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA80B83u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA80B8Au);  // SizedStoragePool_ReturnBlock
atA80B8A:
    memory<u32>(esp + 0x40) = edi;
    memory<u32>(esp + 0x3C) = edi;
    goto atA80BEA;
atA80B94:
    edi = esi + 1;
    enter(c, esp, 0x419CC0u, 0xA80B9Cu);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0xBD1120u, 0xA80BA6u);  // SizedStoragePool_AllocateBlock
    edi = eax;
    eax = memory<u32>(esp + 0x40);
    if (eax == 0) goto atA80BC7;
    ecx = memory<u32>(esp + 0x3C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0xA80BC0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA80BC7u);  // SizedStoragePool_ReturnBlock
atA80BC7:
    memory<u32>(esp + 0x3C) = esi;
    memory<u32>(esp + 0x40) = edi;
    memory<u8>(esi + edi) = u8(0);
    eax = memory<u32>(esp + 0x3C);
atA80BD7:
    ecx = memory<u32>(esp + 0x40);
    if (ecx == 0) goto atA80BEA;
    push(c, eax);
    push(c, ebx);
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0xA80BE7u);  // _memcpy
    esp += 0xCu;
atA80BEA:
    eax = esp + 0x34;
    edi = ebp + 0xA4;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0xA7F9F0u, 0xA80BFCu);  // SoundListenerTable_AppendCopy
    esi = memory<u32>(esp + 0x40);
    if (esi != 0) goto atA80C09;
    esi = 0xF8BBE0u;
atA80C09:
    push(c, esi);
    ecx = edi;
    enter(c, esp, 0xA7AE00u, 0xA80C11u);  // SoundListenerTable_FindIndexOrZero
    ecx = memory<u32>(ebp + 0x10C);
    if (ecx == eax) goto atA80C2F;
    memory<u32>(ebp + 0x110) = ecx;
    push(c, esi);
    ecx = edi;
    memory<u32>(ebp + 0x10C) = eax;
    enter(c, esp, 0xA7AE80u, 0xA80C2Fu);  // SoundListenerTable_SelectByName
atA80C2F:
    memory<u32>(esp + 0x34) = 0xD5ABB0u;
    ecx = memory<u32>(esp + 0x40);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x27u);
    if (zero) goto atA80C5E;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA80C57u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA80C5Eu);  // SizedStoragePool_ReturnBlock
atA80C5E:
    ecx = esp + 0x34;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, 0xBD30F0u, 0xA80C6Fu);  // RefCounted_DestroyBase_00bd30f0
    ecx = esp + 0x90;
    push(c, ecx);
    edx = esp + 0x60;
    push(c, edx);
    ecx = esp + 0x78;
    enter(c, esp, 0xB67190u, 0xA80C85u);  // LuaObject_IterateNext
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x74;
    enter(c, esp, 0xB66420u, 0xA80C93u);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atA80B10;
atA80C9B:
    ecx = esp + 0x338;
    push(c, ecx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA80CAFu);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AED8u);  // "Categories"
    edx = esp + 0x314;
    setLow(ebx, 0x28u);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(u8(ebx));
    enter(c, esp, 0xB67800u, 0xA80CCCu);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x74;
    memory<u8>(esp + 0x900) = u8(0x29u);
    enter(c, esp, 0xB67690u, 0xA80CDEu);  // LuaObject_Assign
    ecx = esp + 0x310;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA80CF1u);  // LuaObject_Destruct
    ecx = esp + 0x338;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0xA80D05u);  // LuaObject_Destruct
    eax = esp + 0x90;
    push(c, eax);
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = esp + 0x78;
    enter(c, esp, 0xB67080u, 0xA80D1Bu);  // LuaObject_IterateFirst
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x74;
    enter(c, esp, 0xB66420u, 0xA80D29u);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto atA80F53;
    ebx = ebp + 0x98;
atA80D37:
    push(c, 0x20u);
    enter(c, esp, 0xBF681Bu, 0xA80D3Eu);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC8) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x2Au);
    if (zero) goto atA80D5F;
    ecx = eax;
    enter(c, esp, 0xA7C350u, 0xA80D5Bu);  // SoundClass_Construct
    esi = eax;
    goto atA80D61;
atA80D5F:
    esi = 0;
atA80D61:
    memory<u32>(esp + 0xF8) = esi;
    push(c, 0xCE8ED0u);  // "Name"
    eax = esp + 0x364;
    push(c, eax);
    ecx = esp + 0x98;
    memory<u8>(esp + 0x904) = u8(0x2Bu);
    enter(c, esp, 0xB67800u, 0xA80D89u);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x8FC) = u8(0x2Cu);
    enter(c, esp, 0xB662B0u, 0xA80D98u);  // LuaObject_GetString
    ebp = eax;
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0x30) = ebp;
    if (zero) goto atA80DB4;
    edx = eax + 1;
atA80DA5:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA80DA5;
    eax -= edx;
    edi = eax;
    goto atA80DB6;
atA80DB4:
    edi = 0;
atA80DB6:
    ecx = memory<u32>(esi + 0x18);
    if (edi == ecx) goto atA80E24;
    if (edi != 0) goto atA80DE5;
    eax = memory<u32>(esi + 0x1C);
    if (eax == 0) goto atA80DDB;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0xA80DD4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA80DDBu);  // SizedStoragePool_ReturnBlock
atA80DDB:
    eax = 0;
    memory<u32>(esi + 0x1C) = eax;
    memory<u32>(esi + 0x18) = eax;
    goto atA80E24;
atA80DE5:
    ebp = edi + 1;
    enter(c, esp, 0x419CC0u, 0xA80DEDu);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, ebp);
    ecx = eax;
    enter(c, esp, 0xBD1120u, 0xA80DF7u);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(esi + 0x18);
    ebp = eax;
    eax = memory<u32>(esi + 0x1C);
    if (eax == 0) goto atA80E16;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0xA80E0Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA80E16u);  // SizedStoragePool_ReturnBlock
atA80E16:
    memory<u32>(esi + 0x1C) = ebp;
    memory<u32>(esi + 0x18) = edi;
    memory<u8>(edi + ebp) = u8(0);
    ebp = memory<u32>(esp + 0x30);
atA80E24:
    eax = memory<u32>(esi + 0x1C);
    if (eax == 0) goto atA80E39;
    ecx = memory<u32>(esi + 0x18);
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA80E36u);  // _memcpy
    esp += 0xCu;
atA80E39:
    ecx = esp + 0x360;
    memory<u8>(esp + 0x8FC) = u8(0x2Bu);
    enter(c, esp, 0xB67700u, 0xA80E4Du);  // LuaObject_Destruct
    push(c, 0xD5AE30u);  // "Volume"
    ecx = esp + 0x38C;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67800u, 0xA80E66u);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x900) = u8(0x2Du);
    enter(c, esp, 0xB66330u, 0xA80E7Bu);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    ecx = esp + 0x388;
    memory<float>(esi + 0x10) = float(fpu.pop());
    memory<u8>(esp + 0x8FC) = u8(0x2Bu);
    enter(c, esp, 0xB67700u, 0xA80E9Au);  // LuaObject_Destruct
    ebp = memory<u32>(0xCE221Cu);
    edi = esi + 4;
    push(c, edi);
    memory<u32>(esp + 0xC8) = esi;
    enter(c, esp, ebp, 0xA80EADu);
    edx = memory<u32>(esp + 0x44);
    eax = memory<u32>(edx + 0x9C);
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebx + 8);
    { const u32 left = memory<u32>(ebx + 4), right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x2Eu);
    if (!zero) goto atA80EDE;
    eax += eax;
    if (s32(eax) > 1) goto atA80ED6;
    eax = 1;
atA80ED6:
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0xA7BBE0u, 0xA80EDEu);  // SoundClassTable_Reserve
atA80EDE:
    eax = memory<u32>(ebx + 4);
    ecx = memory<u32>(ebx);
    eax = ecx + eax * 4;
    if (eax == 0) goto atA80EEF;
    push(c, edi);
    memory<u32>(eax) = esi;
    enter(c, esp, ebp, 0xA80EEFu);
atA80EEF:
    ebp = memory<u32>(0xCE2220u);
    memory<u32>(ebx + 4) += 1;
    push(c, edi);
    memory<u8>(esp + 0x900) = u8(0x2Bu);
    enter(c, esp, ebp, 0xA80F04u);
    if (eax != 0) goto atA80F10;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, 0xA80F10u);
atA80F10:
    push(c, edi);
    memory<u8>(esp + 0x900) = u8(0x21u);
    enter(c, esp, ebp, 0xA80F1Bu);
    if (eax != 0) goto atA80F27;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, 0xA80F27u);
atA80F27:
    ecx = esp + 0x90;
    push(c, ecx);
    edx = esp + 0x60;
    push(c, edx);
    ecx = esp + 0x78;
    enter(c, esp, 0xB67190u, 0xA80F3Du);  // LuaObject_IterateNext
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x74;
    enter(c, esp, 0xB66420u, 0xA80F4Bu);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atA80D37;
atA80F53:
    ecx = esp + 0x3D8;
    push(c, ecx);
    ecx = esp + 0x42C;
    enter(c, esp, 0xB67980u, 0xA80F67u);  // LuaStateOwner_GetGlobals
    push(c, 0xD5AECCu);  // "SoundTypes"
    edx = esp + 0x3B4;
    setLow(ebx, 0x30u);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(u8(ebx));
    enter(c, esp, 0xB67800u, 0xA80F84u);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x74;
    memory<u8>(esp + 0x900) = u8(0x31u);
    enter(c, esp, 0xB67690u, 0xA80F96u);  // LuaObject_Assign
    ecx = esp + 0x3B0;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xA80FA9u);  // LuaObject_Destruct
    ecx = esp + 0x3D8;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, 0xB67700u, 0xA80FBDu);  // LuaObject_Destruct
    eax = esp + 0x90;
    push(c, eax);
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = esp + 0x78;
    enter(c, esp, 0xB67080u, 0xA80FD3u);  // LuaObject_IterateFirst
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x74;
    enter(c, esp, 0xB66420u, 0xA80FE1u);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto atA813F9;
    eax = memory<u32>(esp + 0x44);
    eax += 0x38u;
    memory<u32>(esp + 0x30) = eax;
atA80FF4:
    ebx = 0;
    edi = 0;
    memory<u32>(esp + 0x48) = ebx;
    memory<u32>(esp + 0x4C) = edi;
    memory<u32>(esp + 0x50) = ebx;
    memory<u32>(esp + 0x54) = ebx;
    memory<u32>(esp + 0x58) = ebx;
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x8FC) = u8(0x32u);
    enter(c, esp, 0xB662B0u, 0xA8101Du);  // LuaObject_GetString
    ebp = eax;
    if (ebp == ebx) goto atA81066;
    esi = ebp;
    ecx = esi + 1;
atA81028:
    setLow(eax, memory<u8>(esi));
    esi += 1;
    if (u8(eax) != 0) goto atA81028;
    esi -= ecx;
    if (esi == ebx) goto atA81066;
    edi = esi + 1;
    enter(c, esp, 0x419CC0u, 0xA8103Fu);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0xBD1120u, 0xA81049u);  // SizedStoragePool_AllocateBlock
    { const u32 result = u32(eax); zero = result == 0; }
    edi = eax;
    memory<u32>(esp + 0x4C) = edi;
    memory<u32>(esp + 0x48) = esi;
    memory<u8>(esi + eax) = u8(0);
    if (zero) goto atA81066;
    push(c, esi);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA81063u);  // _memcpy
    esp += 0xCu;
atA81066:
    ecx = esp + 0xD4;
    enter(c, esp, 0xB65F50u, 0xA81072u);  // LuaObject_Construct
    ecx = esp + 0xFC;
    memory<u8>(esp + 0x8FC) = u8(0x33u);
    enter(c, esp, 0xB65F50u, 0xA81086u);  // LuaObject_Construct
    ecx = esp + 0xFC;
    push(c, ecx);
    edx = esp + 0xD8;
    push(c, edx);
    ecx = esp + 0x98;
    memory<u8>(esp + 0x904) = u8(0x34u);
    enter(c, esp, 0xB67080u, 0xA810AAu);  // LuaObject_IterateFirst
    eax = esp + 0xD4;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, 0xB66420u, 0xA810BEu);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto atA812AA;
    goto atA810D0;
atA810D0:
    ecx = esp + 0xD4;
    enter(c, esp, 0xB662B0u, 0xA810DCu);  // LuaObject_GetString
    ebp = 0;
    esi = eax;
    memory<u32>(esp + 0xAC) = ebp;
    memory<u32>(esp + 0xB0) = ebp;
    edx = eax + 1;
atA810F1:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA810F1;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0xB4;
    enter(c, esp, 0x41DD40u, 0xA8110Bu);  // NativeString_Resize
    edi = memory<u32>(esp + 0xB0);
    if (edi == ebp) goto atA8112B;
    ecx = memory<u32>(esp + 0xAC);
    ecx += 1;
    push(c, ecx);
    push(c, esi);
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0xA81128u);  // _memcpy
    esp += 0xCu;
atA8112B:
    ecx = esp + 0xFC;
    memory<u8>(esp + 0x8FC) = u8(0x35u);
    enter(c, esp, 0xB662B0u, 0xA8113Fu);  // LuaObject_GetString
    esi = eax;
    memory<u32>(esp + 0xA4) = ebp;
    memory<u32>(esp + 0xA8) = ebp;
    edx = eax + 1;
atA81152:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA81152;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0xAC;
    enter(c, esp, 0x41DD40u, 0xA8116Cu);  // NativeString_Resize
    ebp = memory<u32>(esp + 0xA8);
    if (ebp == 0) goto atA8118C;
    edx = memory<u32>(esp + 0xA4);
    edx += 1;
    push(c, edx);
    push(c, esi);
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0xA81189u);  // _memcpy
    esp += 0xCu;
atA8118C:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x36u);
    eax = edi;
    if (!zero) goto atA8119F;
    eax = 0xF8BBE0u;
atA8119F:
    ecx = memory<u32>(esp + 0x44);
    push(c, eax);
    ecx += 0xA4u;
    enter(c, esp, 0xA7AE00u, 0xA811AFu);  // SoundListenerTable_FindIndexOrZero
    edi = eax;
    if (s32(edi) < s32(ebx)) goto atA81203;
    esi = edi + 1;
    if (s32(esi) <= s32(memory<u32>(esp + 0x58))) goto atA811CC;
    push(c, esi);
    ecx = esp + 0x54;
    enter(c, esp, 0xA7A9E0u, 0xA811C8u);  // SoundSamplePointers_Reserve
    ebx = memory<u32>(esp + 0x54);
atA811CC:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less || zero) goto atA811F4;
    eax = memory<u32>(esp + 0x50);
    ecx = esi;
    eax = eax + ebx * 4;
    ecx -= ebx;
    goto atA811E0;
atA811E0:
    if (eax == 0) goto atA811EA;
    memory<u32>(eax) = 0;
atA811EA:
    eax += 4;
    ecx -= 1;
    if (ecx != 0) goto atA811E0;
    { const u32 left = esi, right = ebx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
atA811F4:
    if (!less) goto atA811FD;
atA811F6:
    ebx -= 1;
    if (s32(esi) < s32(ebx)) goto atA811F6;
atA811FD:
    ebx = esi;
    memory<u32>(esp + 0x54) = ebx;
atA81203:
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x48);
    enter(c, esp, 0xA7B120u, 0xA81214u);  // SoundSystem_FindChannelGroup
    { const u32 result = u32(ebp); zero = result == 0; }
    edx = memory<u32>(esp + 0x50);
    memory<u32>(edx + edi * 4) = eax;
    memory<u8>(esp + 0x8FC) = u8(0x35u);
    if (zero) goto atA81241;
    eax = memory<u32>(esp + 0xA4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0xA8123Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA81241u);  // SizedStoragePool_ReturnBlock
atA81241:
    ecx = memory<u32>(esp + 0xB0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x34u);
    if (zero) goto atA8126E;
    eax = memory<u32>(esp + 0xAC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA81267u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA8126Eu);  // SizedStoragePool_ReturnBlock
atA8126E:
    eax = esp + 0xFC;
    push(c, eax);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, 0xB67190u, 0xA8128Au);  // LuaObject_IterateNext
    edx = esp + 0xD4;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, 0xB66420u, 0xA8129Eu);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atA810D0;
    edi = memory<u32>(esp + 0x4C);
atA812AA:
    esi = memory<u32>(esp + 0x30);
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atA812CA;
    eax += eax;
    if (s32(eax) > 1) goto atA812C2;
    eax = 1;
atA812C2:
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0xA7FBD0u, 0xA812CAu);  // SoundConfiguredTypes_Reserve
atA812CA:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    eax = eax + eax * 4;
    ecx = ecx + eax * 4;
    memory<u32>(esp + 0xC4) = ecx;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x37u);
    if (zero) goto atA812F2;
    edx = esp + 0x48;
    push(c, edx);
    enter(c, esp, 0xA7FB50u, 0xA812F2u);  // SoundConfiguredType_CopyConstruct
atA812F2:
    memory<u32>(esi + 4) += 1;
    ecx = esp + 0xFC;
    memory<u8>(esp + 0x8FC) = u8(0x33u);
    enter(c, esp, 0xB67700u, 0xA8130Au);  // LuaObject_Destruct
    ecx = esp + 0xD4;
    memory<u8>(esp + 0x8FC) = u8(0x32u);
    enter(c, esp, 0xB67700u, 0xA8131Eu);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x58);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u8>(esp + 0x8FC) = u8(0x38u);
    if (!less) goto atA8136D;
    if (s32(eax) >= 1) goto atA8136D;
    push(c, 4);
    enter(c, esp, 0xBF55BEu, 0xA8133Au);  // operator_new
    esp += 4;
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    esi = eax;
    if (less || zero) goto atA8135C;
    edx = memory<u32>(esp + 0x50);
    edx -= esi;
    ecx = ebx;
atA8134B:
    if (eax == 0) goto atA81354;
    ebp = memory<u32>(edx + eax);
    memory<u32>(eax) = ebp;
atA81354:
    eax += 4;
    ecx -= 1;
    if (ecx != 0) goto atA8134B;
atA8135C:
    eax = memory<u32>(esp + 0x50);
    push(c, eax);
    enter(c, esp, 0xBF6989u, 0xA81366u);  // _free_00bf6989
    esp += 4;
    memory<u32>(esp + 0x50) = esi;
atA8136D:
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    if (!less) goto atA81394;
    ecx = memory<u32>(esp + 0x50);
    eax = ecx + ebx * 4;
    ecx = ebx;
    ecx = 0 - ecx;
    esp = esp;
atA81380:
    if (eax == 0) goto atA8138A;
    memory<u32>(eax) = 0;
atA8138A:
    eax += 4;
    ecx -= 1;
    if (ecx != 0) goto atA81380;
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
atA81394:
    if (less || zero) goto atA8139D;
atA81396:
    ebx -= 1;
    if (s32(ebx) > 0) goto atA81396;
atA8139D:
    edx = memory<u32>(esp + 0x50);
    push(c, edx);
    enter(c, esp, 0xBF6989u, 0xA813A7u);  // _free_00bf6989
    esp += 4;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    if (zero) goto atA813CD;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0xA813C6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA813CDu);  // SizedStoragePool_ReturnBlock
atA813CD:
    eax = esp + 0x90;
    push(c, eax);
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = esp + 0x78;
    enter(c, esp, 0xB67190u, 0xA813E3u);  // LuaObject_IterateNext
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x74;
    enter(c, esp, 0xB66420u, 0xA813F1u);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atA80FF4;
atA813F9:
    ecx = esp + 0x90;
    memory<u8>(esp + 0x8FC) = u8(0x20u);
    enter(c, esp, 0xB67700u, 0xA8140Du);  // LuaObject_Destruct
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x8FC) = u8(0x1Fu);
    enter(c, esp, 0xB67700u, 0xA8141Eu);  // LuaObject_Destruct
    ecx = esp + 0x70;
    memory<u8>(esp + 0x8FC) = u8(0);
    enter(c, esp, 0xB67700u, 0xA8142Fu);  // LuaObject_Destruct
    ecx = esp + 0x428;
    memory<u32>(esp + 0x8FC) = 0xFFFFFFFFu;
    enter(c, esp, 0xB669A0u, 0xA81446u);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x8F4);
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
    {0xA7FF80, "auto_sound", "SoundSystem_InitializeLuaConfiguration", enter_A7FF80},
};
const bool installed = install(rows);
}  // namespace
}
