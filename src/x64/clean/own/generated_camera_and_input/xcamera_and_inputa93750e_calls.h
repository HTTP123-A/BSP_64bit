// xcamera_and_inputa93750e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_inputa93750e_types.h"

namespace game::xcamera_and_inputa93750e {

namespace exe {
inline s32 InputAction_RebindDeviceReferences(Word self) { return callVia<s32>(k3_00A91E80, game::exe::fn::camera::BSP_InputAction_RebindDeviceReferences, self); }
inline s32 InputAction_ReplaceListener(Word self) { return callVia<s32>(k3_00A92B70, game::exe::fn::camera::BSP_InputAction_ReplaceListener, self); }
inline s32 InputAction_ActivateContext(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A92D40, game::exe::fn::camera::BSP_InputAction_ActivateContext, self, {a1, a2, a3}); }
inline s32 NativeInputContextWords_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_NativeInputContextWords_Assign, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 InputBindingVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A93220, game::exe::fn::binding::reserve, self, {a1}); }
inline s32 NativeInputBindingVector_AppendCopy(Word self, Word a1) { return callVia<s32>(k3_00A93440, game::exe::fn::camera::BSP_NativeInputBindingVector_AppendCopy, self, {a1}); }
inline s32 InputBindingVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00A93500, game::exe::fn::camera::BSP_InputBindingVector_Resize, self, {a1}); }
inline s32 InputAction_AppendDescriptorBinding(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A93620, game::exe::fn::camera::BSP_InputAction_AppendDescriptorBinding, self, {a1, a2, a3, a4}); }
inline InputBindingVector* NativeInputBindingVector_Assign(Word self, Word a1) { return callVia<InputBindingVector*>(k3_00A937E0, game::exe::fn::camera::BSP_NativeInputBindingVector_Assign, self, {a1}); }
inline s32 InputAction_ClearRegistration(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::camera::BSP_InputAction_ClearRegistration, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_8* NativeInputActionRecord_Construct(Word self) { return callVia<Object_8*>(k3_00A93940, game::exe::fn::camera::BSP_NativeInputActionRecord_Construct, self); }
inline s32 NativeInputActionRecord_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::camera::BSP_NativeInputActionRecord_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_12* NativeInputActionRecord_CopyConstruct(Word self, Word a1) { return callVia<Object_12*>(k3_00A93A80, game::exe::fn::camera::BSP_NativeInputActionRecord_CopyConstruct, self, {a1}); }
inline s32 NativeInputActionVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A93B30, game::exe::fn::camera::BSP_NativeInputActionVector_Reserve, self, {a1}); }
inline s32 NativeInputActionVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00A93C10, game::exe::fn::camera::BSP_NativeInputActionVector_Resize, self, {a1}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00696E70, game::exe::fn::words::resize, self, {a1}); }
inline s32 NativeDwordVector_Resize_86A430(Word self, Word a1) { return callVia<s32>(k3_0086A430, game::exe::fn::other::BSP_NativeDwordVector_Resize_0086A430, self, {a1}); }
}
}
