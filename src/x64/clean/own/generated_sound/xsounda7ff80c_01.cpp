// xsounda7ff80c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7ff80c_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    push(c, game::exe::fn::eh::BSP_SoundSystem_InitializeLuaConfiguration);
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x4B);  // NativeString_Resize
    esi = memory<u32>(esp + 0xC0);
    if (esi == ebx) goto atA7FFFF;
    edi = memory<u32>(esp + 0xBC);
    edi += 1;
    push(c, edi);
    push(c, game::exe::var::text::Failed_to_init_sound_system);  // "Failed to init sound system"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x6C);  // _memcpy
    esp += 0xCu;
    push(c, 1);
    push(c, edi);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x78);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x7F);  // SizedStoragePool_ReturnBlock
atA7FFFF:
    ecx = memory<u32>(ebp + 0x44);
    eax = ebp + 0x140;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::fn_C2DE84, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x8F);
    if (eax != 0x2Bu) goto atA80026;
    edx = esp + 0x30;
    push(c, edx);
    eax = esp + 0xF4;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_C2DDEE, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xA6);
atA80026:
    ecx = esp + 0x428;
    enter(c, esp, game::exe::fn::mission::constructScripts, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xB2);  // LuaStateOwner_Construct
    push(c, 1);
    ecx = esp + 0x42C;
    memory<u32>(esp + 0x900) = ebx;
    enter(c, esp, game::exe::fn::mission::openScripts, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC7);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x8C;
    memory<u32>(esp + 0x8C) = ebx;
    memory<u32>(esp + 0x90) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xE5);  // NativeString_Resize
    eax = memory<u32>(esp + 0x88);
    if (eax == ebx) goto atA80089;
    ecx = memory<u32>(esp + 0x84);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::sound_soundsetup_lua);  // "sound/soundsetup.lua"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x106);  // _memcpy
    esp += 0xCu;
atA80089:
    push(c, ebx);
    edx = esp + 0x88;
    push(c, edx);
    ecx = esp + 0x430;
    memory<u8>(esp + 0x904) = u8(1);
    enter(c, esp, game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x126);  // LuaStateOwner_LoadAndCallChunk
    ecx = memory<u32>(esp + 0x88);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0);
    if (zero) goto atA800D3;
    eax = memory<u32>(esp + 0x84);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x14C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x153);  // SizedStoragePool_ReturnBlock
atA800D3:
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x15C);  // LuaObject_Construct
    eax = esp + 0x400;
    setLow(ebx, 2);
    push(c, eax);
    ecx = esp + 0x42C;
    memory<u8>(esp + 0x900) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x179);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::PlayerSoundBoost);  // "PlayerSoundBoost"
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(3);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x195);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(4);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1A7);  // LuaObject_Assign
    ecx = esp + 0x2FC;
    memory<u8>(esp + 0x8FC) = u8(3);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1BB);  // LuaObject_Destruct
    ecx = esp + 0x400;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1CE);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1D7);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA80167;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1E4);  // LuaObject_GetNumber
    memory<float>(ebp + 4) = float(fpu.pop());
atA80167:
    edx = esp + 0x194;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1FB);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::HRTFMinAngle);  // "HRTFMinAngle"
    ecx = esp + 0x2D8;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(5);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x217);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(6);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x229);  // LuaObject_Assign
    ecx = esp + 0x2D4;
    memory<u8>(esp + 0x8FC) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x23D);  // LuaObject_Destruct
    ecx = esp + 0x194;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x250);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x259);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA801E9;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x266);  // LuaObject_GetNumber
    memory<float>(ebp + 8) = float(fpu.pop());
atA801E9:
    edx = esp + 0x1BC;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x27D);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::HRTFMaxAngle);  // "HRTFMaxAngle"
    ecx = esp + 0x418;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(7);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x299);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(8);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x2AB);  // LuaObject_Assign
    ecx = esp + 0x414;
    memory<u8>(esp + 0x8FC) = u8(7);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x2BF);  // LuaObject_Destruct
    ecx = esp + 0x1BC;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x2D2);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x2DB);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA8026B;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x2E8);  // LuaObject_GetNumber
    memory<float>(ebp + 0xC) = float(fpu.pop());
atA8026B:
    edx = esp + 0x1E4;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x2FF);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::HRTFFreq);  // "HRTFFreq"
    ecx = esp + 0x15C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(9);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x31B);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0xAu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x32D);  // LuaObject_Assign
    ecx = esp + 0x158;
    memory<u8>(esp + 0x8FC) = u8(9);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x341);  // LuaObject_Destruct
    ecx = esp + 0x1E4;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x354);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x35D);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA802ED;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x36A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x10) = float(fpu.pop());
atA802ED:
    edx = esp + 0x20C;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x381);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::DopplerConstant);  // "DopplerConstant"
    ecx = esp + 0x3A0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0xBu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x39D);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0xCu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x3AF);  // LuaObject_Assign
    ecx = esp + 0x39C;
    memory<u8>(esp + 0x8FC) = u8(0xBu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x3C3);  // LuaObject_Destruct
    ecx = esp + 0x20C;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x3D6);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x3DF);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA8036F;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x3EC);  // LuaObject_GetNumber
    memory<float>(ebp + 0x14) = float(fpu.pop());
atA8036F:
    edx = esp + 0x234;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x403);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::DopplerMin);  // "DopplerMin"
    ecx = esp + 0x328;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0xDu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x41F);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0xEu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x431);  // LuaObject_Assign
    ecx = esp + 0x324;
    memory<u8>(esp + 0x8FC) = u8(0xDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x445);  // LuaObject_Destruct
    ecx = esp + 0x234;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x458);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x461);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA803F1;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x46E);  // LuaObject_GetNumber
    memory<float>(ebp + 0x18) = float(fpu.pop());
atA803F1:
    edx = esp + 0x25C;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x485);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::DopplerMax);  // "DopplerMax"
    ecx = esp + 0x3F0;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0xFu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x4A1);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x10u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x4B3);  // LuaObject_Assign
    ecx = esp + 0x3EC;
    memory<u8>(esp + 0x8FC) = u8(0xFu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x4C7);  // LuaObject_Destruct
    ecx = esp + 0x25C;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x4DA);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x4E3);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA80473;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x4F0);  // LuaObject_GetNumber
    memory<float>(ebp + 0x1C) = float(fpu.pop());
atA80473:
    edx = esp + 0x284;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x507);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::SoundDistance1);  // "SoundDistance1"
    ecx = esp + 0x350;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x11u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x523);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x12u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x535);  // LuaObject_Assign
    ecx = esp + 0x34C;
    memory<u8>(esp + 0x8FC) = u8(0x11u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x549);  // LuaObject_Destruct
    ecx = esp + 0x284;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x55C);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x565);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA804F5;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x572);  // LuaObject_GetNumber
    memory<float>(ebp + 0x20) = float(fpu.pop());
atA804F5:
    edx = esp + 0x2AC;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x589);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::SoundDistance2);  // "SoundDistance2"
    ecx = esp + 0x3C8;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x13u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x5A5);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x14u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x5B7);  // LuaObject_Assign
    ecx = esp + 0x3C4;
    memory<u8>(esp + 0x8FC) = u8(0x13u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x5CB);  // LuaObject_Destruct
    ecx = esp + 0x2AC;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x5DE);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x5E7);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA80577;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x5F4);  // LuaObject_GetNumber
    memory<float>(ebp + 0x24) = float(fpu.pop());
atA80577:
    edx = esp + 0x16C;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x60B);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::SoundDistance3);  // "SoundDistance3"
    ecx = esp + 0x378;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x15u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x627);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x16u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x639);  // LuaObject_Assign
    ecx = esp + 0x374;
    memory<u8>(esp + 0x8FC) = u8(0x15u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x64D);  // LuaObject_Destruct
    ecx = esp + 0x16C;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x660);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x669);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA805F9;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x676);  // LuaObject_GetNumber
    memory<float>(ebp + 0x28) = float(fpu.pop());
atA805F9:
    edx = esp + 0x1A8;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x68D);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::SoundDistance4);  // "SoundDistance4"
    ecx = esp + 0x184;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x17u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x6A9);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x18u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x6BB);  // LuaObject_Assign
    ecx = esp + 0x180;
    memory<u8>(esp + 0x8FC) = u8(0x17u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x6CF);  // LuaObject_Destruct
    ecx = esp + 0x1A8;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x6E2);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x6EB);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA8067B;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x6F8);  // LuaObject_GetNumber
    memory<float>(ebp + 0x2C) = float(fpu.pop());
atA8067B:
    edx = esp + 0x1F8;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x70F);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::PassDistance);  // "PassDistance"
    ecx = esp + 0x1D4;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x19u);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x72B);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x1Au);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x73D);  // LuaObject_Assign
    ecx = esp + 0x1D0;
    memory<u8>(esp + 0x8FC) = u8(0x19u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x751);  // LuaObject_Destruct
    ecx = esp + 0x1F8;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x764);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x76D);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA806FD;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x77A);  // LuaObject_GetNumber
    memory<float>(ebp + 0x30) = float(fpu.pop());
atA806FD:
    edx = esp + 0x248;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x791);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::PassTime);  // "PassTime"
    ecx = esp + 0x224;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x7AD);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x900) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x7BF);  // LuaObject_Assign
    ecx = esp + 0x220;
    memory<u8>(esp + 0x8FC) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x7D3);  // LuaObject_Destruct
    ecx = esp + 0x248;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x7E6);  // LuaObject_Destruct
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_IsNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x7EF);  // LuaObject_IsNumber
    if (u8(eax) == 0) goto atA8077F;
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::toNumber, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x7FC);  // LuaObject_GetNumber
    memory<float>(ebp + 0x34) = float(fpu.pop());
atA8077F:
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x8FC) = u8(0);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x810);  // LuaObject_Destruct
    push(c, 0x44u);
    edx = esp + 0x114;
    push(c, 0);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memset, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x821);  // _memset
    ecx = memory<u32>(ebp + 0x44);
    esp += 0xCu;
    eax = esp + 0x110;
    push(c, eax);
    push(c, ecx);
    memory<u32>(esp + 0x118) = 0x44u;
    enter(c, esp, game::exe::fn::other::fn_C2DE7E, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x840);
    if (eax != 0x2Bu) goto atA807DA;
    edx = esp + 0xEC;
    push(c, edx);
    eax = esp + 0xEC;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_C2DDEE, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x85A);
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
    enter(c, esp, game::exe::fn::other::fn_C2DE78, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x895);
    if (eax != 0x2Bu) goto atA8082F;
    eax = esp + 0xF4;
    push(c, eax);
    ecx = esp + 0xCC;
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::fn_C2DDEE, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x8AF);
atA8082F:
    edx = esp + 0x270;
    push(c, edx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x8C3);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::Channelgroups);  // "Channelgroups"
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(0x1Du);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x8DC);  // LuaObject_GetByName
    ecx = esp + 0x270;
    memory<u8>(esp + 0x8FC) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x8F0);  // LuaObject_Destruct
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x8F9);  // LuaObject_Construct
    ecx = esp + 0x90;
    memory<u8>(esp + 0x8FC) = u8(0x20u);
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x90D);  // LuaObject_Construct
    edx = esp + 0x90;
    push(c, edx);
    eax = esp + 0x60;
    push(c, eax);
    ecx = esp + 0x78;
    memory<u8>(esp + 0x904) = u8(0x21u);
    enter(c, esp, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x92B);  // LuaObject_IterateFirst
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x939);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto atA80A72;
atA808C1:
    edx = esp + 0xCC;
    push(c, edx);
    ecx = esp + 0x60;
    memory<u8>(esp + 0x92) = u8(0);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ToDisplayString, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x95A);  // LuaObject_ToDisplayString
    ecx = memory<u32>(esp + 0xD0);
    edi = 0;
    if (ecx == edi) goto atA80901;
    eax = memory<u32>(esp + 0xCC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x97A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x981);  // SizedStoragePool_ReturnBlock
atA80901:
    push(c, game::exe::var::text::System);  // "System"
    ecx = esp + 0x60;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_EqualsCString, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x98F);  // LuaObject_EqualsCString
    if (u8(eax) != 0) goto atA80A09;
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x9A0);  // LuaObject_GetString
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x9CD);  // NativeString_Resize
    edi = memory<u32>(esp + 0xB8);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(esp + 0xB4);
    if (zero) goto atA8096D;
    eax = ebx + 1;
    push(c, eax);
    push(c, esi);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x9EA);  // _memcpy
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
    enter(c, esp, game::exe::fn::sound::BSP_SoundConfiguredGroups_Reserve, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xA1E);  // SoundConfiguredGroups_Reserve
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
    enter(c, esp, game::exe::fn::sound::BSP_SoundSystem_ConfigureChannelGroup, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xA68);  // SoundSystem_ConfigureChannelGroup
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    if (zero) goto atA80A46;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xA80);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xA87);  // SizedStoragePool_ReturnBlock
    goto atA80A46;
atA80A09:
    push(c, game::exe::var::text::DSP);  // "DSP"
    eax = esp + 0x29C;
    push(c, eax);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xAA2);  // LuaObject_GetByName
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0x900) = u8(0x23u);
    enter(c, esp, game::exe::fn::sound::BSP_SoundSystem_ConfigureSystemDsps, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xAB2);  // SoundSystem_ConfigureSystemDsps
    ecx = esp + 0x298;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xAC6);  // LuaObject_Destruct
atA80A46:
    ecx = esp + 0x90;
    push(c, ecx);
    edx = esp + 0x60;
    push(c, edx);
    ecx = esp + 0x78;
    enter(c, esp, game::exe::fn::mission::nextPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xADC);  // LuaObject_IterateNext
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xAEA);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atA808C1;
atA80A72:
    ecx = esp + 0x2E8;
    push(c, ecx);
    ecx = esp + 0x42C;
    memory<u8>(esp + 0x93) = u8(0);
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xB0E);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::Listeners);  // "Listeners"
    edx = esp + 0x2C4;
    setLow(ebx, 0x24u);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xB2B);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x74;
    memory<u8>(esp + 0x900) = u8(0x25u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xB3D);  // LuaObject_Assign
    ecx = esp + 0x2C0;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xB50);  // LuaObject_Destruct
    ecx = esp + 0x2E8;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xB64);  // LuaObject_Destruct
    eax = esp + 0x90;
    push(c, eax);
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = esp + 0x78;
    enter(c, esp, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xB7A);  // LuaObject_IterateFirst
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xB88);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto atA80C9B;
atA80B10:
    esi = 0;
    memory<u32>(esp + 0x34) = game::exe::vtable::EffectsCounted;
    memory<u32>(esp + 0x38) = 1;
    memory<u32>(esp + 0x34) = game::exe::var::rdata::rdata_D5ABB0;
    memory<u32>(esp + 0x3C) = esi;
    memory<u32>(esp + 0x40) = esi;
    ecx = esp + 0x90;
    memory<u8>(esp + 0x8FC) = u8(0x26u);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xBC6);  // LuaObject_GetString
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC03);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC0A);  // SizedStoragePool_ReturnBlock
atA80B8A:
    memory<u32>(esp + 0x40) = edi;
    memory<u32>(esp + 0x3C) = edi;
    goto atA80BEA;
atA80B94:
    edi = esi + 1;
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC1C);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC26);  // SizedStoragePool_AllocateBlock
    edi = eax;
    eax = memory<u32>(esp + 0x40);
    if (eax == 0) goto atA80BC7;
    ecx = memory<u32>(esp + 0x3C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC40);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC47);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC67);  // _memcpy
    esp += 0xCu;
atA80BEA:
    eax = esp + 0x34;
    edi = ebp + 0xA4;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::sound::BSP_SoundListenerTable_AppendCopy, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC7C);  // SoundListenerTable_AppendCopy
    esi = memory<u32>(esp + 0x40);
    if (esi != 0) goto atA80C09;
    esi = game::exe::var::data::data_F8BBE0;
atA80C09:
    push(c, esi);
    ecx = edi;
    enter(c, esp, game::exe::fn::sound::BSP_SoundListenerTable_FindIndexOrZero, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xC91);  // SoundListenerTable_FindIndexOrZero
    ecx = memory<u32>(ebp + 0x10C);
    if (ecx == eax) goto atA80C2F;
    memory<u32>(ebp + 0x110) = ecx;
    push(c, esi);
    ecx = edi;
    memory<u32>(ebp + 0x10C) = eax;
    enter(c, esp, game::exe::fn::sound::BSP_SoundListenerTable_SelectByName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xCAF);  // SoundListenerTable_SelectByName
atA80C2F:
    memory<u32>(esp + 0x34) = game::exe::var::rdata::rdata_D5ABB0;
    ecx = memory<u32>(esp + 0x40);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x27u);
    if (zero) goto atA80C5E;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xCD7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xCDE);  // SizedStoragePool_ReturnBlock
atA80C5E:
    ecx = esp + 0x34;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, game::exe::fn::counted::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xCEF);  // RefCounted_DestroyBase_00bd30f0
    ecx = esp + 0x90;
    push(c, ecx);
    edx = esp + 0x60;
    push(c, edx);
    ecx = esp + 0x78;
    enter(c, esp, game::exe::fn::mission::nextPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xD05);  // LuaObject_IterateNext
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xD13);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atA80B10;
atA80C9B:
    ecx = esp + 0x338;
    push(c, ecx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xD2F);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::Categories);  // "Categories"
    edx = esp + 0x314;
    setLow(ebx, 0x28u);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xD4C);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x74;
    memory<u8>(esp + 0x900) = u8(0x29u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xD5E);  // LuaObject_Assign
    ecx = esp + 0x310;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xD71);  // LuaObject_Destruct
    ecx = esp + 0x338;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xD85);  // LuaObject_Destruct
    eax = esp + 0x90;
    push(c, eax);
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = esp + 0x78;
    enter(c, esp, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xD9B);  // LuaObject_IterateFirst
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xDA9);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto atA80F53;
    ebx = ebp + 0x98;
atA80D37:
    push(c, 0x20u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xDBE);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0xC8) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x2Au);
    if (zero) goto atA80D5F;
    ecx = eax;
    enter(c, esp, game::exe::fn::sound::BSP_SoundClass_Construct, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xDDB);  // SoundClass_Construct
    esi = eax;
    goto atA80D61;
atA80D5F:
    esi = 0;
atA80D61:
    memory<u32>(esp + 0xF8) = esi;
    push(c, game::exe::var::text::Name);  // "Name"
    eax = esp + 0x364;
    push(c, eax);
    ecx = esp + 0x98;
    memory<u8>(esp + 0x904) = u8(0x2Bu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xE09);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x8FC) = u8(0x2Cu);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xE18);  // LuaObject_GetString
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xE54);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xE5B);  // SizedStoragePool_ReturnBlock
atA80DDB:
    eax = 0;
    memory<u32>(esi + 0x1C) = eax;
    memory<u32>(esi + 0x18) = eax;
    goto atA80E24;
atA80DE5:
    ebp = edi + 1;
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xE6D);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, ebp);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xE77);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(esi + 0x18);
    ebp = eax;
    eax = memory<u32>(esi + 0x1C);
    if (eax == 0) goto atA80E16;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xE8F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xE96);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xEB6);  // _memcpy
    esp += 0xCu;
atA80E39:
    ecx = esp + 0x360;
    memory<u8>(esp + 0x8FC) = u8(0x2Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xECD);  // LuaObject_Destruct
    push(c, game::exe::var::text::Volume);  // "Volume"
    ecx = esp + 0x38C;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xEE6);  // LuaObject_GetByName
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = eax;
    memory<u8>(esp + 0x900) = u8(0x2Du);
    enter(c, esp, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xEFB);  // LuaReference_GetFloatOrDefault
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    ecx = esp + 0x388;
    memory<float>(esi + 0x10) = float(fpu.pop());
    memory<u8>(esp + 0x8FC) = u8(0x2Bu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xF1A);  // LuaObject_Destruct
    ebp = memory<u32>(game::exe::var::imports::interlockedIncrement);
    edi = esi + 4;
    push(c, edi);
    memory<u32>(esp + 0xC8) = esi;
    enter(c, esp, ebp, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xF2D);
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
    enter(c, esp, game::exe::fn::sound::BSP_SoundClassTable_Reserve, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xF5E);  // SoundClassTable_Reserve
atA80EDE:
    eax = memory<u32>(ebx + 4);
    ecx = memory<u32>(ebx);
    eax = ecx + eax * 4;
    if (eax == 0) goto atA80EEF;
    push(c, edi);
    memory<u32>(eax) = esi;
    enter(c, esp, ebp, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xF6F);
atA80EEF:
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
    memory<u32>(ebx + 4) += 1;
    push(c, edi);
    memory<u8>(esp + 0x900) = u8(0x2Bu);
    enter(c, esp, ebp, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xF84);
    if (eax != 0) goto atA80F10;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xF90);
atA80F10:
    push(c, edi);
    memory<u8>(esp + 0x900) = u8(0x21u);
    enter(c, esp, ebp, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xF9B);
    if (eax != 0) goto atA80F27;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xFA7);
atA80F27:
    ecx = esp + 0x90;
    push(c, ecx);
    edx = esp + 0x60;
    push(c, edx);
    ecx = esp + 0x78;
    enter(c, esp, game::exe::fn::mission::nextPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xFBD);  // LuaObject_IterateNext
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xFCB);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atA80D37;
atA80F53:
    ecx = esp + 0x3D8;
    push(c, ecx);
    ecx = esp + 0x42C;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0xFE7);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::SoundTypes);  // "SoundTypes"
    edx = esp + 0x3B4;
    setLow(ebx, 0x30u);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x904) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1004);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0x74;
    memory<u8>(esp + 0x900) = u8(0x31u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1016);  // LuaObject_Assign
    ecx = esp + 0x3B0;
    memory<u8>(esp + 0x8FC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1029);  // LuaObject_Destruct
    ecx = esp + 0x3D8;
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x103D);  // LuaObject_Destruct
    eax = esp + 0x90;
    push(c, eax);
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = esp + 0x78;
    enter(c, esp, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1053);  // LuaObject_IterateFirst
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1061);  // LuaObject_IsUnbound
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
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x109D);  // LuaObject_GetString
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x10BF);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x10C9);  // SizedStoragePool_AllocateBlock
    { const u32 result = u32(eax); zero = result == 0; }
    edi = eax;
    memory<u32>(esp + 0x4C) = edi;
    memory<u32>(esp + 0x48) = esi;
    memory<u8>(esi + eax) = u8(0);
    if (zero) goto atA81066;
    push(c, esi);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x10E3);  // _memcpy
    esp += 0xCu;
atA81066:
    ecx = esp + 0xD4;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x10F2);  // LuaObject_Construct
    ecx = esp + 0xFC;
    memory<u8>(esp + 0x8FC) = u8(0x33u);
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1106);  // LuaObject_Construct
    ecx = esp + 0xFC;
    push(c, ecx);
    edx = esp + 0xD8;
    push(c, edx);
    ecx = esp + 0x98;
    memory<u8>(esp + 0x904) = u8(0x34u);
    enter(c, esp, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x112A);  // LuaObject_IterateFirst
    eax = esp + 0xD4;
    push(c, eax);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x113E);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto atA812AA;
    goto atA810D0;
atA810D0:
    ecx = esp + 0xD4;
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x115C);  // LuaObject_GetString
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x118B);  // NativeString_Resize
    edi = memory<u32>(esp + 0xB0);
    if (edi == ebp) goto atA8112B;
    ecx = memory<u32>(esp + 0xAC);
    ecx += 1;
    push(c, ecx);
    push(c, esi);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x11A8);  // _memcpy
    esp += 0xCu;
atA8112B:
    ecx = esp + 0xFC;
    memory<u8>(esp + 0x8FC) = u8(0x35u);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x11BF);  // LuaObject_GetString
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x11EC);  // NativeString_Resize
    ebp = memory<u32>(esp + 0xA8);
    if (ebp == 0) goto atA8118C;
    edx = memory<u32>(esp + 0xA4);
    edx += 1;
    push(c, edx);
    push(c, esi);
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1209);  // _memcpy
    esp += 0xCu;
atA8118C:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x36u);
    eax = edi;
    if (!zero) goto atA8119F;
    eax = game::exe::var::data::data_F8BBE0;
atA8119F:
    ecx = memory<u32>(esp + 0x44);
    push(c, eax);
    ecx += 0xA4u;
    enter(c, esp, game::exe::fn::sound::BSP_SoundListenerTable_FindIndexOrZero, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x122F);  // SoundListenerTable_FindIndexOrZero
    edi = eax;
    if (s32(edi) < s32(ebx)) goto atA81203;
    esi = edi + 1;
    if (s32(esi) <= s32(memory<u32>(esp + 0x58))) goto atA811CC;
    push(c, esi);
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::sound::BSP_SoundSamplePointers_Reserve, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1248);  // SoundSamplePointers_Reserve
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
    enter(c, esp, game::exe::fn::sound::BSP_SoundSystem_FindChannelGroup, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1294);  // SoundSystem_FindChannelGroup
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x12BA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x12C1);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x12E7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x12EE);  // SizedStoragePool_ReturnBlock
atA8126E:
    eax = esp + 0xFC;
    push(c, eax);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::mission::nextPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x130A);  // LuaObject_IterateNext
    edx = esp + 0xD4;
    push(c, edx);
    ecx = esp + 0x94;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x131E);  // LuaObject_IsUnbound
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
    enter(c, esp, game::exe::fn::sound::BSP_SoundConfiguredTypes_Reserve, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x134A);  // SoundConfiguredTypes_Reserve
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
    enter(c, esp, game::exe::fn::sound::BSP_SoundConfiguredType_CopyConstruct, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1372);  // SoundConfiguredType_CopyConstruct
atA812F2:
    memory<u32>(esi + 4) += 1;
    ecx = esp + 0xFC;
    memory<u8>(esp + 0x8FC) = u8(0x33u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x138A);  // LuaObject_Destruct
    ecx = esp + 0xD4;
    memory<u8>(esp + 0x8FC) = u8(0x32u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x139E);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x58);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u8>(esp + 0x8FC) = u8(0x38u);
    if (!less) goto atA8136D;
    if (s32(eax) >= 1) goto atA8136D;
    push(c, 4);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x13BA);  // operator_new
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
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x13E6);  // _free_00bf6989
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
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1427);  // _free_00bf6989
    esp += 4;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x8FC) = u8(0x21u);
    if (zero) goto atA813CD;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1446);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x144D);  // SizedStoragePool_ReturnBlock
atA813CD:
    eax = esp + 0x90;
    push(c, eax);
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = esp + 0x78;
    enter(c, esp, game::exe::fn::mission::nextPair, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1463);  // LuaObject_IterateNext
    edx = esp + 0x5C;
    push(c, edx);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x1471);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atA80FF4;
atA813F9:
    ecx = esp + 0x90;
    memory<u8>(esp + 0x8FC) = u8(0x20u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x148D);  // LuaObject_Destruct
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x8FC) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x149E);  // LuaObject_Destruct
    ecx = esp + 0x70;
    memory<u8>(esp + 0x8FC) = u8(0);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x14AF);  // LuaObject_Destruct
    ecx = esp + 0x428;
    memory<u32>(esp + 0x8FC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::mission::endScripts, game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration + 0x14C6);  // LuaStateOwner_Close_00b669a0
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
    {s32(game::exe::fn::script::BSP_SoundSystem_InitializeLuaConfiguration), "auto_sound", "SoundSystem_InitializeLuaConfiguration", enter_A7FF80},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A7FF80 = &::game::xsounda7ff80c::enter_A7FF80; extern "C" void k3_00A7FF80(x32::Cpu& c) { k3a_00A7FF80(c); }   // K3 direct target (batch 6: adapter of this module)
