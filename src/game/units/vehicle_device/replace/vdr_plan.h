// vdr_plan.h - B10 REPLACE (claude2 b10_class_replace, 09/12/2026): the build plan of one DeviceClass descriptor.
// CHUA THU trong game.
//
// The planner (vdr_core.h, any platform) reads DeviceClass[id] (a snapshot of the live Lua row), runs the C++ port of
// the exe reader on it and writes a PLAN: the exact list of exe calls and memory stores that 0x443090 and its readers
// make, in the exe's order. The executor (vdr_exec.cpp, x86, no CRT) runs the plan inside the game by calling the
// exe's own helpers (operator new, constructors, vector / map / NativeString helpers, host loaders, LuaObject Got).
// The same executor binary runs in Unicorn against the real exe bytes (test\emu_replace.py), so the plan semantics
// are checked against 0x443090 itself.
//
// Layout (little endian, all u32 unless said):
//   header 32 bytes: magic 'VDRP', version, nOps, opsOffset (=32), strOffset, strSize, id, flags (bit0 = DL retain)
//   ops nOps x 16 bytes: u8 op, u8 base (0 = OBJ, 1 = ELEM), u16 off, u32 a, u32 b, u32 c
//   string pool: every string NUL terminated; a string operand = (offset into the pool, length without the NUL)
#pragma once
#include <cstdint>

namespace vdr {

constexpr uint32_t kMagic = 0x50524456u;   // 'VDRP'
constexpr uint32_t kVersion = 1;
constexpr uint32_t kHeader = 32, kOpSize = 16;
constexpr uint32_t kNoStr = 0xFFFFFFFFu;

enum Base : uint8_t { BASE_OBJ = 0, BASE_ELEM = 1 };

enum Op : uint8_t {
    OP_END = 0,
    OP_SETGOT = 1,          // a = id. DeviceClass[id].Got = true the exe way: LuaObject globals B67980 (ECX = world+1A0Ch),
                            // GetByName B67800 "DeviceClass", GetByIndex B67720 id, NativeString 41E870 "Got" (CE452Ch),
                            // SetBoolean B673A0 (1), NativeString free 41DD20, LuaObject release B67700 x3
    OP_RETNULL = 2,         // result = 0 (Type names no device class; Got is already set)
    OP_NEW = 3,             // a = type index (kTypes). OBJ = operator new BF681B(size); ctor (ECX = OBJ); vptr for 0 / 1
    OP_STRDUP = 4,          // [OBJ+off] = 438E40(ECX = string or NULL)                       a = str (kNoStr: NULL)
    OP_NSSET = 5,           // NativeString at OBJ+off: 41DD40(len, 1); len: copy len bytes   a = str, b = len
    OP_W32 = 6,             // [base+off] = a
    OP_W8 = 7,              // byte [base+off] = a
    OP_SECPUSH = 8,         // Damage.Sections: push_back 87C870(ECX = OBJ+18h, &proto 30h); ELEM = [OBJ+20h] - 30h
    OP_FAKEPUSH = 9,        // FakeExplosionEffects: resize 87C920(ECX = OBJ+8, n+1, proto 10h by value); ELEM = [OBJ+0Ch] + 10h*n
    OP_BULPUSH = 10,        // Bullet[]: resize 442A30(ECX = OBJ+74h, n+1), n = [OBJ+78h]; ELEM = [OBJ+74h] + 48h*n
    OP_EFX = 11,            // tmp = 0; Effect 870CD0(ECX = &tmp, EDX = a, push b); assign [base+off] = tmp; release tmp
    OP_EFXNAME_IFNULL = 12, // if [base+off] == 0: NativeString(a); EffectByName 871BA0(ECX = &tmp, EDX = &ns, push c);
                            //   assign; release tmp; free ns                                  a = str, b = len, c = flag
    OP_BULLETCLS = 13,      // tmp = 0; BulletClass 6EA910(ECX = &tmp, EDX = a); assign [base+off]; release tmp
    OP_MESH = 14,           // NativeString(a); [OBJ+off] = Mesh 7188A0(ECX = &ns); free ns       a = str, b = len
    OP_EMBER = 15,          // NativeString(b); h = Soldier 4B1400(ECX = &ns); p = 87B750(ECX = OBJ+60h, &key = a);
                            //   [p+40h] = h; free ns                                           a = key, b = str, c = len
    OP_PUBLISH = 16,        // [OBJ+6Ch] = a; registry 441780; id >= count: 440180(ECX = reg+4, id+1); slot[id] = OBJ;
                            // result = OBJ
    OP_COUNT
};

// 00443090 type table (compare order): size, constructor, vptr stored after the constructor (0: the ctor sets it)
struct TypeInfo { const char* name; uint32_t size, ctor, vptrAfter; };
inline constexpr TypeInfo kTypes[7] = {
    {"Rapid_Fixed_Slave_Gun", 0xDC, 0x442B90, 0xCE45E0},
    {"Rapid_Turning_Gun", 0xDC, 0x442B90, 0xCE4614},
    {"Single_Turning_Gun", 0xDC, 0x442EC0, 0},
    {"BombPlatform", 0xE8, 0x442C50, 0},
    {"MultiBombPlatform", 0x18C, 0x442CE0, 0},
    {"Depth_Charge_Launcher", 0xDC, 0x442F50, 0},
    {"Catapult", 0xEC, 0x442FF0, 0},
};

// exe addresses (vanilla Steam exe = BSP_Modded exe in these functions; checked by the hook against the bytes)
namespace exe {
constexpr uint32_t Resolve = 0x443090, World = 0xE188A8, WorldLuaOwner = 0x1A0C, Registry = 0x441780,
                   RegistryResize = 0x440180, OperatorNew = 0xBF681B, StrDup = 0x438E40, NsResize = 0x41DD40,
                   NsFromCStr = 0x41E870, NsFree = 0x41DD20, SecPushBack = 0x87C870, FakeResize = 0x87C920,
                   EmberIndex = 0x87B750, BulletsResize = 0x442A30, Effect = 0x870CD0, EffectByName = 0x871BA0,
                   Mesh = 0x7188A0, BulletClass = 0x6EA910, Soldier = 0x4B1400, LuaGlobals = 0xB67980,
                   LuaGetByName = 0xB67800, LuaGetByIndex = 0xB67720, LuaSetBoolean = 0xB673A0,
                   LuaRelease = 0xB67700, StrDeviceClass = 0xCE44BC, StrGot = 0xCE452C,
                   IatInterlockedIncrement = 0xCE221C, IatInterlockedDecrement = 0xCE2220;
}

// executor status (vdx_Run return value)
enum ExecStatus : uint32_t { EX_OK = 0, EX_BADPLAN = 1, EX_NEWFAILED = 2, EX_NOOBJ = 3, EX_NOELEM = 4, EX_BADOP = 5 };

}  // namespace vdr
