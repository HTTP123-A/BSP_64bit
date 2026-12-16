// xscript40ee00_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript40ee00_types.h"

namespace game::xscript40ee00 {
constexpr u32 kImport_xlive_1082 = 0xCE2678;   // import
constexpr u32 kImport_xlive_5024 = 0xCE26E8;   // import
constexpr u32 kImport_xlive_5260 = 0xCE26F8;   // import
constexpr u32 kImport_xlive_5266 = 0xCE26FC;   // import
constexpr u32 kImport_xlive_5267 = 0xCE26BC;   // import
constexpr u32 kImport_xlive_5270 = 0xCE26F4;   // import
constexpr u32 kImport_xlive_5278 = 0xCE26E0;   // import
constexpr u32 kImport_xlive_5315 = 0xCE26EC;   // import
constexpr u32 kImport_xlive_651 = 0xCE26F0;   // import
constexpr u32 kText_invalid_key_to_next = 0xD586C8;   // "invalid key to 'next'"
inline float& g_E19518 = global<float>(0xE19518);
inline float& g_E1951C = global<float>(0xE1951C);
inline float& g_E19520 = global<float>(0xE19520);
inline float& g_E19524 = global<float>(0xE19524);
inline u8& g_E19528 = global<u8>(0xE19528);
inline Ref<Object_22>& g_E19994 = global<Ref<Object_22>>(0xE19994);
inline float& g_F876A4 = global<float>(0xF876A4);
inline s32& g_F8D39C = global<s32>(0xF8D39C);
namespace exe {
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(0xA6B6D0, 0, {a1, a2}); }
inline s32 luaO_rawequalObj(Word self, Word edx_) { return callRegisters<s32>(0xA6BAD0, self, edx_); }
inline Object_3* mainposition(Word edx_, Word eax_) { return callWith<Object_3*>(0xA6EDD0, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 findindex(Word edi_, Word a1, Word a2) { return callWith<s32>(0xA6EEA0, {{&Cpu::edi, edi_}}, {a1, a2}); }
inline Matrix* Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegisters<Matrix*>(0xB632D0, self, edx_); }
inline Matrix* Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<Matrix*>(0xB64640, self, edx_); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(0xB646E0, self, edx_); }
inline Object_35* Node_GetLocalMatrix(Word self) { return call<Object_35*>(0xB6DB60, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 FileStore_LowerBoundNativeName(Word self, Word a1) { return call<s32>(0xBE54D0, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline Object_21* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_21*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_21* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Object_21*>(k3_0042D0D0, 0x42D0D0, self, edx_, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4F9B30, self, edx_, {a1}); }
inline s32 function_63AD10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x63AD10, self, {a1, a2, a3, a4, a5}); }
inline Object_21* Vector3f_RotateAboutAxis(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Object_21*>(k3_0085C3F0, 0x85C3F0, self, edx_, {a1, a2}); }
}
}
