// xscript40ee00_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript40ee00_types.h"

namespace game::xscript40ee00 {
constexpr u32 kImport_xlive_1082 = game::exe::var::import::xlive_ordinal_1082;   // import
constexpr u32 kImport_xlive_5024 = game::exe::var::import::xlive_ordinal_5024;   // import
constexpr u32 kImport_xlive_5260 = game::exe::var::import::xlive_ordinal_5260;   // import
constexpr u32 kImport_xlive_5266 = game::exe::var::import::xlive_ordinal_5266;   // import
constexpr u32 kImport_xlive_5267 = game::exe::var::import::xlive_ordinal_5267;   // import
constexpr u32 kImport_xlive_5270 = game::exe::var::import::xlive_ordinal_5270;   // import
constexpr u32 kImport_xlive_5278 = game::exe::var::import::xlive_ordinal_5278;   // import
constexpr u32 kImport_xlive_5315 = game::exe::var::import::xlive_ordinal_5315;   // import
constexpr u32 kImport_xlive_651 = game::exe::var::import::xlive_ordinal_651;   // import
constexpr u32 kText_invalid_key_to_next = game::exe::var::text::invalid_key_to_next;   // "invalid key to 'next'"
inline float& g_E19518 = global<float>(game::exe::var::data::data_E19518);
inline float& g_E1951C = global<float>(game::exe::var::data::data_E1951C);
inline float& g_E19520 = global<float>(game::exe::var::data::data_E19520);
inline float& g_E19524 = global<float>(game::exe::var::data::data_E19524);
inline u8& g_E19528 = global<u8>(game::exe::var::data::data_E19528);
inline Ref<Object_22>& g_E19994 = global<Ref<Object_22>>(game::exe::var::skills::aimErrors);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline s32& g_F8D39C = global<s32>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(game::exe::fn::script::fn_A6B6D0, 0, {a1, a2}); }
inline s32 luaO_rawequalObj(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6BAD0, game::exe::fn::script::luaO_rawequalObj, self, edx_); }
inline Object_3* mainposition(Word edx_, Word eax_) { return callWith<Object_3*>(game::exe::fn::other::mainposition, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 findindex(Word edi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::findindex, {{&Cpu::edi, edi_}}, {a1, a2}); }
inline Matrix* Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B632D0, game::exe::fn::cameraInput::inverse, self, edx_); }
inline Matrix* Matrix_BuildRotationX(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B64640, game::exe::fn::ship::moveRamps, self, edx_); }
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline Object_35* Node_GetLocalMatrix(Word self) { return callVia<Object_35*>(k3_00B6DB60, game::exe::fn::ship::movePeriscope, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 FileStore_LowerBoundNativeName(Word self, Word a1) { return callVia<s32>(k3_00BE54D0, game::exe::fn::files::BSP_FileStore_LowerBoundNativeName, self, {a1}); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline Object_21* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_21*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_21* Vector3f_TransformDirectionOptionalNormalize(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Object_21*>(k3_0042D0D0, game::exe::fn::entity::intoWorld, self, edx_, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline s32 function_63AD10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0063AD10, game::exe::fn::other::fn_63AD10, self, {a1, a2, a3, a4, a5}); }
inline Object_21* Vector3f_RotateAboutAxis(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Object_21*>(k3_0085C3F0, game::exe::fn::turningGun::turnVector, self, edx_, {a1, a2}); }
}
}
