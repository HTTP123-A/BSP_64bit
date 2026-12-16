// xcamera_and_inputa95890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa95890e_types.h"

namespace game::xcamera_and_inputa95890e {
constexpr u32 kTable_CG = 0xD5B638;   // table of functions
constexpr u32 kTable_GamepadForce = 0xD5B670;   // table of functions
constexpr u32 kTable_InputDeviceManager = 0xD5B72C;   // table of functions
constexpr u32 kTable_KeyboardInputDevice = 0xD5B6C4;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kText_GameController = 0xD5B6AC;   // "GameController"
constexpr u32 kText_XBOX = 0xD5B74C;   // "XBOX"
constexpr u32 kText_XBox = 0xD5B744;   // "XBox"
constexpr u32 kText_Xbox = 0xD5B754;   // "Xbox"
constexpr u32 kText__360 = 0xD5B740;   // "360"
inline s32& g_E12F30 = global<s32>(0xE12F30);
inline Ref<Object_9>& g_F8BBF4 = global<Ref<Object_9>>(0xF8BBF4);
namespace exe {
inline s32 InputDeviceTable_AttachDevice(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A904E0, 0xA904E0, self, {a1, a2}); }
inline s32 NativeInputBackendGroups_Destroy(Word self) { return callVia<s32>(k3_00A90E00, 0xA90E00, self); }
inline s32 function_A94230(Word self) { return call<s32>(0xA94230, self); }
inline s32 function_A94730(Word self, Word a1) { return call<s32>(0xA94730, self, {a1}); }
inline Object_13* function_A948C0() { return call<Object_13*>(0xA948C0, 0); }
inline s32 GamepadForce_RefreshChannel(Word self, Word a1) { return call<s32>(0xA949A0, self, {a1}); }
inline s32 function_A95330(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA95330, self, {a1, a2, a3, a4, a5}); }
inline s32 GamepadForce_PumpRequests(Word self, Word a1) { return call<s32>(0xA954C0, self, {a1}); }
inline s32 function_A95680(Word self, Word a1, Word a2) { return call<s32>(0xA95680, self, {a1, a2}); }
inline s32 GamepadForce_ClearRequests(Word self) { return callVia<s32>(k3_00A95890, 0xA95890, self); }
inline s32 InputInstanceGuid_Equals(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A972E0, 0xA972E0, self, edx_); }
inline s32 InputGuidVector_Append_Provisional(Word self, Word a1) { return call<s32>(0xA97FA0, self, {a1}); }
inline s32 InputDeviceManager_OnDeviceEnumerated(Word ebx_, Word a1, Word a2) { return callWith<s32>(0xA98030, {{&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 JoystickInputDevice_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A99940, 0xA99940, self, {a1, a2}); }
inline s32 MouseInputDevice_Construct(Word self, Word a1) { return callVia<s32>(k3_00A9A290, 0xA9A290, self, {a1}); }
inline s32 KeyboardInputDevice_Construct(Word self, Word a1) { return callVia<s32>(k3_00A9A3E0, 0xA9A3E0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
