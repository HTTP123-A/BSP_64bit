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
    {"Rapid_Fixed_Slave_Gun", 0xDC, ::game::exe::fn::weapons::BSP_GunDescriptor_ConstructCommon, ::game::exe::var::rdata::rdata_CE45E0},
    {"Rapid_Turning_Gun", 0xDC, ::game::exe::fn::weapons::BSP_GunDescriptor_ConstructCommon, ::game::exe::var::rdata::rdata_CE4614},
    {"Single_Turning_Gun", 0xDC, ::game::exe::fn::weapons::BSP_ConstructSingleTurningGunClass, 0},
    {"BombPlatform", 0xE8, ::game::exe::fn::weapons::BSP_ConstructBombPlatformClass, 0},
    {"MultiBombPlatform", 0x18C, ::game::exe::fn::weapons::BSP_ConstructMultibombPlatformClass, 0},
    {"Depth_Charge_Launcher", 0xDC, ::game::exe::fn::weapons::BSP_ConstructDepthChargeLauncherClass, 0},
    {"Catapult", 0xEC, ::game::exe::fn::other::BSP_ConstructCatapultClass, 0},
};

// exe addresses (vanilla Steam exe = BSP_Modded exe in these functions; checked by the hook against the bytes)
namespace exe {
constexpr uint32_t Resolve = ::game::exe::fn::weapons::BSP_DeviceClass_ResolveFromLua, World = ::game::exe::var::theGame, WorldLuaOwner = 0x1A0C, Registry = ::game::exe::fn::weapons::BSP_DeviceClassRegistry_GetSingleton,
                   RegistryResize = ::game::exe::fn::weapons::BSP_DeviceClassRegistry_ResizeSlots, OperatorNew = ::game::exe::fn::crt::newMemory, StrDup = ::game::exe::fn::other::BSP_NativeString_Duplicate, NsResize = ::game::exe::fn::other::BSP_NativeString_Resize,
                   NsFromCStr = ::game::exe::fn::other::BSP_NativeString_Assign, NsFree = ::game::exe::fn::other::BSP_NativeString_DestroyStorage, SecPushBack = ::game::exe::fn::other::BSP_DamageableSectionVector_Append, FakeResize = ::game::exe::fn::other::resize_native_damageable_fake_effect_vector_0087,
                   EmberIndex = ::game::exe::fn::script::STL_DamageableCrewTree_Subscript_0087B750, BulletsResize = ::game::exe::fn::weapons::BSP_GunRecordArray_Resize, Effect = ::game::exe::fn::units::effectByName, EffectByName = ::game::exe::fn::other::BSP_EffectHandle_AcquireByName,
                   Mesh = ::game::exe::fn::effect::load, BulletClass = ::game::exe::fn::weapons::BSP_BulletClass_GetOrCreate, Soldier = ::game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, LuaGlobals = ::game::exe::fn::lua::globals,
                   LuaGetByName = ::game::exe::fn::lua::byName, LuaGetByIndex = ::game::exe::fn::lua::byIndex, LuaSetBoolean = ::game::exe::fn::lua::setBool,
                   LuaRelease = ::game::exe::fn::lua::end, StrDeviceClass = ::game::exe::var::text::DeviceClass, StrGot = ::game::exe::var::text::Got,
                   IatInterlockedIncrement = ::game::exe::var::imports::interlockedIncrement, IatInterlockedDecrement = ::game::exe::var::imports::interlockedDecrement;
}

// executor status (vdx_Run return value)
enum ExecStatus : uint32_t { EX_OK = 0, EX_BADPLAN = 1, EX_NEWFAILED = 2, EX_NOOBJ = 3, EX_NOELEM = 4, EX_BADOP = 5 };

}  // namespace vdr
